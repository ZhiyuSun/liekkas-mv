#pragma once
#include "core.h"
struct Mood {
  V amb, moonC, aurC, fogC, hor, zen;
  F stars = 1, expo = 1.75f, fogD = 2200;
};
inline Mood mix(const Mood &a, const Mood &b, F t) {
  Mood m;
  m.amb = mix(a.amb, b.amb, t);
  m.moonC = mix(a.moonC, b.moonC, t);
  m.aurC = mix(a.aurC, b.aurC, t);
  m.fogC = mix(a.fogC, b.fogC, t);
  m.hor = mix(a.hor, b.hor, t);
  m.zen = mix(a.zen, b.zen, t);
  m.stars = mix(a.stars, b.stars, t);
  m.expo = mix(a.expo, b.expo, t);
  m.fogD = mix(a.fogD, b.fogD, t);
  return m;
}
struct Cur {
  V a, b;
  F base, top, fold, seed, I;
  V lo, hi;
};
struct Pr {
  F x, z, ang, sc, dep;
  double tl;
  int row;
  F applied = 0;
  int idx = 0;
};
inline V ember(F h) {
  h = cl(h, 0, 1.2f);
  V a(.42, .035, .012), b(1.0, .26, .05), c(1.0, .60, .24), d(1.0, .84, .55);
  if (h < .35f) return mix(a, b, h / .35f);
  if (h < .75f) return mix(b, c, (h - .35f) / .4f);
  return mix(c, d, cl((h - .75f) / .35f));
}
struct Mat {
  V alb;
  F dens, pt;
  V em;
  F fuzz;
};
enum { COAT, FUR, SKIN, SCARF, BOOT, MITT, LASH };
struct Eng {
  Cam c, c0;
  F t = 0;
  Mood m;
  V moonD = nrm(V(-.8, .33, .35)), aurD = nrm(V(-.35, .28, 1));
  bool sun = false;
  V sunD, sunC;
  vector<Light> L;
  F mtn0 = 300, mtn1 = 2000, mtnA = 1, duneA = .8f, detA = 1, gl1 = 1.4f, gl2 = 1.6f, grain = .42f,
    auMax = .6f;
  V org;
  F focus = 0, aper = 0;
  vector<V> img, sky;
  vector<F> z, zb;
  vector<V> nb;
  vector<signed char> mb;
  vector<F> ed;
  Tex pf;
  V pfC;
  F pfS = 0;
  int gn = 640;
  vector<V> gA, gB;
  bool hasG = false;
  Eng() : img(W * H), sky(W * H), z(W * H), zb(W * H, 1e9f), nb(W * H), mb(W * H, -1), ed(W * H, 0) {}
  // ---- heights
  inline F H0(F x, F zz) {
    F h = dune.hh(x, zz) * duneA;
    F d2 = (x - org.x) * (x - org.x) + (zz - org.z) * (zz - org.z);
    if (d2 > mtn0 * mtn0 && mtnA > 0) h += mtn.hh(x + 900, zz + 300) * ss(mtn0, mtn1, sqrtf(d2)) * mtnA;
    return h;
  }
  inline bool inP(F x, F zz) {
    return pfS > 0 && fabsf(x - pfC.x) < pfS * .497f && fabsf(zz - pfC.z) < pfS * .497f;
  }
  inline F Hh(F x, F zz, F dist = 0) {
    F h = H0(x, zz);
    if (dist < 80) h += det.hh(x, zz) * detA;
    if (inP(x, zz)) h += pf.hh(x - pfC.x + pfS * .5f, zz - pfC.z + pfS * .5f);
    return h;
  }
  F Hs(F x, F zz, F R = 2.5f) {
    F s = 0;
    for (int i = -2; i <= 2; i++)
      for (int j = -2; j <= 2; j++) s += H0(x + i * R * .5f, zz + j * R * .5f);
    return s / 25;
  }
  // ---- prints
  void initP(V cen, F size, int n = 2048) {
    pfC = cen;
    pfS = size;
    pf.alloc(n, size);
  }
  static void prof(const Pr &p, F x, F y, F &dh) {
    F ca = cosf(p.ang), sa = sinf(p.ang);
    F f = (x * sa + y * ca) / p.sc, s = (x * ca - y * sa) / p.sc;
    F wob = .10f * (vn2(x * 30 + p.x * 7, y * 30 + p.z * 9) - .5f);
    F d1 = sqrtf((f - .075f) * (f - .075f) / (.115f * .115f) + s * s / (.062f * .062f)),
      d2 = sqrtf((f + .095f) * (f + .095f) / (.080f * .080f) + s * s / (.052f * .052f));
    F D = min(d1, d2) - max(0.f, .35f - fabsf(d1 - d2)) * .5f + wob;
    F pit = 1 - ss(.78f, 1.25f, D);
    F rim = expf(-(D - 1.55f) * (D - 1.55f) * 5.f) * (.7f + .6f * vn2(x * 22 + p.x, y * 22));
    F drag = expf(-s * s / .0022f) * ss(.12f, .22f, f) * (1 - ss(.26f, .46f, f)) * .35f;
    dh = -pit - drag * .6f + .26f * rim + (pit > .5f ? .05f * (vn2(x * 60, y * 60) - .5f) : 0);
  }
  void setP(Pr &p, F k) {
    if (pfS <= 0 || fabsf(k - p.applied) < 1e-3f) return;
    F dl = (k - p.applied) * p.dep;
    p.applied = k;
    int n = pf.n;
    F px = pfS / n, R = .62f * p.sc;
    F cx = p.x - pfC.x + pfS * .5f, cz = p.z - pfC.z + pfS * .5f;
    int i0 = (cx - R) / px, i1 = (cx + R) / px, j0 = (cz - R) / px, j1 = (cz + R) / px;
    if (i1 < 2 || j1 < 2 || i0 > n - 3 || j0 > n - 3) return;
    i0 = max(i0, 1);
    j0 = max(j0, 1);
    i1 = min(i1, n - 2);
    j1 = min(j1, n - 2);
    for (int j = j0; j <= j1; j++)
      for (int i = i0; i <= i1; i++) {
        F dh;
        prof(p, i * px - cx, j * px - cz, dh);
        pf.d[j * n + i].h += dl * dh;
      }
    F q = 1 / (2 * px);
    for (int j = j0; j <= j1; j++)
      for (int i = i0; i <= i1; i++) {
        pf.d[j * n + i].gx = (pf.d[j * n + i + 1].h - pf.d[j * n + i - 1].h) * q;
        pf.d[j * n + i].gz = (pf.d[(j + 1) * n + i].h - pf.d[(j - 1) * n + i].h) * q;
      }
  }
  // ---- glow map
  F gS = 0;
  V gC;
  void glow0(V cen, F S) {
    gC = cen;
    gS = S;
    gA.assign(gn * gn, V());
    gB.assign(gn * gn, V());
    hasG = true;
  }
  void gsp(vector<V> &g, F x, F zz, F r, V col) {
    F k = gn / gS;
    F fx = (x - gC.x) * k + gn * .5f, fz = (zz - gC.z) * k + gn * .5f;
    F rr = max(r * k, .7f);
    F e = (r * k) * (r * k) / (rr * rr);
    int R = ceilf(rr * 2.83f);
    int i0 = max(0, (int)(fx - R)), i1 = min(gn - 1, (int)(fx + R + 1)), j0 = max(0, (int)(fz - R)),
        j1 = min(gn - 1, (int)(fz + R + 1));
    F q = .5f / (rr * rr);
    for (int j = j0; j <= j1; j++)
      for (int i = i0; i <= i1; i++) {
        F d = ((i - fx) * (i - fx) + (j - fz) * (j - fz)) * q;
        if (d < 4) {
          d = 1 - d * .25f;
          d *= d;
          g[j * gn + i] += col * (e * d * d);
        }
      }
  }
  void gprint(const Pr &p, V col, F wide = 1) {
    F sa = sinf(p.ang), ca = cosf(p.ang);
    gsp(gA, p.x + sa * .05f * p.sc, p.z + ca * .05f * p.sc, .095f * p.sc, col);
    gsp(gA, p.x - sa * .09f * p.sc, p.z - ca * .09f * p.sc, .075f * p.sc, col * .8f);
    gsp(gB, p.x, p.z, .24f * p.sc, col * (.060f * wide));
    gsp(gB, p.x, p.z, .62f * p.sc, col * (.0085f * wide));
  }
  inline bool gsm(F x, F zz, V &a, V &b) {
    F fx = (x - gC.x) * gn / gS + gn * .5f, fz = (zz - gC.z) * gn / gS + gn * .5f;
    if (!(fx > 1 && fz > 1 && fx < gn - 2 && fz < gn - 2)) return false;
    int i = fx, j = fz;
    F u = fx - i, v = fz - j;
    F A = (1 - u) * (1 - v), B = u * (1 - v), C = (1 - u) * v, D = u * v;
    int k = j * gn + i;
    a = gA[k] * A + gA[k + 1] * B + gA[k + gn] * C + gA[k + gn + 1] * D;
    b = gB[k] * A + gB[k + 1] * B + gB[k + gn] * C + gB[k + gn + 1] * D;
    return true;
  }
  // ---- sky
  vector<Cur> cur;
  F auT = 0, auI = 1, fall = 0, reveal = 9;
  V sunGlow;
  F sunDisc = 1;
  F horB = 9;
  static void blurV(vector<V> &s, int w, int h, int rad, int it) {
    static vector<V> t;
    t.resize(w * h);
    F iv = 1.f / (2 * rad + 1);
    for (int k = 0; k < it; k++) {
      for (int j = 0; j < h; j++) {
        V q;
        for (int i = -rad; i <= rad; i++) q += s[j * w + min(max(i, 0), w - 1)];
        for (int i = 0; i < w; i++) {
          t[j * w + i] = q * iv;
          q += s[j * w + min(i + rad + 1, w - 1)] - s[j * w + max(i - rad, 0)];
        }
      }
      static vector<V> col;
      col.assign(w, V());
      for (int j = -rad; j <= rad; j++) {
        V *r = &t[min(max(j, 0), h - 1) * w];
        for (int i = 0; i < w; i++) col[i] += r[i];
      }
      for (int j = 0; j < h; j++) {
        V *o = &s[j * w], *a = &t[min(j + rad + 1, h - 1) * w], *b = &t[max(j - rad, 0) * w];
        for (int i = 0; i < w; i++) {
          o[i] = col[i] * iv;
          col[i] += a[i] - b[i];
        }
      }
    }
  }
  static void splat(vector<V> &b, F x, F y, F r, V col) {
    int R = ceilf(r * 2.4f);
    int x0 = max(0, (int)(x - R)), x1 = min(W - 1, (int)(x + R + 1)), y0 = max(0, (int)(y - R)),
        y1 = min(H - 1, (int)(y + R + 1));
    F k = .5f / (r * r);
    for (int j = y0; j <= y1; j++) {
      F dy = (j - y) * (j - y) * k;
      if (dy > 4) continue;
      V *p = &b[j * W];
      for (int i = x0; i <= x1; i++) {
        F d = (i - x) * (i - x) * k + dy;
        if (d < 4) {
          F e = 1 - d * .25f;
          e *= e;
          e *= e;
          p[i] += col * e;
        }
      }
    }
  }
  void drawSky() {
    const int w2 = W / 2, h2_ = H / 2;
    static vector<V> au, wide;
    au.assign(w2 * h2_, V());
    for (auto &k : cur) {
      int N = 9000 / SC;
      for (int i = 0; i < N; i++) {
        F s = (i + .5f) / N;
        F env = ss(0, .12f, s) * (1 - ss(.85f, 1, s)) *
                (.22f + 1.0f * powf(nt(s * 7 + k.seed * 5 - auT * .05f, auT * .10f + k.seed), 1.5f)) *
                ss(-.12f, .12f, reveal - s);
        if (env < .004f) continue;
        V p = mix(k.a, k.b, s);
        F f = k.fold;
        p.x += f * (nt(s * 5 + k.seed, auT * .07f) - .5f) * 2 +
               f * .35f * (nt(s * 17 + k.seed * 2, auT * .12f) - .5f) * 2;
        p.z += f * 2.6f * (nt(s * 6.3f + k.seed * 3, auT * .06f) - .5f) * 2 +
               f * .6f * (nt(s * 23 + k.seed, auT * .13f) - .5f) * 2;
        F q1 = nt(s * 340 + k.seed + auT * .7f, auT * .45f);
        F str = .35f + .9f * q1 * q1 * nt(s * 60 + k.seed * 4 - auT * .3f, auT * .25f) +
                .5f * nt(s * 130 + 9 + auT * .5f, auT * .4f);
        F I = k.I * 9 * str * env * auI;
        F hh = k.top * (.55f + .9f * nt(s * 46 + k.seed * 7, auT * .2f) * nt(s * 9 + 3, auT * .15f));
        V bp = p;
        bp.y = k.base + 30 * (nt(s * 11 + k.seed, auT * .1f) - .5f);
        V tp = bp;
        tp.y += hh;
        tp.x += hh * .10f;
        F X, Y, Z, X2, Y2, Z2;
        if (!c.proj(bp, X, Y, Z) || !c.proj(tp, X2, Y2, Z2)) continue;
        X *= .5f;
        Y *= .5f;
        X2 *= .5f;
        Y2 *= .5f;
        if (max(X, X2) < 0 || min(X, X2) > w2) continue;
        int y0 = min(max(Y, -4000.f), 9000.f), y1 = min(max(Y2, -9000.f), 9000.f);
        if (y0 <= y1) continue;
        F wt = I * 600.f / Z * SC;
        F vp = 1.15f - fr(auT * .30f + floorf(s * 38 + k.seed) * .37f) * 1.3f;
        F iv = 1.f / (y0 - y1);
        for (int y = min(y0 + 6, h2_ - 1); y >= max(y1, 0); y--) {
          F v = (y0 - y) * iv;
          F vv = max(v, 0.f);
          F xx = X + (X2 - X) * vv;
          int xi = xx;
          if (xx < 0 || xi >= w2 - 1) continue;
          F fx = xx - xi;
          F q = (v < 0 ? expf(v * 140) : 1) * expf(-vv * 3.4f) * (1 - ss(.75f, 1, v));
          if (fall > 0) {
            F g = (v - vp) * 14;
            q += fall * expf(-g * g) * .55f * (1 - vv) * q1;
          }
          V col = mix(k.lo, k.hi, ss(.05f, .62f, v)) * (q * wt);
          au[y * w2 + xi] += col * (1 - fx);
          au[y * w2 + xi + 1] += col * fx;
        }
      }
    }
    for (auto &q : au) {
      F mm = max(q.x, max(q.y, q.z));
      q = q * (1 / (1 + mm / auMax));
    }
    blurV(au, w2, h2_, 1, 2);
    wide = au;
    blurV(wide, w2, h2_, 14 / SC, 2);
    V gd = nrm(sunD), gh = nrm(V(sunD.x, 0, sunD.z));
    for (int y = 0; y < h2_; y++)
      for (int x = 0; x < w2; x++) {
        V d = c.ray(x * 2 + 1, y * 2 + 1);
        F e = max(d.y, 0.f);
        V s = mix(m.hor, m.zen, sqrtf(cl(e * 1.7f)));
        if (sunGlow.x > 0) {
          F az = dot(nrm(V(d.x, 0, d.z)), gh);
          F q = cl(az * .5f + .5f);
          q = q * q * q;
          q *= q;
          q *= expf(-e * horB);
          s += sunGlow * q;
          F sd = dot(d, gd);
          s += sunGlow * (.9f * powf(cl(sd), 220));
        }
        au[y * w2 + x] += wide[y * w2 + x] * .5f + s;
      }
    for (int y = 0; y < H; y++) {
      F fy = max((y - .5f) * .5f, 0.f);
      int j = min((int)fy, h2_ - 2);
      F v = fy - j;
      for (int x = 0; x < W; x++) {
        F fx = max((x - .5f) * .5f, 0.f);
        int i = min((int)fx, w2 - 2);
        F u = fx - i;
        V *p = &au[j * w2 + i];
        V s = (p[0] * (1 - u) + p[1] * u) * (1 - v) + (p[w2] * (1 - u) + p[w2 + 1] * u) * v;
        sky[y * W + x] = s;
      }
    }
    if (sunGlow.x > 0 && sunDisc > 0) {
      F X, Y, Z;
      if (c.proj(c.p + gd * 1000, X, Y, Z)) {
        F r = c.foc * .0155f;
        for (int y = max(0, (int)(Y - r - 2)); y < min(H, (int)(Y + r + 3)); y++)
          for (int x = max(0, (int)(X - r - 2)); x < min(W, (int)(X + r + 3)); x++) {
            F q = cl(r - hypotf(x - X, y - Y) + .5f);
            sky[y * W + x] += sunGlow * (18.f * q * sunDisc);
          }
      }
    }
    Rng q(91);
    int ns = 9000 * min(m.stars, 1.f);
    for (int i = 0; i < ns; i++) {
      F a = q.u() * TAU, e = asinf(q.u());
      F b0 = q.u(), b1 = q.u();
      V d(cosf(e) * sinf(a), sinf(e), cosf(e) * cosf(a));
      F X, Y, Z;
      if (!c.proj(c.p + d * 1000, X, Y, Z) || X < 2 || Y < 2 || X > W - 3 || Y > H - 3) continue;
      F b = powf(b0, 9) * 3.2f + .05f;
      b *= ss(.02f, .30f, d.y) * (.8f + .2f * fsin(t * (2 + 3 * b1) + i));
      splat(sky, X, Y, (.62f + .25f * min(b, 1.5f)), mix(V(.7, .82, 1), V(1, .86, .72), b1 * .6f) * b);
    }
  }
  // ---- light
  inline V lit(V P, V N, F wrap) {
    V s = m.amb * (.55f + .45f * N.y);
    s += m.moonC * max(0.f, dot(N, moonD));
    s += m.aurC * (max(0.f, dot(N, aurD)) * .8f + .2f);
    for (auto &l : L) {
      V d = l.p - P;
      F r2 = dot(d, d);
      F nl = cl((dot(N, d) / sqrtf(r2 + 1e-6f) + wrap) / (1 + wrap));
      s += l.c * (nl / (r2 + l.r * l.r));
    }
    return s;
  }
  // ---- terrain
  function<F(V, V)> shadow;
  function<V(F, F)> field; // extra emissive light on snow
  void terrain() {
    F top = 6 * duneA + 3;
    const F bk_ = fabsf(c.r.y) > .002f ? .985f : .9965f;
    static vector<F> tpv;
    static vector<char> msv;
    tpv.assign(W, .25f);
    msv.assign(W, 0);
    for (int y = H - 1; y >= 0; y--) {
      for (int x = 0; x < W; x++) {
        F &tp = tpv[x];
        char &miss = msv[x];
        int k = y * W + x;
        if (miss) {
          img[k] = sky[k];
          z[k] = 1e9f;
          continue;
        }
        V d = c.ray(x + .5f, y + .5f);
        F tt = max(.2f, tp * bk_ - .003f);
        F pt = tt;
        bool hit = false;
        for (int i = 0; i < 700; i++) {
          V p = c.p + d * tt;
          F g = p.y - Hh(p.x, p.z, tt);
          if (g < .0005f * tt + .0003f) {
            hit = true;
            break;
          }
          pt = tt;
          tt += max(g * .68f, (tt < 60 ? .0024f : .0024f + .006f * ss(60, 900, tt)) * tt);
          if (tt > 5200 || (d.y > 0 && p.y > top && (mtnA <= 0 || p.y > 470 * mtnA + top))) break;
        }
        if (!hit) {
          img[k] = sky[k];
          z[k] = 1e9f;
          miss = true;
          continue;
        }
        F a = pt, b = tt;
        for (int i = 0; i < 2; i++) {
          F mm = (a + b) * .5f;
          V p = c.p + d * mm;
          if (p.y - Hh(p.x, p.z, mm) < 0)
            b = mm;
          else
            a = mm;
        }
        tp = b;
        V P = c.p + d * b;
        z[k] = dot(d, c.f) * b;
        F h_, gx, gz;
        dune.s(P.x, P.z, h_, gx, gz);
        gx *= duneA;
        gz *= duneA;
        F ds2 = (P.x - org.x) * (P.x - org.x) + (P.z - org.z) * (P.z - org.z);
        if (mtnA > 0 && ds2 > mtn0 * mtn0) {
          F mk = ss(mtn0, mtn1, sqrtf(ds2)) * mtnA;
          F a1, b1;
          mtn.s(P.x + 900, P.z + 300, h_, a1, b1);
          gx += a1 * mk;
          gz += b1 * mk;
        }
        F df = (1 - (sun ? ss(9, 42, b) : ss(16, 70, b))) * detA;
        if (df > 0) {
          F a1, b1;
          det.s(P.x, P.z, h_, a1, b1);
          gx += a1 * df;
          gz += b1 * df;
        }
        F pit = 0;
        if (inP(P.x, P.z)) {
          F a1, b1, dh;
          pf.s(P.x - pfC.x + pfS * .5f, P.z - pfC.z + pfS * .5f, dh, a1, b1);
          gx += a1;
          gz += b1;
          pit = cl(-dh * 9);
        }
        V em;
        V ga, gb;
        bool hg = hasG && gsm(P.x, P.z, ga, gb);
        if (hg) em = ga * (gl1 * .50f * (1 + 1.2f * pit)) + gb * gl2;
        if (field) em += field(P.x, P.z);
        V N = nrm(V(-gx, 1, -gz));
        if (hg && em.x > .004f && b < 60) {
          V a2, b2;
          F e0 = ga.x * .5f + gb.x * 3, ex = e0, ez_ = e0;
          if (gsm(P.x + .05f, P.z, a2, b2)) ex = a2.x * .5f + b2.x * 3;
          if (gsm(P.x, P.z + .05f, a2, b2)) ez_ = a2.x * .5f + b2.x * 3;
          F qx = ex - e0, qz = ez_ - e0, ql = sqrtf(qx * qx + qz * qz) + e0 * .02f + 1e-6f;
          F k_ = cl(.92f + 1.9f * (N.x * qx + N.z * qz) / ql, .12f, 2.3f);
          em = em * k_;
        }
        V s = lit(P, N, .25f) * (1 - .55f * pit);
        if (sun) {
          F nl = dot(N, sunD);
          F sh = 1;
          if (nl > 0) {
            if (shadow) sh = min(sh, shadow(P, sunD));
            if (sh > 0 && b < 90) {
              F q = .03f;
              for (int i = 0; i < 11 && sh > .01f; i++) {
                V p = P + sunD * q;
                F g = p.y - Hh(p.x, p.z, b);
                sh = min(sh, cl(g / (q * .030f) + .5f));
                q *= 1.86f;
              }
            }
            s += sunC * (nl * sh);
          }
        }
        F fp = b / c.foc;
        F gzz = max(fabsf(dot(d, N)), .02f);
        F lod = log2f(max(1.5f * fp / sqrtf(gzz), .0008f));
        int Lv = floorf(lod);
        F f2 = lod - Lv;
        F g = 0;
        for (int q = 0; q < 2; q++) {
          F ics = exp2f(-(Lv + q));
          int ci = floorf(P.x * ics), cj = floorf(P.z * ics);
          F r = h2(ci, cj, Lv + q + 40);
          F v = r > .90f ? 2.4f + 5 * (r - .9f) * 10 * (r > .985f) : .58f + .5f * r;
          g += v * (q ? f2 : 1 - f2);
        }
        F gk = ss(.02f, .14f, gzz) * (1 - .65f * ss(60, 400, b)) * grain;
        g = mix(1.f, g, gk);
        s = s * (g * .90f) + em * mix(1, g, .6f);
        F fg = 1 - expf(-powf(b / m.fogD, 1.2f));
        V fc = m.fogC;
        if (d.y > 0) fc = mix(fc, mix(m.hor, m.zen, sqrtf(cl(d.y * 1.7f))), ss(0, .05f, d.y));
        img[k] = mix(s, fc, fg);
      }
    }
  }
  // ---- background depth of field (before figures)
  F coc(F zz) { return aper > 0 ? aper * fabsf(1 / focus - 1 / zz) * c.foc : 0; }
  void dof() {
    if (aper <= 0) return;
    int w4 = W / 4, h4 = H / 4;
    static vector<V> a, b, e;
    a.assign(w4 * h4, V());
    for (int j = 0; j < h4; j++)
      for (int i = 0; i < w4; i++) {
        V s;
        for (int y = 0; y < 4; y++)
          for (int x = 0; x < 4; x++) {
            V p = img[(j * 4 + y) * W + i * 4 + x];
            s += p * (1 / (1 + max(p.x, max(p.y, p.z)) * .3f));
          }
        a[j * w4 + i] = s * (1.f / 16);
      }
    b = a;
    blurV(a, w4, h4, 1, 2);
    blurV(b, w4, h4, max(1, 3 / SC + 1), 3);
    e = b;
    blurV(e, w4, h4, max(2, 9 / SC), 3);
    for (int y = 0; y < H; y++)
      for (int x = 0; x < W; x++) {
        int k = y * W + x;
        F r = coc(z[k]) * SC;
        if (r < .8f) continue;
        F fx = cl((x - 1.5f) / 4, 0, w4 - 1.01f), fy = cl((y - 1.5f) / 4, 0, h4 - 1.01f);
        int i = fx, j = fy;
        F u = fx - i, v = fy - j;
        auto g = [&](vector<V> &t) {
          V *p = &t[j * w4 + i];
          return (p[0] * (1 - u) + p[1] * u) * (1 - v) + (p[w4] * (1 - u) + p[w4 + 1] * u) * v;
        };
        if (r < 5)
          img[k] = mix(img[k], g(a), ss(.8f, 5, r));
        else if (r < 14)
          img[k] = mix(g(a), g(b), (r - 5) / 9);
        else
          img[k] = mix(g(b), g(e), cl((r - 14) / 26));
      }
  }
  // ---- rasterise swept spheres
  int bx0, bx1, by0, by1;
  void raster(const vector<Prim> &P, F q = .10f) {
    bx0 = W;
    by0 = H;
    bx1 = by1 = -1;
    for (auto &p : P) {
      F X, Y, Z, X2, Y2, Z2;
      if (!c.proj(p.a, X, Y, Z) || !c.proj(p.b, X2, Y2, Z2)) continue;
      F r1 = p.ra / Z * c.foc, r2 = p.rb / Z2 * c.foc;
      bx0 = min(bx0, (int)min(X - r1, X2 - r2) - 1);
      bx1 = max(bx1, (int)max(X + r1, X2 + r2) + 2);
      by0 = min(by0, (int)min(Y - r1, Y2 - r2) - 1);
      by1 = max(by1, (int)max(Y + r1, Y2 + r2) + 2);
    }
    bx0 = max(bx0, 0);
    by0 = max(by0, 0);
    bx1 = min(bx1, W - 1);
    by1 = min(by1, H - 1);
    for (int y = by0; y <= by1; y++)
      for (int x = bx0; x <= bx1; x++) {
        zb[y * W + x] = 1e9f;
        mb[y * W + x] = -1;
      }
    for (auto &p : P) {
      F l = len(p.b - p.a);
      F rr = min(p.ra, p.rb);
      F X, Y, Z;
      if (!c.proj(p.a, X, Y, Z)) continue;
      F lp = l / Z * c.foc;
      int n = 1 + min(l / max(rr * q, .001f), lp / .7f);
      n = min(n, 90);
      for (int i = 0; i <= n; i++) {
        F s = i / (F)n;
        V qv = mix(p.a, p.b, s);
        F r = mix(p.ra, p.rb, s);
        if (!c.proj(qv, X, Y, Z)) continue;
        F pr = r / Z * c.foc;
        int x0 = max(0, (int)(X - pr)), x1 = min(W - 1, (int)(X + pr + 1)), y0 = max(0, (int)(Y - pr)),
            y1 = min(H - 1, (int)(Y + pr + 1));
        F ip = 1 / pr;
        for (int y = y0; y <= y1; y++) {
          F v = (y + .5f - Y) * ip;
          F e0 = 1 - v * v;
          if (e0 < 0) continue;
          for (int x = x0; x <= x1; x++) {
            F u = (x + .5f - X) * ip;
            F e = e0 - u * u;
            if (e < 0) continue;
            e = sqrtf(e);
            F zz = Z - r * e;
            int k = y * W + x;
            if (zz < zb[k]) {
              zb[k] = zz;
              nb[k] = V(u, v, e);
              mb[k] = p.m;
            }
          }
        }
      }
    }
  }
  // interior creases are damped, only true silhouettes keep the rim
  void edges(F rad, F jump, F keep) {
    F Zc = 1e9f;
    for (int y = by0; y <= by1; y += 4)
      for (int x = bx0; x <= bx1; x += 4) {
        F q = zb[y * W + x];
        if (q < Zc) Zc = q;
      }
    if (Zc > 1e8f) return;
    F r = max(rad / Zc * c.foc, .7f);
    auto brk = [&](int a, int b) { return mb[b] < 0 || zb[b] > zb[a] + jump; };
    const F BIG = 1e6f;
    for (int y = by0; y <= by1; y++) {
      F d = 0;
      for (int x = bx0; x <= bx1; x++) {
        int k = y * W + x;
        if (mb[k] < 0) {
          d = 0;
          continue;
        }
        if (x == 0)
          d = BIG;
        else if (brk(k, k - 1))
          d = 0;
        else
          d += 1;
        ed[k] = d;
      }
      d = 0;
      for (int x = bx1; x >= bx0; x--) {
        int k = y * W + x;
        if (mb[k] < 0) {
          d = 0;
          continue;
        }
        if (x == W - 1)
          d = BIG;
        else if (brk(k, k + 1))
          d = 0;
        else
          d += 1;
        ed[k] = min(ed[k], d);
      }
    }
    static vector<F> dc;
    dc.assign(W, 0);
    for (int y = by0; y <= by1; y++)
      for (int x = bx0; x <= bx1; x++) {
        int k = y * W + x;
        if (mb[k] < 0) {
          dc[x] = 0;
          continue;
        }
        if (y == 0)
          dc[x] = BIG;
        else if (brk(k, k - W))
          dc[x] = 0;
        else
          dc[x] += 1;
        ed[k] = min(ed[k], dc[x]);
      }
    dc.assign(W, 0);
    for (int y = by1; y >= by0; y--)
      for (int x = bx0; x <= bx1; x++) {
        int k = y * W + x;
        if (mb[k] < 0) {
          dc[x] = 0;
          continue;
        }
        if (y == H - 1)
          dc[x] = BIG;
        else if (brk(k, k + W))
          dc[x] = 0;
        else
          dc[x] += 1;
        F d = min(ed[k], dc[x]) / r;
        ed[k] = keep + (1 - keep) * expf(-d * d);
      }
  }
  static V surf(const Prim &p, Rng &q, V &N) {
    V ax = p.b - p.a;
    F l = len(ax);
    V A = l > 1e-5f ? ax * (1 / l) : V(0, 1, 0);
    V s = nrm(fabsf(A.y) < .9f ? cross(A, V(0, 1, 0)) : cross(A, V(1, 0, 0))), t = cross(A, s);
    F caps = .8f * (p.ra + p.rb);
    F u = q.u() * (l + caps);
    F th = q.u() * TAU;
    F e0 = q.u(), z0 = q.u();
    F ct = fsin(th + PI / 2), st = fsin(th);
    if (u < l) {
      F k = u / l;
      N = s * ct + t * st;
      return p.a + ax * k + N * mix(p.ra, p.rb, k);
    }
    bool e = e0 < p.rb / (p.ra + p.rb);
    F r = sqrtf(1 - z0 * z0);
    N = (s * ct + t * st) * r + A * (e ? z0 : -z0);
    return (e ? p.b : p.a) + N * (e ? p.rb : p.ra);
  }
  static void cumul(const vector<Prim> &P, const vector<Mat> *M, vector<F> &cum, F &tot) {
    tot = 0;
    cum.clear();
    for (auto &p : P) {
      tot += (len(p.b - p.a) + .8f * (p.ra + p.rb)) * (p.ra + p.rb) * (M ? (*M)[p.m].dens : 1);
      cum.push_back(tot);
    }
  }
  // solid traveller
  void body(const vector<Prim> &P, const vector<Mat> &M, uint32_t seed, int npts, V rimC, F rimP, F base) {
    raster(P, .16f);
    edges(.055f, .07f, .42f);
    npts /= (SC * SC);
    V Lx = c.r, Ly = c.u * -1.f;
    for (int y = by0; y <= by1; y++)
      for (int x = bx0; x <= bx1; x++) {
        int k = y * W + x;
        if (mb[k] < 0 || zb[k] > z[k] + .02f) continue;
        const Mat &mm = M[mb[k]];
        V e = nb[k];
        V N = Lx * e.x + Ly * e.y - c.f * e.z;
        V d = c.ray(x, y);
        V Pp = c.p + d * (zb[k] / dot(d, c.f));
        V s = lit(Pp, N, .1f) * mm.alb;
        if (sun) s += sunC * mm.alb * max(0.f, dot(N, sunD));
        F f = powf(cl(1 + dot(N, d)), rimP) * ed[k];
        s += rimC * (f * (.35f + .65f * cl(N.y * .6f + .5f)));
        s += mm.em;
        img[k] = s * base;
        z[k] = zb[k];
      }
    static vector<F> cum;
    F tot;
    cumul(P, &M, cum, tot);
    Rng q(seed);
    for (int i = 0; i < npts; i++) {
      F a = q.u() * tot;
      int j = std::lower_bound(cum.begin(), cum.end(), a) - cum.begin();
      if (j >= (int)P.size()) j = P.size() - 1;
      auto &p = P[j];
      const Mat &mm = M[p.m];
      V N;
      V pos = surf(p, q, N);
      F u1 = q.u(), u2 = q.u(), b = q.u();
      F fz = mm.fuzz * u1 * u2;
      pos += N * (fz + .003f);
      V d = pos - c.p;
      if (dot(N, d) > 0 && fz < .004f) continue;
      F X, Y, Z;
      if (!c.proj(pos, X, Y, Z) || X < 1 || Y < 1 || X > W - 2 || Y > H - 2) continue;
      int k = (int)Y * W + (int)X;
      if (Z > z[k] + .03f) continue;
      V s = lit(pos, N, .15f) * mm.alb;
      if (sun) s += sunC * mm.alb * max(0.f, dot(N, sunD));
      d = nrm(d);
      F f = powf(cl(1 + dot(N, d)), rimP) * (mb[k] >= 0 ? ed[k] : 1.f);
      s += rimC * (f * (.35f + .65f * cl(N.y * .6f + .5f)));
      s += mm.em;
      b = .3f + 1.6f * b * b * b * b + (b > .985f ? 2.f : 0);
      F r = sqrtf(.0013f * .0013f / (Z * Z) * c.foc * c.foc);
      r = cl(r, .55f, 1.7f / SC + .2f);
      splat(img, X, Y, r, s * (b * mm.pt));
    }
  }
  // dust figures
  struct Dust {
    int n;
    F heat = .6f, bright = .1f, spread = 1, t = 0, prog = 1, minr = .55f, solid = .5f;
    V wind = V(-.75, .4, .05);
    function<F(V)> coh, mask;
    function<V(F, F, F)> src;
    function<V(F, F)> away;
    F gone = 0;
    F er = .05f, ej = .18f, ek = .10f;
  };
  void dust(const vector<Prim> &P, uint32_t seed, const Dust &D) {
    raster(P, .22f);
    edges(D.er, D.ej, D.ek);
    F vis = ss(.35f, 1, D.prog) * (1 - ss(0, .7f, D.gone));
    if (D.solid > 0 && vis > 0)
      for (int y = by0; y <= by1; y++)
        for (int x = bx0; x <= bx1; x++) {
          int k = y * W + x;
          if (mb[k] < 0 || zb[k] > z[k] + .02f) continue;
          V d = c.ray(x, y);
          V Pp = c.p + d * (zb[k] / dot(d, c.f));
          F ch = cl(D.coh ? D.coh(Pp) : .95f) * vis;
          if (D.mask) ch *= D.mask(Pp);
          V e = nb[k];
          F fr_ = (1 - e.z) * ed[k];
          img[k] = img[k] * (1 - D.solid * ch) +
                   ember(D.heat * .55f) * (D.bright * .55f * ch * (.20f + .9f * fr_ * fr_));
        }
    static vector<F> cum;
    F tot;
    cumul(P, nullptr, cum, tot);
    int n = D.n / (SC * SC);
    Rng q(seed);
    for (int i = 0; i < n; i++) {
      F a = q.u() * tot;
      int j = std::lower_bound(cum.begin(), cum.end(), a) - cum.begin();
      if (j >= (int)P.size()) j = P.size() - 1;
      V N;
      V pos = surf(P[j], q, N);
      F r1 = q.u(), r2 = q.u(), r3 = q.u(), r4 = q.u();
      F mk = D.mask ? D.mask(pos) : 1;
      if (mk < .01f) continue;
      F ch = D.coh ? D.coh(pos) : .95f;
      F free = powf(r1, 1 + 4 * ch) * (1 - ch * .93f);
      V dr = drift(pos * 1.6f + V(r3 * .3f, 0, 0), D.t + r3 * .8f);
      V p2 = pos + (D.wind * (free * 1.5f) + dr * (.34f * free)) * D.spread + N * (.012f * r2);
      F k1 = 1;
      if (D.prog < 1 && D.src) {
        k1 = ez((D.prog * 1.75f - r4 * .75f));
        if (k1 < .999f) {
          V s = D.src(r1, r2, r3);
          V o = mix(s, p2, k1);
          F ar = sinf(k1 * PI);
          o.y += ar * (.10f + .75f * r3 * r2);
          F an = (1 - k1) * 5.f + r3 * TAU + D.t * .6f;
          F ra = ar * (.10f + .55f * r1 * r1);
          o.x += cosf(an) * ra;
          o.z += sinf(an) * ra;
          o += drift(s * 1.1f + V(0, k1 * 2, 0), D.t * .7f + r2) * (.20f * ar);
          p2 = o;
        }
      }
      F g = 0;
      if (D.gone > 0) {
        g = ez(D.gone * 1.6f - r4 * .6f);
        if (g > 0) {
          V w = D.away ? D.away(r2, r3) : V(0, 1, 0);
          p2 += w * g + drift(pos * 1.3f + V(0, g, 0), D.t + r3) * (.45f * g);
        }
      }
      bool freeP = free > .10f || k1 < .98f || g > .02f;
      F fm = (k1 < .98f || g > .02f) ? 1 : ss(.10f, .40f, free);
      F X, Y, Z;
      if (!c.proj(p2, X, Y, Z) || X < 1 || Y < 1 || X > W - 2 || Y > H - 2) continue;
      int k = (int)Y * W + (int)X;
      if (Z > z[k] + .03f) continue;
      if (!freeP && mb[k] >= 0 && Z > zb[k] + .011f) continue;
      V d = nrm(pos - c.p);
      F f = 1 - fabsf(dot(N, d));
      f = powf(cl(f), 1.6f) * (mb[k] < 0 ? 1.f : mix(ed[k], 1.f, fm));
      F b = .27f + 1.45f * f;
      b *= .35f + 1.9f * r3 * r3 * r3 * r3 + (r3 > .992f ? 4.f : 0);
      if (mb[k] >= 0) b *= mix(cl(fabsf(dot(N, d)) * 1.25f, .12f, 1), 1.f, max(ed[k], fm));
      b *= mix(.55f, 1, ch) * (1 - .55f * min(free, 1.f)) * mix(.7f, 1, k1) * (1 - g) * (1 - .3f * g) * mk;
      F ht = D.heat * (.55f + .65f * f) * (1 - .5f * free) * (1 - .4f * g);
      F rr = cl(.0019f / Z * c.foc * (.7f + .7f * r2), D.minr, 2.6f / SC + .3f);
      splat(img, X, Y, rr, ember(ht) * (b * D.bright));
    }
  }
  // point sprite with dof + motion blur; col = brightness of a sharp sprite of its true size
  void mote(V p, V v, F size, V col, F minr = .55f) {
    F X, Y, Z;
    if (!c.proj(p, X, Y, Z) || X < -60 || Y < -60 || X > W + 60 || Y > H + 60) return;
    int xi = cl(X, 0, W - 1), yi = cl(Y, 0, H - 1);
    if (Z > z[yi * W + xi] + .02f) return;
    F r = size / Z * c.foc;
    F cc = coc(Z) * .45f;
    F rr = sqrtf(r * r + cc * cc);
    rr = cl(rr, minr, 46.f / SC);
    F e = min(1.f, (r * r) / (rr * rr));
    if (e < .0008f) return;
    F X0, Y0, Z0;
    if (!c0.proj(p - v * (1 / 48.f), X0, Y0, Z0)) {
      X0 = X;
      Y0 = Y;
    }
    F dx = X - X0, dy = Y - Y0;
    F l = sqrtf(dx * dx + dy * dy);
    if (l > 220.f / SC) {
      dx *= 220.f / SC / l;
      dy *= 220.f / SC / l;
      l = 220.f / SC;
    }
    int n = 1 + l / (rr * 1.15f);
    n = min(n, 40);
    V cc_ = col * (e / (n > 1 ? powf(n, .75f) : 1));
    for (int i = 0; i < n; i++) {
      F s = n > 1 ? i / (F)(n - 1) : 0;
      splat(img, X - dx * s, Y - dy * s, rr, cc_);
    }
  }
  void snow(int n, V cen, V ext, V vel, F bright, F size = .0022f) {
    n /= SC;
    Rng q(4242);
    for (int i = 0; i < n; i++) {
      F u = q.u(), v = q.u(), w = q.u(), s = q.u(), g = q.u();
      F sp = .7f + .6f * g;
      V p;
      p.x = cen.x + (fr(u + vel.x * sp * t / ext.x - cen.x / ext.x) - .5f) * ext.x;
      p.y = cen.y + (fr(v + vel.y * sp * t / ext.y - cen.y / ext.y) - .5f) * ext.y;
      p.z = cen.z + (fr(w + vel.z * sp * t / ext.z - cen.z / ext.z) - .5f) * ext.z;
      p.x += .10f * fsin(t * 1.3f + i);
      p.z += .08f * fsin(t * 1.1f + i * 2);
      F Z = dot(p - c.p, c.f);
      if (Z < .35f) continue;
      V l = lit(p, V(0, 1, 0), 1);
      F ff = min(1.f, (Z - .35f) * 1.5f);
      mote(p, vel * sp, size * (.6f + s), (l + m.amb * 1.5f) * (bright * (.4f + u) * ff * 1.6f), .6f);
    }
  }
  // ---- post
  F fade = 1;
  V tint = V(1, 1, 1);
  vector<uint8_t> out;
  function<void(vector<uint8_t> &)> overlay;
  void post(F bloom, F vig, int fseed) {
    int w4 = W / 4, h4 = H / 4;
    static vector<V> a, b1, b2, b3;
    a.assign(w4 * h4, V());
    for (int j = 0; j < h4; j++)
      for (int i = 0; i < w4; i++) {
        V s;
        for (int y = 0; y < 4; y++)
          for (int x = 0; x < 4; x++) {
            V p = img[(j * 4 + y) * W + i * 4 + x];
            F mm = max(p.x, max(p.y, p.z));
            s += p * (1 / (1 + mm * .08f));
          }
        a[j * w4 + i] = s * (1.f / 16);
      }
    b1 = a;
    b2 = a;
    b3 = a;
    blurV(b1, w4, h4, max(1, 2 / SC), 3);
    blurV(b2, w4, h4, 8 / SC, 3);
    blurV(b3, w4, h4, 28 / SC, 3);
    for (int k = 0; k < w4 * h4; k++) b1[k] = (b1[k] * 1.2f + b2[k] + b3[k] * .9f) * bloom;
    out.resize(W * H * 3);
    auto T = [](F q) {
      q = max(q, 0.f);
      return (q * (2.51f * q + .03f)) / (q * (2.43f * q + .59f) + .14f);
    };
    for (int y = 0; y < H; y++)
      for (int x = 0; x < W; x++) {
        int k = y * W + x;
        F fx = cl((x - 1.5f) / 4, 0, w4 - 1.01f), fy = cl((y - 1.5f) / 4, 0, h4 - 1.01f);
        int i = fx, j = fy;
        F u = fx - i, v = fy - j;
        V *p = &b1[j * w4 + i];
        V s = img[k] + (p[0] * (1 - u) + p[1] * u) * (1 - v) + (p[w4] * (1 - u) + p[w4 + 1] * u) * v;
        F dx = (x - W / 2.f) / (W / 2.f), dy = (y - H / 2.f) / (H / 2.f);
        s = s * tint * (m.expo * fade * (1 - vig * cl((dx * dx * .8f + dy * dy * .7f) * .8f)));
        F lu = dot(s, V(.21, .72, .07));
        F mx = max(s.x, max(s.y, s.z));
        V sat = mix(s, V(lu, lu, lu), .35f * ss(1.5f, 7, mx));
        V mm(T(sat.x), T(sat.y), T(sat.z));
        F gr = (h2(x, y, fseed) - .5f) * .009f;
        auto E = [&](F q) {
          q = sqrtf(sqrtf(cl(q))); /* q^.25 */
          F g = q * (.0769f + q * (1.0366f - .1138f * q));
          return (uint8_t)(cl(g + gr * (1 - .5f * g)) * 255 + .5f);
        };
        out[k * 3] = E(mm.x);
        out[k * 3 + 1] = E(mm.y);
        out[k * 3 + 2] = E(mm.z);
      }
    if (overlay) overlay(out);
  }
};
