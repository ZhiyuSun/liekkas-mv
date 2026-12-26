#include "rig.h"
static vector<F> ENV, ONS;
static F env(F t) {
  F f = t * 24;
  int i = cl(f, 0, ENV.size() - 2);
  return mix(ENV[i], ENV[i + 1], cl(f - i));
}
static F ons(F t) {
  F f = t * 24;
  int i = cl(f, 0, ONS.size() - 2);
  return mix(ONS[i], ONS[i + 1], cl(f - i));
}
static inline F BT(F n) { return .985f + 1.0811f * n; }
static inline F bp(F t) { return (t - .985f) / 1.0811f; }
static F pulse(F t, F k = 5) { return expf(-k * fr(bp(t)) * 1.08f); }
static vector<Mat> MATS() {
  return {{V(.26, .30, .42), 1.0f, 1.25f, V(), .016f},
          {V(.80, .80, .86), 2.4f, .9f, V(), .042f},
          {V(.95, .66, .54), 1.1f, .55f, V(.004, .002, .0015), .0f},
          {V(.95, .10, .04), 1.3f, 1.0f, V(.040, .003, .001), .018f},
          {V(.17, .18, .24), .8f, 1.0f, V(), .008f},
          {V(.60, .46, .38), 1.f, .9f, V(), .012f},
          {V(.05, .04, .05), 1.f, .3f, V(), .0f}};
}
static const Mood NIGHT{V(.0036, .0078, .025),
                        V(.016, .034, .085),
                        V(.002, .034, .028),
                        V(.004, .020, .034),
                        V(.004, .020, .036),
                        V(.0012, .003, .012),
                        1,
                        1.75f,
                        2200};
static const Mood NIGHT2{V(.0042, .0092, .029),
                         V(.013, .025, .062),
                         V(.004, .034, .030),
                         V(.0045, .014, .032),
                         V(.005, .017, .038),
                         V(.0012, .003, .012),
                         1,
                         1.85f,
                         2200};
static const Mood BLACK{V(.0003, .0007, .0020),
                        V(.0008, .0018, .0050),
                        V(0, 0, 0),
                        V(.0002, .0005, .0015),
                        V(.0006, .0016, .0042),
                        V(.0001, .0003, .0012),
                        .6f,
                        1.75f,
                        2200};
static const Mood STORM{V(.0085, .0150, .031),
                        V(.004, .008, .018),
                        V(0, 0, 0),
                        V(.017, .028, .050),
                        V(.016, .027, .048),
                        V(.006, .011, .024),
                        0,
                        1.75f,
                        45};
static const Mood EMBER{V(.012, .010, .030),
                        V(.020, .022, .060),
                        V(.060, .022, .018),
                        V(.040, .018, .032),
                        V(.045, .020, .035),
                        V(.004, .003, .014),
                        1,
                        1.7f,
                        2200};
static const Mood DAWN{V(.026, .054, .145),
                       V(0, 0, 0),
                       V(.030, .016, .026),
                       V(.34, .14, .13),
                       V(.44, .19, .17),
                       V(.010, .032, .120),
                       .3f,
                       .95f,
                       2600};
static const V teal(.02, .62, .42), viol(.20, .14, .62), blue(.03, .25, .60);
static void auNight(Eng &E, F I = 1) {
  E.cur = {{V(-2300, 0, 1500), V(2600, 0, 2500), 560, 1150, 430, 3.1f, .050f * I, teal, viol},
           {V(-3000, 0, 2900), V(1500, 0, 3500), 700, 1100, 460, 8.7f, .030f * I, V(.02, .5, .5), viol},
           {V(300, 0, 1700), V(2600, 0, 1500), 700, 1000, 300, 5.9f, .018f * I, teal, blue}};
  E.auMax = .62f;
  E.aurD = nrm(V(-.35, .28, 1));
}
static void auMix(Eng &E, F k, F low = 0) {
  V a(.95, .26, .06), b(.40, .05, .34), c(.70, .12, .10), d(.22, .08, .46);
  E.cur = {{V(-2300, 0, 1450), V(2600, 0, 1900), mix(420.f, 150.f, k), 1250, 425, 2.2f, mix(.048f, .055f, k),
            mix(teal, a, k), mix(viol, b, k)},
           {V(-2700, 0, 2300), V(2700, 0, 2500), mix(600.f, 240.f, k), 1250, 440, 6.6f, .034f,
            mix(V(.02, .5, .5), c, k), mix(viol, d, k)},
           {V(-900, 0, 1500), V(900, 0, 1300), mix(500.f, 120.f, k), 1100, 300, 9.4f, .022f * (.4f + .6f * k),
            mix(teal, V(1, .42, .10), k), mix(blue, V(.5, .06, .25), k)}};
  E.auMax = mix(.55f, .42f, k);
  E.aurD = nrm(V(0, .45, 1));
  (void)low;
}
struct Shot {
  const char *nm;
  F a, b;
  function<void(Eng &)> init;
  function<void(Eng &, F, Cam &)> cam;
  function<void(Eng &, F)> draw;
};
static vector<Pr> PR;
static vector<Mat> M;
static void rs(Eng &E) {
  E.pfS = 0;
  E.hasG = false;
  E.L.clear();
  E.cur.clear();
  E.field = nullptr;
  E.shadow = nullptr;
  E.sun = false;
  E.sunGlow = V();
  E.aper = 0;
  E.fall = 0;
  E.reveal = 9;
  E.fade = 1;
  E.tint = V(1, 1, 1);
  E.org = V();
  E.mtn0 = 300;
  E.mtn1 = 2000;
  E.mtnA = 1;
  E.duneA = .8f;
  E.detA = 1;
  E.gl1 = 1.4f;
  E.gl2 = 1.6f;
  E.grain = .42f;
  E.moonD = nrm(V(-.8, .33, .35));
  E.overlay = nullptr;
  E.sunDisc = 1;
  dune.ox = 233;
  dune.oz = 171;
  det.ox = det.oz = 6.3f;
}
static V shake(F t, F a) {
  return V(nt(t * .9f, 3) - .5f + .3f * (nt(t * 2.3f, 4) - .5f),
           nt(t * .8f, 9) - .5f + .3f * (nt(t * 2.1f, 7) - .5f), nt(t * .7f, 21) - .5f) *
         (2 * a);
}
// prints -> relief + glow. fn(p,age)-> (heat, intensity) in x,y
static void drawPr(Eng &E, F t, function<V(const Pr &, F)> fn, F wide = 1) {
  for (auto &p : PR) {
    F a = t - p.tl;
    if (a < 0) {
      E.setP(p, 0);
      continue;
    }
    E.setP(p, ss(0, .10f, a));
    V q = fn(p, a);
    if (q.y > .002f) E.gprint(p, ember(q.x) * q.y, wide);
  }
}
static void risers(Eng &E, F t, int N, F life, F hgt, F I, V wind, function<F(const Pr &)> w,
                   F size = .0026f) {
  int j = 0;
  for (auto &p : PR) {
    j++;
    F a = t - p.tl;
    if (a < 0) continue;
    F ww = w(p);
    if (ww <= .01f) continue;
    int n = N / (SC > 1 ? 2 : 1);
    for (int i = 0; i < n; i++) {
      uint32_t h = hu(p.idx * 7919u + i * 131u + p.row * 999983u);
      F r1 = h1(h), r2 = h1(h + 1), r3 = h1(h + 2), r4 = h1(h + 3);
      F per = life * (.6f + .8f * r1);
      F cyc = a / per + r2;
      if (cyc < 1) continue;
      F u = fr(cyc);
      V o(p.x + (r3 - .5f) * .17f * p.sc, 0, p.z + (r4 - .5f) * .17f * p.sc);
      o.y = E.Hh(o.x, o.z);
      o.y += hgt * powf(u, .85f) * (.35f + r1);
      o += wind * (u * u * per * .6f);
      o += drift(o * 1.7f + V(r2 * 3, 0, 0), t * .8f + r3 * 3) * (.10f * u);
      F b = ss(0, .10f, u) * (1 - u) * (r4 > .96f ? 4.f : 1.f);
      E.mote(o, wind * .5f + V(0, hgt / per, 0), size * (.5f + r2), ember(.70f - .45f * u) * (I * ww * b));
    }
  }
}
static void puff(Eng &E, F t, F amt, V dir = V()) {
  for (auto &p : PR) {
    F a = t - p.tl;
    if (a < 0 || a > 2.2f) continue;
    V g(p.x, 0, p.z);
    g.y = E.H0(p.x, p.z);
    int n = 260 / (SC > 1 ? 2 : 1);
    for (int i = 0; i < n; i++) {
      uint32_t h = hu(p.idx * 6151u + i * 733u);
      F r1 = h1(h), r2 = h1(h + 1), r3 = h1(h + 2);
      F an = r1 * TAU, sp = (.25f + .9f * r2 * r2);
      F k = (1 - expf(-3.2f * a));
      V o = g + V(cosf(an), 0, sinf(an)) * (.07f + sp * .26f * k) + dir * (k * .12f * r3);
      o.y += (.10f + .50f * r3 * r2) * k * 1.1f - .20f * a * a * r2;
      o += drift(o * 2.f, t + r3 * 5) * (.03f * a);
      bool warm = r3 > .55f;
      F b = expf(-a * (1.4f + 1.2f * r1)) * amt * ss(.02f, .12f, a);
      V l = warm ? ember(.75f - .3f * a) * (b * .45f)
                 : (E.lit(o, V(0, 1, 0), 1) * 2.2f + V(.01, .02, .035) * amt) * b;
      E.mote(o, V(cosf(an) * sp * .6f, .2f, sinf(an) * sp * .6f) * expf(-3.f * a), .0021f * (.6f + r1), l);
    }
  }
}
static void breath(Eng &E, V mouth, V dir, V vel, F t, F t0, F amt, F scale = 1) {
  F a0 = t - t0;
  if (a0 < 0 || a0 > 3.2f) return;
  int n = 7000 / (SC > 1 ? 3 : 1);
  F dur = .75f;
  Rng q(777 + (int)(t0 * 100));
  for (int i = 0; i < n; i++) {
    F e = q.u() * dur, sp = q.u(), gx = q.n(), gy = q.n(), gz = q.n(), r = q.u();
    F a = a0 - e;
    if (a < 0) continue;
    F k = (1 - expf(-2.1f * a)) / 2.1f;
    V o = mouth - vel * (a * .30f) + dir * ((.55f + .75f * sp) * k * scale) +
          V(gx, gy * .8f + .0f, gz) * ((.006f + .15f * k) * scale) + V(0, .07f * a * a * .5f + .03f * a, 0);
    o += drift(o * 3.2f + V(0, 0, r), t * .9f) * (.05f * a * scale);
    F b = expf(-a * 1.35f) * (1 - ss(2.2f, 3.0f, a)) * amt;
    E.mote(o, dir * (.9f * expf(-2.1f * a)), .0023f,
           mix(V(1.0, .52, .22), V(.20, .36, .58), ss(.10f, 1.1f, a)) * (.075f * b), .6f);
  }
}
static Rig trav(Eng &E, const PP &p, V rim, F rimP = 2.4f, F base = .42f, F q = 1) {
  Rig g = person(p);
  F X, Y, Z;
  F hp = 100;
  if (E.c.proj(p.root + V(0, .9f, 0), X, Y, Z)) hp = 1.7f * p.s * E.c.foc * SC / Z;
  int n = cl(1.05f * hp * hp * q, 9000, 950000);
  E.body(g.P, M, 5, n, rim, rimP, base);
  return g;
}
static void dustP(Eng &E, const vector<Prim> &P, uint32_t sd, V at, F h, Eng::Dust D, F q = 1,
                  int cap = 420000) {
  F X, Y, Z;
  F hp = 100;
  if (E.c.proj(at + V(0, h * .5f, 0), X, Y, Z))
    hp = h * E.c.foc * SC / Z;
  else
    return;
  if (X < -W * .9f || X > W * 1.9f) return;
  D.n = cl(.80f * hp * hp * q, 2500, cap);
  F sc = hp / 640;
  if (sc < 1) D.bright *= mix(1.55f, 1, sc);
  E.dust(P, sd, D);
}
static void begin(Eng &E, F t, F I = 1) {
  E.auT = t;
  E.auI = I;
}
static V rimN(.040, .17, .225), rimE(.34, .11, .05), rimG(.62, .27, .10);
static vector<Shot> SH;
#include "shots_a.inc"
#include "shots_b.inc"
static vector<uint8_t> loadMask(const char *f) {
  vector<uint8_t> v(1920 * 1080);
  FILE *h = fopen(f, "rb");
  if (h) {
    if (fread(v.data(), 1, v.size(), h) != v.size()) {
    }
    fclose(h);
  }
  return v;
}
static void text(Eng &E, vector<uint8_t> &o, const vector<uint8_t> &mk, F in, F outp, V col, F al = 1) {
  for (int y = 0; y < H; y++)
    for (int x = 0; x < W; x++) {
      int sx = x * 1920 / W, sy = y * 1080 / H;
      int a = mk[sy * 1920 + sx];
      if (!a) continue;
      F th = .65f * h2(sx / 2, sy / 2, 31) + .35f * nt(sx * .012f, sy * .02f);
      F k = ss(th * .8f, th * .8f + .2f, in) * (1 - ss(th * .8f, th * .8f + .2f, outp));
      F q = a / 255.f * k * al;
      if (q <= 0) continue;
      uint8_t *p = &o[(y * W + x) * 3];
      p[0] = mix(p[0], col.x * 255, q);
      p[1] = mix(p[1], col.y * 255, q);
      p[2] = mix(p[2], col.z * 255, q);
    }
}
int main(int ac, char **av) {
  loadTex();
  M = MATS();
  {
    FILE *f = fopen("audio.txt", "r");
    float a, b;
    while (fscanf(f, "%f %f", &a, &b) == 2) {
      ENV.push_back(a);
      ONS.push_back(b);
    }
    fclose(f);
  }
  auto TT = loadMask("title.raw"), CT = loadMask("credit.raw");
  buildA();
  buildB();
  static Eng E;
  int cur = -1;
  auto frame = [&](F t, int fi) {
    int k = 0;
    while (k + 1 < (int)SH.size() && t >= SH[k].b - 1e-4f) k++;
    Shot &s = SH[k];
    if (k != cur) {
      cur = k;
      rs(E);
      PR.clear();
      if (s.init) s.init(E);
    }
    E.L.clear();
    E.t = t;
    E.fade = 1;
    E.tint = V(1, 1, 1);
    s.cam(E, t, E.c);
    E.c0 = E.c;
    s.cam(E, max(t - 1 / 48.f, s.a), E.c0);
    Cam cc = E.c;
    E.c = cc;
    s.draw(E, t);
    E.overlay = [&, t](vector<uint8_t> &o) {
      if (t > 21.3f && t < 26.95f)
        text(E, o, TT, cl((t - 21.52f) / 1.6f), cl((t - 25.4f) / 1.4f), V(.97, .97, .95));
      if (t > 199.8f) text(E, o, CT, cl((t - 200.2f) / 1.1f), cl((t - 202.7f) / .9f), V(.86, .84, .80));
    };
    E.post(.12f, .35f, fi);
  };
  if (!strcmp(av[1], "still")) {
    for (int i = 2; i < ac; i++) {
      F t = atof(av[i]);
      int f = lroundf(t * 24);
      cur = -1;
      frame(f / 24.f, f);
      char fn[64];
      snprintf(fn, 64, "out/p%06d.ppm", f);
      FILE *o = fopen(fn, "wb");
      fprintf(o, "P6\n%d %d\n255\n", W, H);
      fwrite(E.out.data(), 1, E.out.size(), o);
      fclose(o);
    }
  } else {
    int a = atoi(av[2]), b = atoi(av[3]), st = ac > 4 ? atoi(av[4]) : 1;
    for (int f = a; f < b; f += st) {
      frame(f / 24.f, f);
      fwrite(E.out.data(), 1, E.out.size(), stdout);
    }
    fflush(stdout);
  }
}
