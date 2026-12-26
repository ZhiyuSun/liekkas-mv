#pragma once
#include "engine.h"
struct PP {
  V root;
  F ang = 0;
  V foot[2];
  F fyaw[2] = {0, 0}, fpit[2] = {0, 0};
  F lean = .08f, roll = 0, headP = 0, headY = 0;
  V hand[2] = {V(.255f, .812f, .05f), V(-.255f, .812f, .05f)};
  bool handW[2] = {false, false};
  V palm[2] = {V(0, 0, 1), V(0, 0, 1)};
  F grip = .35f;
  F bob = 0, crouch = 0, t = 0, wind = .6f, gust = .03f, s = 1;
  int kind = 0;
  bool scarf = true;
};
inline V ik(V a, V b, F l1, F l2, V hint) {
  V d = b - a;
  F L = min(len(d), l1 + l2 - .002f);
  V u = nrm(d);
  F x = (l1 * l1 - l2 * l2 + L * L) / (2 * L);
  F hh = sqrtf(max(0.f, l1 * l1 - x * x));
  V n = nrm(hint - u * dot(hint, u));
  return a + u * x + n * hh;
}
struct Rig {
  vector<Prim> P;
  V mouth, headC, handP[2], chest, fw;
};
inline Rig person(const PP &p) {
  Rig g;
  auto &o = g.P;
  F s = p.s;
  V R(cosf(p.ang), 0, -sinf(p.ang)), U(0, 1, 0), Fw(sinf(p.ang), 0, cosf(p.ang));
  g.fw = Fw;
  auto X = [&](V q) {
    F h = max(0.f, q.y - .75f);
    q.z += p.lean * h;
    q.y -= p.lean * p.lean * .35f * h;
    q.x += p.roll * h;
    return p.root + (R * q.x + U * q.y + Fw * q.z) * s;
  };
  auto XF = [&](V q) { return p.root + (R * q.x + U * q.y + Fw * q.z) * s; };
  auto loc = [&](V w) {
    V d = (w - p.root) * (1 / s);
    V q(dot(d, R), d.y, dot(d, Fw));
    return q;
  };
  auto unX = [&](V w) {
    V q = loc(w);
    F h = max(0.f, q.y - .75f);
    q.y += p.lean * p.lean * .35f * h;
    h = max(0.f, q.y - .75f);
    q.z -= p.lean * h;
    q.x -= p.roll * h;
    return q;
  };
  auto add = [&](V a, V b, F ra, F rb, int m) { o.push_back({X(a), X(b), ra * s, rb * s, m}); };
  auto addF = [&](V a, V b, F ra, F rb, int m) { o.push_back({XF(a), XF(b), ra * s, rb * s, m}); };
  V up(0, p.bob - p.crouch, 0);
  V kn[2], ft[2];
  for (int k = 0; k < 2; k++) {
    F sx = k ? -1 : 1;
    V hip = V(.092f * sx, .84f, 0) + up;
    ft[k] = loc(p.foot[k]);
    ft[k].y += .085f;
    kn[k] = ik(hip, ft[k], .425f, .415f, V(.12f * sx, 0, 1));
    V cf = mix(kn[k], ft[k], .30f);
    F ya = p.fyaw[k], pi = p.fpit[k];
    V fd(sinf(ya) * cosf(pi), sinf(pi), cosf(ya) * cosf(pi));
    V fu(-sinf(ya) * sinf(pi), cosf(pi), -cosf(ya) * sinf(pi));
    int lm = COAT;
    addF(hip, kn[k], .094f, .080f, lm);
    addF(kn[k], cf, .080f, .080f, lm);
    addF(cf, mix(kn[k], ft[k], .40f), .090f, .090f, p.kind ? lm : FUR);
    addF(cf, ft[k], .080f, .070f, BOOT);
    addF(ft[k] + fu * -.018f - fd * .035f, ft[k] + fu * -.018f + fd * .13f, .064f, .056f, BOOT);
  }
  F kz = max(kn[0].z, kn[1].z), kb = min(min(kn[0].z, kn[1].z), 0.f);
  F w = p.wind, gu = p.gust;
  auto sw = [&](F a, F y) {
    return gu * (fsin(p.t * 5.1f + a * 2) + .6f * fsin(p.t * 8.3f + a * 3 + 1)) * (1.1f - y);
  };
  if (p.kind == 0) {
    add(V(0, 1.30f, 0) + up, V(0, 1.02f, 0) + up, .150f, .172f, COAT);
    add(V(.075f, 1.33f, 0) + up, V(-.075f, 1.33f, 0) + up, .105f, .105f, COAT);
    F hem = .34f + .35f * max(0.f, p.crouch - .1f);
    const int NG = 22;
    auto gore = [&](F a, F &dx, F &dz) {
      dx = sinf(a);
      dz = cosf(a);
    };
    for (int i = 0; i < NG; i++) {
      F a = i / (F)NG * TAU;
      F dx, dz;
      gore(a, dx, dz);
      F wv = .012f * sinf(i * 1.7f) + .010f * sinf(i * 3.9f + 1);
      F fz = dz > 0 ? max(0.f, kz - .10f) * .75f : max(0.f, -kb - .12f) * .55f;
      V A(dx * .075f, 1.04f, dz * .065f);
      V M(dx * (.155f + wv * .5f), .74f, dz * (.14f + wv * .5f) + dz * fz * .45f - .02f * w);
      V B(dx * (.205f + wv), hem + .05f + .012f * sinf(i * 2.3f),
          dz * (.19f + wv + fz) - .10f * w + sw(a, hem));
      add(A + up, M + up, .100f, .098f, COAT);
      add(M + up, B + V(0, up.y * .3f, 0), .098f, .082f, COAT);
    }
    for (int i = 0; i < 20; i++) {
      auto rg = [&](F a) {
        F dz = cosf(a);
        F fz = dz > 0 ? max(0.f, kz - .10f) * .75f : max(0.f, -kb - .12f) * .55f;
        return V(sinf(a) * .248f, hem + up.y * .3f, dz * (.232f + fz) - .10f * w + sw(a, hem));
      };
      add(rg(i / 20.f * TAU), rg((i + 1) / 20.f * TAU), .038f, .038f, FUR);
    }
  } else {
    add(V(0, 1.31f, .005f) + up, V(0, 1.03f, 0) + up, .142f, .140f, COAT);
    add(V(.105f, 1.37f, 0) + up, V(-.105f, 1.37f, 0) + up, .080f, .080f, COAT);
    V M = V(0, .78f, -.02f * w) + up;
    add(V(0, 1.03f, 0) + up, M, .140f, .172f, COAT);
    F fz = max(0.f, kz - .10f) * .45f;
    V B = V(0, .55f, fz * .6f - .07f * w + sw(0, .5f)) + V(0, up.y * .4f, 0);
    add(M, B, .172f, .198f, COAT);
    add(M + V(.05f, 0, 0), B + V(.06f, 0, fz * .4f), .14f, .155f, COAT);
    add(M - V(.05f, 0, 0), B + V(-.06f, 0, fz * .4f), .14f, .155f, COAT);
  }
  // head
  F cy = cosf(p.headY), sy = sinf(p.headY), cp = cosf(p.headP), sp = sinf(p.headP);
  F hy = p.kind ? 1.585f : 1.50f;
  auto hd = [&](V q) {
    V a(q.x, q.y * cp - q.z * sp, q.y * sp + q.z * cp);
    V b(a.x * cy + a.z * sy, a.y, -a.x * sy + a.z * cy);
    return V(0, hy, .02f) + b + up;
  };
  auto face = [&](int sk) {
    add(hd(V(0, .045f, .032f)), hd(V(0, -.005f, .038f)), .087f, .078f, sk);
    add(hd(V(0, -.03f, .045f)), hd(V(0, -.055f, .062f)), .064f, .040f, sk);
    add(hd(V(-.032f, .052f, .090f)), hd(V(.032f, .052f, .090f)), .024f, .024f, sk);
    add(hd(V(0, .044f, .108f)), hd(V(0, .006f, .1295f)), .0125f, .0140f, sk);
    add(hd(V(0, .002f, .121f)), hd(V(0, -.008f, .114f)), .0135f, .012f, sk);
    add(hd(V(-.010f, -.0235f, .1175f)), hd(V(.010f, -.0235f, .1175f)), .0105f, .0105f, sk);
    add(hd(V(-.009f, -.041f, .114f)), hd(V(.009f, -.041f, .114f)), .0115f, .0115f, sk);
    add(hd(V(-.008f, -.069f, .099f)), hd(V(.008f, -.069f, .099f)), .021f, .021f, sk);
    for (int e = -1; e <= 1; e += 2) {
      add(hd(V(.044f * e, .002f, .078f)), hd(V(.046f * e, -.012f, .066f)), .034f, .034f, sk);
      add(hd(V(.030f * e, .030f, .099f)), hd(V(.036f * e, .030f, .096f)), .016f, .015f, sk);
      if (!p.kind) {
        V q[4] = {hd(V(.019f * e, .0370f, .1140f)), hd(V(.029f * e, .0325f, .1150f)),
                  hd(V(.040f * e, .0330f, .1110f)), hd(V(.050f * e, .0385f, .1010f))};
        for (int i = 0; i < 3; i++) add(q[i], q[i + 1], .0030f, .0030f, LASH);
        add(hd(V(.018f * e, .0715f, .1105f)), hd(V(.046f * e, .0735f, .0975f)), .0036f, .0028f, LASH);
      }
    }
  };
  g.mouth = X(hd(V(0, -.032f, .145f)));
  g.headC = X(hd(V(0, .03f, .03f)));
  g.chest = X(V(0, 1.22f, .05f) + up);
  if (p.kind == 0) {
    add(V(0, 1.36f, 0) + up, hd(V(0, 0, -.02f)), .085f, .085f, COAT);
    add(hd(V(0, .080f, -.045f)), hd(V(0, .01f, -.055f)), .136f, .130f, COAT);
    add(hd(V(0, .06f, -.10f)), hd(V(0, -.05f, -.09f)), .10f, .10f, COAT);
    face(SKIN);
    for (int i = 0; i < 18; i++) {
      auto rg = [&](F q) { return hd(V(sinf(q) * .110f, .020f + cosf(q) * .128f, .050f - .012f * cosf(q))); };
      add(rg(i / 18.f * TAU), rg((i + 1) / 18.f * TAU), .031f, .031f, FUR);
    }
  } else {
    add(V(0, 1.38f, 0) + up, hd(V(0, -.04f, .0f)), .056f, .054f, SKIN);
    face(SKIN);
    add(hd(V(0, .055f, -.018f)), hd(V(0, .03f, -.035f)), .098f, .094f, COAT);
    add(hd(V(0, .10f, .035f)), hd(V(0, .09f, -.01f)), .062f, .075f, COAT);
    add(hd(V(0, .0f, -.06f)), hd(V(0, -.05f, -.055f)), .070f, .055f, COAT);
    for (int i = 0; i < 12; i++) {
      auto rg = [&](F q) { return V(sinf(q) * .080f, 1.432f - .018f * cosf(q), cosf(q) * .076f) + up; };
      add(rg(i / 12.f * TAU), rg((i + 1) / 12.f * TAU), .030f, .030f, COAT);
    }
    for (int i = 0; i < 13; i++) {
      F u = (i - 6) / 6.f;
      F an = u * 1.25f;
      V a0 = hd(
          V(sinf(an) * .088f, .105f - .055f * fabsf(u) + .012f * sinf(i * 2.4f), -.050f - .040f * cosf(an)));
      V dn = V(.10f * sinf(an) + .12f * fsin(p.t * 2.6f + i * 1.9f) * w,
               -.95f + .75f * w + .10f * sinf(i * 3.1f), -.35f - .75f * w);
      V b0 = a0;
      for (int j = 0; j < 3; j++) {
        V nx = b0 + nrm(dn + V(.25f * fsin(p.t * 3.7f + i * 1.3f - j) * w,
                               .35f * w * fsin(p.t * 4.9f + i * .9f - j * 1.2f) - .10f * j, 0)) *
                        (.042f + .012f * fabsf(sinf(i * 1.7f)));
        add(b0, nx, .023f - .006f * j, .017f - .006f * j, COAT);
        b0 = nx;
      }
    }
    for (int e = -1; e <= 1; e += 2)
      add(hd(V(.088f * e, .012f, .0f)), hd(V(.090f * e, -.015f, .004f)), .016f, .012f, SKIN);
  }
  // arms
  F rs = p.kind ? .88f : 1;
  for (int k = 0; k < 2; k++) {
    F sx = k ? -1 : 1;
    V sh = V((p.kind ? .175f : .165f) * sx, p.kind ? 1.36f : 1.33f, 0) + up;
    V h = p.handW[k] ? unX(p.hand[k]) : p.hand[k] + up;
    V el = ik(sh, h, .285f, .265f, V(.45f * sx, -1, -.5f));
    {
      V d = h - sh;
      F l = len(d);
      if (l > .545f) h = sh + d * (.545f / l);
    }
    add(sh, el, .074f * rs, .058f * rs, COAT);
    add(el, h, .058f * rs, .046f * rs, COAT);
    V d = nrm(h - el);
    V pn = p.palm[k];
    pn = nrm(pn - d * dot(pn, d));
    V wd = nrm(cross(d, pn)) * (-sx);
    g.handP[k] = X(h + d * .10f);
    if (p.kind == 0) {
      add(h + d * .004f, h + d * .022f, .053f, .055f, FUR);
      for (int e = -1; e <= 1; e++) {
        V k0 = h + d * .045f + wd * (.021f * e), k1 = h + d * (.108f - .004f * abs(e)) + wd * (.020f * e);
        V dd = nrm(d + pn * (.9f * p.grip));
        V k2 = k1 + dd * (.058f - .012f * abs(e)) - wd * (.005f * e);
        add(k0, k1, .029f, .029f, MITT);
        add(k1, k2, .029f, .0225f, MITT);
      }
      V tb = h + d * .048f + wd * .030f;
      V t2 = tb + nrm(d * .62f + wd * .80f) * .042f;
      add(tb, t2, .0225f, .0195f, MITT);
      add(t2, t2 + nrm(d * .85f + wd * .35f + pn * (.4f * p.grip)) * .026f, .0195f, .0165f, MITT);
    } else {
      for (int e = 0; e < 4; e++) {
        F o_ = (e - 1.5f) * .0205f;
        add(h + d * .022f + wd * (o_ * .75f), h + d * .092f + wd * o_, .0205f, .0165f, SKIN);
        V q = h + d * .096f + wd * o_;
        F cu = p.grip * (1 + .10f * e);
        V dd = d;
        F ln[3] = {.040f, .028f, .022f};
        F lk = (e == 1 ? 1.08f : (e == 3 ? .80f : 1));
        for (int j = 0; j < 3; j++) {
          F a = cu * (.55f + .25f * j);
          dd = nrm(dd * cosf(a) + nrm(pn - dd * dot(pn, dd)) * sinf(a));
          V q2 = q + dd * (ln[j] * lk);
          add(q, q2, .0112f - .0012f * j, .0100f - .0012f * j, SKIN);
          q = q2;
        }
      }
      V tb = h + d * .040f + wd * .030f;
      V t2 = tb + nrm(d * .65f + wd * .75f) * .040f;
      add(tb, t2, .0170f, .0130f, SKIN);
      add(t2, t2 + nrm(d * .85f + wd * .35f + pn * (.4f * p.grip)) * .032f, .0125f, .0100f, SKIN);
    }
  }
  if (p.scarf && p.kind == 0) {
    for (int i = 0; i < 12; i++) {
      auto rg = [&](F q) {
        return V(sinf(q) * .102f, 1.388f + .012f * sinf(q * 2), cosf(q) * .100f + .012f) + up;
      };
      add(rg(i / 12.f * TAU), rg((i + 1) / 12.f * TAU), .044f, .044f, SCARF);
    }
    V a = V(.06f, 1.375f, -.085f) + up;
    const int NS = 20;
    for (int i = 0; i < NS; i++) {
      F u = i / (F)NS;
      F ww = cl(w);
      V dn(.05f * fsin(p.t * 2.2f - u * 5) * ww,
           -(1 - ww * .86f) + .34f * ww * fsin(p.t * 6.2f - u * 7.5f) * (.35f + u) +
               .10f * fsin(p.t * 9.7f - u * 12) * ww,
           -(.10f + .95f * ww));
      if (i < 2) dn = V(0, -.2f, -1);
      V b = a + nrm(dn) * .041f;
      for (int e = -1; e <= 1; e++) {
        V q(.010f * e, .025f * e * (.75f + .5f * u), 0);
        add(a + q, b + q, .0235f, .0235f, SCARF);
      }
      a = b;
    }
  }
  return g;
}
inline vector<Prim> deer(V root, F ang, F ph, F s = 1, F ant = 1, F run = 1, F hp_ = 0) {
  vector<Prim> o;
  V R(cosf(ang), 0, -sinf(ang)), U(0, 1, 0), Fw(sinf(ang), 0, cosf(ang));
  F bob = .075f * sinf(ph) * run, pit = .075f * cosf(ph) * run;
  auto X = [&](V q) {
    F y = q.y + bob + pit * q.z;
    return root + (R * q.x + U * y + Fw * q.z) * s;
  };
  auto XF = [&](V q) { return root + (R * q.x + U * q.y + Fw * q.z) * s; };
  auto add = [&](V a, V b, F ra, F rb) { o.push_back({X(a), X(b), ra * s, rb * s, COAT}); };
  F nk = .05f * sinf(ph + .8f) * run + hp_;
  add(V(0, 1.01f, -.52f), V(0, .99f, -.18f), .205f, .215f);
  add(V(0, .99f, -.18f), V(0, .975f, .18f), .215f, .228f);
  add(V(0, .975f, .18f), V(0, 1.01f, .46f), .228f, .215f);
  add(V(0, 1.09f, .50f), V(0, 1.29f + nk * .6f, .88f), .160f, .100f);
  add(V(0, .98f, .60f), V(0, 1.16f + nk * .5f, .88f), .105f, .075f);
  add(V(0, 1.35f + nk, .92f), V(0, 1.26f + nk * 1.2f, 1.20f), .086f, .048f);
  add(V(0, 1.10f, -.70f), V(0, 1.05f, -.80f), .05f, .035f);
  for (int k = 0; k < 2; k++) {
    F sx = k ? -1 : 1;
    V hn(0, nk, 0);
    add(V(.07f * sx, 1.41f, .86f) + hn, V(.17f * sx, 1.45f, .80f) + hn, .028f, .012f);
    if (ant > 0) {
      V p[6] = {V(.045f * sx, 1.42f, .92f), V(.13f * sx, 1.62f, .74f), V(.24f * sx, 1.86f, .62f),
                V(.31f * sx, 2.08f, .68f),  V(.30f * sx, 2.24f, .84f), V(.24f * sx, 2.32f, .98f)};
      for (auto &q : p) q += hn;
      for (int i = 0; i < 5; i++) add(p[i], p[i + 1], .024f - .002f * i, .022f - .002f * i);
      add(p[0], V(.05f * sx, 1.52f, 1.12f) + hn, .017f, .012f);
      add(V(.05f * sx, 1.52f, 1.12f) + hn, V(.06f * sx, 1.62f, 1.22f) + hn, .013f, .009f);
      add(p[1], V(.15f * sx, 1.72f, 1.02f) + hn, .016f, .010f);
      add(p[3], V(.33f * sx, 2.24f, .60f) + hn, .013f, .008f);
      add(p[4], V(.32f * sx, 2.40f, .80f) + hn, .012f, .007f);
      add(p[2], V(.27f * sx, 1.94f, .46f) + hn, .012f, .007f);
    }
    auto leg = [&](V hip, F a, F zoff, V hint, F l1, F l2, F r0) {
      F sw = .62f * run * sinf(a);
      F li = .30f * run * max(0.f, cosf(a));
      V h = hip;
      h.y += bob + pit * hip.z;
      V ft(hip.x * .85f, .09f + li, hip.z + zoff + sw * .88f);
      V kn = ik(h, ft, l1, l2, hint);
      auto ad = [&](V a_, V b_, F ra, F rb) { o.push_back({XF(a_), XF(b_), ra * s, rb * s, COAT}); };
      ad(h, kn, r0, .042f);
      ad(kn, ft, .040f, .026f);
      ad(ft, ft + V(0, -.05f, .045f), .033f, .030f);
    };
    leg(V(.105f * sx, .90f, .42f), ph + (k ? .55f : 0), .02f, V(0, 0, 1), .42f, .46f, .082f);
    leg(V(.11f * sx, .95f, -.50f), ph + 2.5f + (k ? .45f : 0), -.02f, V(0, 0, -1), .48f, .50f, .115f);
  }
  return o;
}
// ---- gait: feet locked to prints
struct Walk {
  function<V(F)> path;
  F L = .62f, g = .095f, duty = .18f;
  F lift = .13f;
  int k0 = 0;
  F stopAt = 1e9f;
  double tb = 0; /*time of step 0*/
  F per = .54055f;
  F s0 = 0;
  F S(F k) const { return s0 + L * min(k, stopAt); }
  F phi(F t) const { return (t - tb) / per; }
  V plant(int k, F *ang = nullptr) const {
    F s = S(k);
    V p = path(s), q = path(s + .05f);
    F a = atan2f(q.x - p.x, q.z - p.z);
    if (ang) *ang = a;
    F sd = (k & 1) ? 1 : -1;
    F j = (h1(k * 77 + 3) - .5f) * .03f;
    return p + V(cosf(a), 0, -sinf(a)) * (g * sd + j);
  }
  F bodyS(F ph) const {
    F k = floorf(ph), f = ph - k;
    F a = (S(k) + S(k - 1)) * .5f, b = (S(k + 1) + S(k)) * .5f;
    return mix(a, b, f) + .03f;
  }
  V at(F t, F *ang = nullptr) const {
    F s = bodyS(phi(t));
    V p = path(s), q = path(s + .05f);
    if (ang) *ang = atan2f(q.x - p.x, q.z - p.z);
    return p;
  }
  void prints(vector<Pr> &v, int k0_, int k1, F sc, F dep, int row) const {
    for (int k = k0_; k <= k1; k++) {
      if (k > stopAt) break;
      F a;
      V p = plant(k, &a);
      Pr r;
      r.x = p.x;
      r.z = p.z;
      r.ang = a + ((k & 1) ? 1 : -1) * .10f;
      r.sc = sc;
      r.dep = dep * (.85f + .3f * h1(k * 31 + 7));
      r.tl = tb + k * per;
      r.row = row;
      r.idx = k;
      v.push_back(r);
    }
  }
  void pose(Eng &E, F t, PP &p, F armA = .26f) const {
    F ph = phi(t);
    F ang;
    V b = at(t, &ang);
    p.ang = ang;
    F sp = stopAt < 1e8f ? 1 - ss(stopAt - 1.2f, stopAt + .1f, ph) : 1;
    F y = 0;
    for (int q = 0; q < 2; q++) {
      int par = q == 0 ? 1 : 0;
      int k = floorf(ph);
      if (((k % 2) + 2) % 2 != par) k--;
      F a0, a1;
      V P0 = plant(k, &a0);
      P0.y = E.Hs(P0.x, P0.z, .5f) - .055f;
      F u = ph - k;
      F lf = 1 + duty;
      if (u < lf || k >= stopAt - .5f) {
        p.foot[q] = P0;
        F r = ss(lf - .35f, lf, u) * sp;
        p.fpit[q] = -.55f * r + .25f * (1 - ss(0, .18f, u)) * sp;
        p.foot[q].y += .05f * r;
        p.fyaw[q] = a0 - ang + ((k & 1) ? 1 : -1) * .10f;
      } else {
        F w = (u - lf) / (2 - lf);
        V P1 = plant(k + 2, &a1);
        P1.y = E.Hs(P1.x, P1.z, .5f) - .055f;
        F e = w * w * (3 - 2 * w);
        p.foot[q] = mix(P0, P1, e);
        p.foot[q].y += (lift * sinf(w * PI) + .05f * (1 - w)) * (sp * .7f + .3f);
        p.fpit[q] = mix(-.55f, .25f, ss(.1f, .8f, w)) * sp;
        p.fyaw[q] = mix(a0, a1, w) - ang;
      }
      y += .5f * (p.foot[q].y + .055f);
    }
    F kk = floorf(ph), ff = ph - kk;
    F a;
    V A = plant(kk), B = plant(kk + 1);
    y = mix(E.Hs(A.x, A.z, .5f), E.Hs(B.x, B.z, .5f), ff) - .03f;
    (void)a;
    p.root = V(b.x, y, b.z);
    p.bob = -.026f * cosf(TAU * (ph - .12f)) * sp * (L / .62f);
    p.roll = .022f * cosf(PI * ph) * sp;
    F sw = sinf(PI * (ph - .35f));
    p.hand[0].z += -armA * sw * sp;
    p.hand[1].z += armA * sw * sp;
    p.hand[0].y += .07f * fabsf(sw) * sp * armA * 3;
    p.hand[1].y += .07f * fabsf(sw) * sp * armA * 3;
    p.t = t;
  }
};
