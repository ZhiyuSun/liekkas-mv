// Shots 18-31: the warmth stands up, the herd, the embrace, the first sun.
static void buildB() {
  // ---------------------------------------------------------------- S18 what she left behind stands up
  static Walk A18, B18;
  A18.path = [](F s) { return V(s, 0, .10f * sinf(s * .8f)); };
  B18.path = [](F s) { return V(s, 0, .10f * sinf(s * .8f) + .14f); };
  SH.push_back(
      {"18 rises", BT(96), BT(100),
       [](Eng &E) {
         dune.ox = 233;
         dune.oz = 171;
         E.duneA = .55f;
         E.mtnA = 1.1f;
         A18.tb = BT(96);
         A18.L = .46f;
         A18.s0 = 1.0f;
         A18.prints(PR, -18, 8, 1.12f, .115f, 0);
         B18.tb = BT(96) + .27f;
         B18.L = .60f;
         B18.s0 = -1.15f;
         vector<Pr> q;
         B18.prints(q, 2, 8, 1.16f, .10f, 1);
         PR.insert(PR.end(), q.begin(), q.end());
         E.initP(V(0, 0, 0), 20);
       },
       [](Eng &E, F t, Cam &c) {
         F u = (t - BT(96)) / 4.32f;
         F y = E.Hs(1.5f, 0, 3);
         F x = mix(.15f, 3.15f, u);
         c.look(V(x + .1f, max(y + 1.05f, E.Hs(x, -6.3f) + .5f), mix(-6.3f, -5.5f, ez(u))) + shake(t, .012f),
                V(x + .05f, y + 1.02f, 0), 28);
       },
       [](Eng &E, F t) {
         F a = t - BT(96);
         E.m = NIGHT2;
         begin(E, t * 1.4f, .6f + .4f * env(t));
         auMix(E, .12f);
         for (auto &k : E.cur) k.base -= 230;
         F form = cl(a / 2.7f);
         PP p;
         A18.pose(E, t, p, .16f);
         p.wind = .45f;
         p.headP = .12f;
         PP q;
         B18.pose(E, t, q, .15f);
         q.kind = 1;
         q.s = 1.05f;
         q.lean = .12f;
         q.wind = .8f;
         q.headP = .02f;
         F re = ez((a - 1.7f) / 1.7f);
         q.hand[0] = mix(q.hand[0], V(.12f, 1.14f, .50f), re);
         q.palm[0] = V(0, -1, .2f);
         q.grip = .25f;
         V cb = q.root;
         E.glow0(V(0, 0, 0), 20);
         E.gl1 = 1.6f;
         E.gl2 = 1.4f;
         drawPr(E, t, [&](const Pr &r, F ag) {
           F d = fabsf(r.x - cb.x);
           F bo = expf(-d * d * .5f);
           if (r.row) return V(.62f, .75f + .8f * expf(-ag * 3));
           return V(.40f + .35f * bo, .45f + .55f * bo);
         });
         E.L.push_back({cb + V(0, 1.05f, -.05f), V(1, .38, .10) * (.17f * ss(.1f, .9f, form)), .5f});
         E.drawSky();
         E.terrain();
         trav(E, p, mix(rimN, rimG, .10f * re), 2.4f, .45f);
         Rig r = person(q);
         Eng::Dust D;
         D.t = t;
         D.heat = .66f;
         D.bright = .125f;
         D.prog = form;
         D.solid = .62f;
         D.spread = 1;
         F gy_ = cb.y, cx = cb.x;
         D.coh = [=](V v) {
           F y = (v.y - gy_) / 1.75f;
           F k = mix(.95f, .35f, form);
           return ss(-.35f + k, .10f + k, y + .45f * (form)) * .96f *
                  (1 - .55f * (1 - .5f * form) * ss(.08f, .36f, -(v.x - cx)));
         };
         D.src = [=](F r1, F r2, F r3) {
           return V(cx - 2.6f * r1 * r1 + .25f, gy_ + .05f * r3, .18f * (r2 - .5f) + .05f);
         };
         D.wind = V(-.8, .38, .05);
         dustP(E, r.P, 77, cb, 1.8f, D, 1.15f);
         risers(
             E, t, 170, 1.7f, .62f, .50f, V(-.10, 0, .05),
             [&](const Pr &u) {
               F d = u.x - cb.x;
               return expf(-d * d * .35f) * (1 - .6f * re);
             },
             .0024f);
         breath(E, person(p).mouth, nrm(V(1, .12f, -.1f)), V(.85f, 0, 0), t, BT(97) + .2f, 2.2f, .95f);
         breath(E, person(p).mouth, nrm(V(1, .12f, -.1f)), V(.85f, 0, 0), t, BT(99), 2.0f, .95f);
         E.snow(6500, V(E.c.p.x, E.c.p.y, -.5f), V(11, 5, 11), V(-.4, -.45, .1), 1.1f);
       }});
  // ---------------------------------------------------------------- S19 hands
  SH.push_back({"19 hands", BT(100), BT(104),
                [](Eng &E) {
                  E.duneA = .5f;
                  E.mtnA = 1;
                },
                [](Eng &E, F t, Cam &c) {
                  F u = (t - BT(100)) / 4.32f;
                  V g = gy(E, V());
                  c.look(g + V(-.13f + .05f * u, 1.02f, mix(-1.30f, -1.12f, ez(u))) + shake(t, .005f),
                         g + V(-.145f, .905f, -.24f), 25);
                },
                [](Eng &E, F t) {
                  F a = t - BT(100);
                  E.m = NIGHT2;
                  begin(E, t * 1.4f, .8f);
                  auMix(E, .2f);
                  for (auto &k : E.cur) k.base -= 330;
                  E.focus = 1.08f;
                  E.aper = .016f;
                  V g = gy(E, V());
                  F tch = 2.16f;
                  F ap = ez(a / tch);
                  F gr = ss(tch, tch + .9f, a);
                  PP p;
                  p.root = g;
                  p.ang = PI / 2;
                  p.foot[0] = g + V(.06f, 0, -.09f);
                  p.foot[1] = g + V(-.06f, 0, .09f);
                  p.t = t;
                  p.wind = .2f;
                  p.scarf = false;
                  p.lean = .05f;
                  p.hand[0] = V(.275f, .965f, -.055f) + V(0, .012f * gr, -.03f * gr + .006f * fsin(t * 1.1f));
                  p.palm[0] = V(-1, 0, .1f);
                  p.grip = mix(.25f, .7f, gr);
                  PP q;
                  q.kind = 1;
                  q.s = 1.05f;
                  q.ang = PI / 2;
                  q.root = g + V(mix(-1.05f, -.47f, ap), 0, -.12f);
                  q.foot[0] = q.root + V(.12f, 0, -.09f);
                  q.foot[1] = q.root + V(-.12f, 0, .09f);
                  q.t = t;
                  q.wind = .3f;
                  q.lean = .10f;
                  q.handW[0] = true;
                  q.hand[0] = g + mix(V(-.62f, 1.02f, -.34f), V(-.150f, .925f, -.305f), ap) +
                              V(.012f * gr, -.010f * gr, .012f * gr);
                  q.palm[0] = V(-1, -.35, -.1);
                  q.grip = mix(.16f, 1.05f, gr);
                  Rig rp = person(p), rq = person(q);
                  V hc = rq.handP[0];
                  F w = ss(.1f, 1, ap);
                  E.L.push_back(
                      {hc + V(-.03f, .02f, -.07f), V(1, .40, .12) * (.012f * w + .009f * gr), .09f});
                  E.drawSky();
                  E.terrain();
                  E.dof();
                  trav(E, p, mix(V(.05, .20, .24), V(.30, .17, .10), gr), 2.1f, .85f, 1.15f);
                  Eng::Dust D;
                  D.t = t;
                  D.heat = .74f;
                  D.bright = .15f;
                  D.solid = .86f;
                  D.minr = .55f;
                  V hh = hc;
                  D.coh = [=](V v) { return .55f + .42f * (1 - ss(.18f, .75f, len(v - hh))); };
                  D.mask = [=](V v) {
                    F k = 1 - ss(.20f, .40f, len(v - hh));
                    return k * k;
                  };
                  D.wind = V(-.5, .25, .0);
                  D.spread = .55f;
                  D.er = .012f;
                  D.ej = .02f;
                  D.ek = .25f;
                  dustP(E, rq.P, 78, q.root, 1.8f, D, .42f, 760000);
                  Rng z(5);
                  for (int i = 0; i < 1300 / (SC > 1 ? 2 : 1); i++) {
                    F r1 = z.u(), r2 = z.n(), r3 = z.n(), r4 = z.n(), b = z.u();
                    F ag = (a - tch) - r1 * 1.2f;
                    if (ag < 0 || ag > 2) continue;
                    V o = hc + V(r2, r3, r4) * .030f + V(r2 * .10f, .10f + .06f * r3, -.06f) * ag;
                    o += drift(o * 5.f, t) * (.03f * ag);
                    E.mote(o, V(0, .1f, 0), .0014f * (.5f + b),
                           ember(.9f - .35f * ag) * (.42f * expf(-ag * 1.6f) * (b > .95f ? 4.f : 1.f)), .6f);
                  }
                  E.snow(3200, g + V(0, .95f, .2f), V(3, 1.8, 3), V(-.15, -.36, .05), 1.2f);
                }});
  // ---------------------------------------------------------------- S20 faces: warmth crosses over
  SH.push_back(
      {"20 faces", BT(104), BT(108),
       [](Eng &E) {
         E.duneA = .5f;
         E.mtnA = 1;
       },
       [](Eng &E, F t, Cam &c) {
         F u = (t - BT(104)) / 4.32f;
         V g = gy(E, V());
         c.look(g + V(mix(.10f, .24f, u), 1.57f, mix(-1.95f, -1.70f, ez(u))) + shake(t, .006f),
                g + V(mix(.20f, .26f, u), 1.50f, 0), 27);
       },
       [](Eng &E, F t) {
         F a = t - BT(104);
         E.m = mix(NIGHT2, EMBER, .35f * ss(1, 4.3f, a));
         begin(E, t * 1.4f, .8f);
         auMix(E, mix(.22f, .5f, ss(0, 4, a)));
         for (auto &k : E.cur) k.base -= 330;
         E.focus = 1.8f;
         E.aper = .020f;
         V g = gy(E, V());
         F tc = ez((a - .25f) / 1.75f);
         F wm = ss(1.5f, 3.4f, a);
         PP p;
         p.root = g;
         p.ang = PI / 2;
         p.foot[0] = g + V(.0f, 0, -.09f);
         p.foot[1] = g + V(0, 0, .09f);
         p.t = t;
         p.wind = .22f;
         p.lean = .03f;
         p.headP = mix(.16f, -.14f, ss(.2f, 1.8f, a)) + .03f * wm;
         p.headY = .10f * wm;
         PP q;
         q.kind = 1;
         q.s = 1.06f;
         q.ang = -PI / 2;
         q.root = g + V(mix(.74f, .62f, tc), -.01f, .03f);
         q.foot[0] = q.root + V(0, 0, .09f);
         q.foot[1] = q.root + V(0, 0, -.09f);
         q.t = t;
         q.wind = .25f;
         q.lean = .05f;
         q.headP = .20f;
         q.handW[1] = true;
         q.hand[1] = g + mix(V(.46f, 1.18f, -.20f), V(.245f, 1.375f, -.125f), tc);
         q.palm[1] = V(1, .1, .35);
         q.grip = mix(.6f, .25f, tc);
         Rig rq = person(q), rp = person(p);
         E.L.push_back({rq.headC + V(-.05f, -.05f, -.16f), V(1, .42, .13) * (.055f + .05f * wm), .16f});
         E.L.push_back({rq.handP[1] + V(.03f, .0f, -.06f), V(1, .44, .14) * (.010f * tc + .012f * wm), .07f});
         E.drawSky();
         E.terrain();
         E.dof();
         trav(E, p, mix(V(.05, .20, .24), V(.40, .20, .09), wm), 2.3f, .6f, 1.1f);
         Eng::Dust D;
         D.t = t;
         D.heat = .72f;
         D.bright = .12f;
         D.solid = .80f;
         F hx = q.root.x;
         D.coh = [=](V v) { return .95f - .75f * ss(.08f, .34f, v.x - hx); };
         D.wind = V(.8, .35, .05);
         D.spread = .7f;
         dustP(E, rq.P, 79, q.root, 1.8f, D, .55f, 760000);
         E.snow(3400, g + V(.2f, 1.5f, .2f), V(4, 2.4, 4), V(-.12, -.34, .05), 1.1f);
       }});
  // ---------------------------------------------------------------- S21 two rows
  static Walk A21, B21;
  A21.path = [](F s) { return V(.36f + .30f * sinf(s * .16f), 0, s); };
  B21.path = [](F s) { return V(-.36f + .30f * sinf(s * .16f), 0, s); };
  auto hold = [](PP &p, PP &q) {
    V m = (p.root + q.root) * .5f;
    V fw(sinf(p.ang), 0, cosf(p.ang));
    m = m + V(0, .93f, 0) + fw * .05f;
    p.handW[1] = true;
    p.hand[1] = m + V(cosf(p.ang), 0, -sinf(p.ang)) * .055f + V(0, .05f, 0);
    q.handW[0] = true;
    q.hand[0] = m - V(cosf(p.ang), 0, -sinf(p.ang)) * .060f + V(0, .05f, 0);
    p.palm[1] = V(0, -.3, -1);
    q.palm[0] = V(0, -.3, -1);
    q.grip = .9f;
  };
  static auto Hold = hold;
  SH.push_back({"21 side by side", BT(108), BT(112),
                [](Eng &E) {
                  dune.ox = 300;
                  dune.oz = 20;
                  E.duneA = .6f;
                  E.mtnA = 1.15f;
                  for (auto *w : {&A21, &B21}) {
                    w->tb = BT(108);
                    w->L = .60f;
                    w->s0 = 2.6f;
                  }
                  B21.k0 = 0;
                  A21.prints(PR, -9, 8, 1.12f, .115f, 0);
                  vector<Pr> q;
                  B21.prints(q, -9, 8, 1.2f, .105f, 1);
                  PR.insert(PR.end(), q.begin(), q.end());
                  E.initP(V(0, 0, 3), 18);
                },
                [](Eng &E, F t, Cam &c) {
                  F u = (t - BT(108)) / 4.32f;
                  V b = A21.at(t);
                  V e = gy(E, V(mix(-.9f, .35f, ez(u)), 0, b.z - mix(4.6f, 4.1f, u)));
                  e.y = E.Hs(0, b.z) + mix(1.25f, 1.75f, u);
                  c.look(e + shake(t, .012f), V(0, E.Hs(0, b.z) + mix(1.15f, 1.3f, u), b.z + .6f), 38);
                },
                [](Eng &E, F t) {
                  F a = t - BT(108);
                  F k = ss(0, 4.3f, a);
                  E.m = mix(NIGHT, EMBER, .35f + .25f * k);
                  begin(E, t * 1.5f, .7f + .5f * env(t));
                  auMix(E, .5f + .2f * k);
                  PP p, q;
                  A21.pose(E, t, p);
                  B21.pose(E, t, q);
                  q.kind = 1;
                  q.s = 1.05f;
                  q.wind = .5f;
                  p.wind = .5f;
                  Hold(p, q);
                  p.headY = -.5f * ss(.6f, 1.6f, a) * (1 - ss(2.9f, 3.8f, a));
                  p.headP = .02f;
                  q.headY = .35f * ss(1.2f, 2.1f, a);
                  E.glow0(V(0, 0, 3), 18);
                  E.gl1 = 1.8f;
                  E.gl2 = 1.4f;
                  drawPr(E, t, [&](const Pr &r, F ag) {
                    if (r.row) return V(.50f + .35f * expf(-ag / 2), .80f + .8f * expf(-ag * 3));
                    return V(.30f + .25f * expf(-ag / 2), .20f + .5f * expf(-ag * 1.6f));
                  });
                  E.L.push_back({q.root + V(.0f, 1.1f, 0), V(1, .38, .10) * .20f, .5f});
                  E.drawSky();
                  E.terrain();
                  trav(E, p, mix(V(.06, .28, .26), rimG, .55f), 2.2f, .5f);
                  Rig rq = person(q);
                  Eng::Dust D;
                  D.t = t;
                  D.heat = .68f;
                  D.bright = .125f;
                  D.solid = .66f;
                  F gy_ = q.root.y;
                  D.coh = [=](V v) { return .55f + .41f * ss(.0f, .9f, v.y - gy_); };
                  D.wind = V(-.2, .45, -.6);
                  D.spread = .7f;
                  dustP(E, rq.P, 80, q.root, 1.8f, D, 1.1f);
                  risers(E, t, 60, 1.8f, .55f, .45f, V(0, 0, -.1), [&](const Pr &r) {
                    F ag = t - r.tl;
                    return r.row ? expf(-ag / 2.2f) : .0f;
                  });
                  puff(E, t, .6f, V(0, 0, -.4));
                  E.snow(6000, E.c.p + V(0, .2f, 4), V(11, 6, 11), V(-.4, -.45, 0), 1.0f);
                }});
  // ---------------------------------------------------------------- herd tools
  struct Dr {
    F x, z, ph, s;
    uint32_t sd;
  };
  static auto deerDraw = [](Eng &E, F t, V at, F ang, F ph, F s, uint32_t sd, F prog, V wd, F run, F heat,
                            F br, F q) {
    at.y = E.Hs(at.x, at.z, .7f);
    F X, Y, Z;
    if (!E.c.proj(at + V(0, 1.2f, 0), X, Y, Z) || X < -W * .5f || X > W * 1.5f || Y > H * 2.2f) return;
    auto P = deer(at, ang, ph, s * 1.05f, 1, run);
    Eng::Dust D;
    D.t = t + sd * .37f;
    D.heat = heat;
    D.bright = br;
    D.solid = .62f * ss(.4f, 1, prog);
    D.ej = .32f;
    D.ek = .16f;
    D.prog = prog;
    V fw(sinf(ang), 0, cosf(ang));
    D.coh = [=](V v) {
      F b = -dot(v - at, fw);
      return .97f - .62f * ss(-.1f, 1.2f, b) * run;
    };
    D.wind = wd;
    V src = at;
    D.src = [=](F r1, F r2, F r3) {
      return src - fw * (3.6f * r1 - .6f) + V((r2 - .5f) * .9f, .04f + .12f * r3 * r3, (r3 - .5f) * .9f);
    };
    dustP(E, P, sd, at, 2.45f * s, D, 1.25f * q, 260000);
  };
  static auto hoof = [](Eng &E, F t, V at, F ang, F spd, uint32_t sd, F amt, int n) {
    V fw(sinf(ang), 0, cosf(ang)), R(cosf(ang), 0, -sinf(ang));
    F X, Y, Z;
    if (!E.c.proj(at + V(0, .5f, 0), X, Y, Z) || X < -W * .6f || X > W * 1.6f) return;
    n /= (SC > 1 ? 2 : 1);
    F g = E.Hs(at.x, at.z, .7f);
    for (int i = 0; i < n; i++) {
      uint32_t h = hu(sd * 7919u + i * 131u);
      F r1 = h1(h), r2 = h1(h + 1), r3 = h1(h + 2), r4 = h1(h + 3);
      F life = .9f + .8f * r1;
      F u = fr(t / life + r2);
      F ag = u * life;
      V o = at - fw * (ag * spd * .82f - .3f + .8f * (r3 - .5f)) + R * ((r4 - .5f) * .35f * (1 + 1.5f * u));
      o.y = g + .04f + (1.5f * r3 * r3 * ag - 1.0f * ag * ag * r3) * .9f + .10f * r4;
      if (o.y < g) continue;
      o += drift(o * 1.3f, t + r1) * (.15f * u);
      bool w = r1 > .35f;
      F b = (1 - u) * (1 - u) * ss(0, .08f, u) * amt;
      E.mote(o, fw * (spd * .2f) + V(0, .5f * r3, 0), .0028f * (.5f + r2),
             w ? ember(.68f - .40f * u) * (.32f * b * (r4 > .96f ? 4.f : 1.f))
               : (E.lit(o, V(0, 1, 0), 1) * 1.6f + V(.03, .02, .02)) * b);
    }
  };
  // ---------------------------------------------------------------- S22 they run; the embers become reindeer
  static Walk A22, B22;
  A22.path = [](F s) { return V(.40f + .8f * sinf(s * .09f), 0, s); };
  B22.path = [](F s) { return V(-.40f + .8f * sinf(s * .09f), 0, s); };
  static vector<Dr> D22 = {{-2.5f, 0, 0.2f, 1.05f, 201}, {2.7f, 0, 2.0f, 1.08f, 202},
                           {-4.6f, 0, 3.7f, 1.0f, 203},  {4.9f, 0, 5.1f, 1.0f, 204},
                           {-1.6f, 0, 1.2f, 1.0f, 205},  {7.0f, 0, .6f, 1, 206},
                           {-7.2f, 0, 2.9f, 1, 207},     {1.9f, 0, 4.4f, 1, 208}};
  SH.push_back(
      {"22 run", BT(112), BT(120),
       [](Eng &E) {
         dune.ox = 300;
         dune.oz = 20;
         E.duneA = .8f;
         E.mtnA = 1.15f;
         for (auto *w : {&A22, &B22}) {
           w->tb = BT(112);
           w->per = 1.0811f / 3;
           w->L = 1.02f;
           w->duty = -.20f;
           w->lift = .22f;
           w->g = .07f;
           w->s0 = 2;
         }
         A22.prints(PR, -6, 25, 1.2f, .12f, 0);
         vector<Pr> q;
         B22.prints(q, -6, 25, 1.25f, .11f, 1);
         PR.insert(PR.end(), q.begin(), q.end());
         E.initP(V(0, 0, 13), 36);
       },
       [](Eng &E, F t, Cam &c) {
         F u = (t - BT(112)) / 8.65f;
         V b = (A22.at(t) + B22.at(t)) * .5f;
         F y = E.Hs(b.x, b.z - 2, 3);
         F an = mix(-.62f, .55f, ez(u));
         F R_ = mix(4.3f, 7.2f, ez(u));
         V e(b.x - sinf(an) * R_, 0, b.z - cosf(an) * R_);
         e.y = max(y + mix(1.0f, 2.1f, ez(u)), E.Hs(e.x, e.z) + .6f);
         c.look(e + shake(t * 1.7f, .035f), V(b.x, y + mix(1.10f, 1.35f, u), b.z + .8f), mix(42, 46, u));
       },
       [](Eng &E, F t) {
         F a = t - BT(112);
         F k = ss(0, 8, a);
         E.m = mix(NIGHT, EMBER, .60f + .40f * k);
         begin(E, t * 1.8f, .75f + .45f * env(t));
         auMix(E, .70f + .30f * k);
         PP p, q;
         A22.pose(E, t, p, .24f);
         B22.pose(E, t, q, .24f);
         V b = (p.root + q.root) * .5f;
         q.kind = 1;
         q.s = 1.05f;
         for (PP *z : {&p, &q}) {
           z->lean = .26f;
           z->wind = 1.0f;
           z->bob *= 2.0f;
           z->headP = -.14f;
           z->gust = .05f;
         }
         Hold(p, q);
         E.glow0(V(b.x, 0, b.z - 3), 34);
         E.gl1 = 1.7f;
         E.gl2 = 1.5f;
         drawPr(E, t, [&](const Pr &r, F ag) {
           F f = expf(-ag / 3.2f);
           return r.row ? V(.40f + .45f * f, .35f + .95f * f) : V(.32f + .35f * f, .18f + .6f * f);
         });
         F pr[8];
         V dp[8];
         for (int i = 0; i < 8; i++) {
           F st = 1.2f + i * .72f;
           pr[i] = cl((a - st) / 2.0f);
           dp[i] = V(b.x * .7f + D22[i].x, 0,
                     b.z + mix(-3.0f - .35f * i, 1.4f - .75f * i + (i % 3) * 1.1f, ss(st, st + 6.0f, a)));
           dp[i].y = E.Hs(dp[i].x, dp[i].z, .7f);
           if (pr[i] > 0) {
             E.gsp(E.gB, dp[i].x, dp[i].z, .55f, ember(.50f) * (.075f * pr[i]));
             E.gsp(E.gB, dp[i].x, dp[i].z, 1.4f, ember(.40f) * (.022f * pr[i]));
           }
         }
         E.L.push_back({q.root + V(0, 1.1f, 0), V(1, .38, .10) * .20f, .5f});
         E.drawSky();
         E.terrain();
         int o[8] = {0, 1, 2, 3, 4, 5, 6, 7};
         std::sort(o, o + 8, [&](int i, int j) { return dp[i].z > dp[j].z; });
         bool done = false;
         auto pair = [&] {
           Rig rq = person(q);
           Eng::Dust D;
           D.t = t;
           D.heat = .74f;
           D.bright = .12f;
           D.solid = .64f;
           V r0 = q.root;
           D.coh = [=](V v) { return .95f - .6f * ss(.08f, .5f, -(v.z - r0.z)); };
           D.wind = V(0, .25, -.9);
           dustP(E, rq.P, 81, q.root, 1.8f, D, 1.1f);
           trav(E, p, mix(rimN, rimE, .6f + .4f * k) * 1.1f, 2.2f, .48f);
           done = true;
         };
         for (int i : o) {
           if (!done && dp[i].z < b.z) pair();
           if (pr[i] > 0)
             deerDraw(E, t, dp[i], .02f * sinf(t + i), TAU * bp(t) * 2 + D22[i].ph, D22[i].s, D22[i].sd,
                      pr[i], V(0, .22, -1.0), 1, .58f, .135f, 1);
           if (pr[i] > .3f) hoof(E, t, dp[i], 0, 3.4f, D22[i].sd, .8f * pr[i], 420);
         }
         if (!done) pair();
         puff(E, t, 1.3f, V(0, 0, -1.0));
         risers(E, t, 60, 1.6f, .9f, .55f, V(0, 0, -.3),
                [&](const Pr &r) { return expf(-(t - r.tl) / 2.5f) * (r.row ? 1 : .5f); });
         E.snow(7000, E.c.p + V(0, .3f, 5), V(15, 7, 15), V(-.4, -.5, -1.2), 1.0f);
       }});
  // ---------------------------------------------------------------- S23 the herd, side on, widening
  static Walk A23, B23;
  A23.path = [](F s) { return V(s, 0, -.95f); };
  B23.path = [](F s) { return V(s, 0, -.25f); };
  static vector<Dr> D23 = {
      {-3.6f, .9f, .4f, 1.05f, 301}, {-1.5f, 3.2f, 2.0f, 1.0f, 302}, {4.0f, 1.5f, 3.3f, 1.08f, 303},
      {6.7f, 3.8f, 1.1f, 1, 304},    {-6.3f, 2.6f, 4.4f, 1, 305},    {2.4f, 5.2f, 5.2f, 1, 306},
      {-4.2f, 6.7f, .9f, 1, 307},    {5.4f, 7.7f, 2.7f, 1, 308},     {.2f, 9, 4, 1, 309},
      {-8.8f, 5.5f, 3.6f, 1, 310},   {9.4f, 6.5f, .2f, 1, 311},      {-1.8f, 13, 1.6f, 1, 312},
      {3.6f, 14, 3.9f, 1, 313},      {-7, 15, 5.6f, 1, 314},         {8, 16, 2.2f, 1, 315},
      {-11.5f, 8, 1.9f, 1, 316},     {12, 9.5f, 4.9f, 1, 317},       {-5.6f, -3.4f, 2.4f, 1.05f, 318},
      {7.4f, -3.0f, .7f, 1.04f, 319}};
  static auto drawHerd = [](Eng &E, F t, const vector<Dr> &ds, V b, F ang, F spd, function<void()> pair, F pz,
                            F br, F q) {
    V fw(sinf(ang), 0, cosf(ang)), R(cosf(ang), 0, -sinf(ang));
    struct It {
      V p;
      const Dr *d;
      F z;
    };
    vector<It> v;
    for (auto &d : ds) {
      V p = b + V(d.x, 0, d.z);
      p += fw * (.55f * sinf(t * .55f + d.ph * 3));
      p.y = E.H0(p.x, p.z);
      v.push_back({p, &d, dot(p - E.c.p, E.c.f)});
    }
    (void)R;
    std::sort(v.begin(), v.end(), [](const It &a, const It &b) { return a.z > b.z; });
    bool dn = !pair;
    for (auto &i : v) {
      if (!dn && i.z < pz) {
        pair();
        dn = true;
      }
      if (i.z < .8f) continue;
      F far_ = ss(9, 22, i.z);
      deerDraw(E, t, i.p, ang, TAU * bp(t) * 2 + i.d->ph, i.d->s, i.d->sd, 1, fw * -1.f + V(0, .22f, 0), 1,
               .57f, br * (1 - .25f * far_), q);
      hoof(E, t, i.p, ang, spd, i.d->sd, .75f, (int)mix(520, 160, far_));
    }
    if (!dn) pair();
  };
  SH.push_back({"23 herd", BT(120), BT(128),
                [](Eng &E) {
                  dune.ox = 233;
                  dune.oz = 171;
                  E.duneA = .55f;
                  E.mtnA = 1.1f;
                  for (auto *w : {&A23, &B23}) {
                    w->tb = BT(120);
                    w->per = 1.0811f / 3;
                    w->L = 1.05f;
                    w->duty = -.20f;
                    w->lift = .22f;
                    w->g = .07f;
                    w->s0 = -12;
                  }
                  A23.prints(PR, -8, 25, 1.2f, .12f, 0);
                  vector<Pr> q;
                  B23.s0 = -12.62f;
                  B23.prints(q, -8, 25, 1.25f, .11f, 1);
                  PR.insert(PR.end(), q.begin(), q.end());
                  E.initP(V(0, 0, -.5f), 36);
                },
                [](Eng &E, F t, Cam &c) {
                  F u = (t - BT(120)) / 8.65f;
                  V b = A23.at(t);
                  F y = E.Hs(b.x, 0, 4);
                  V e(b.x + mix(1.2f, -.4f, ez(u)), 0, mix(-6.2f, -12.2f, ez(u)));
                  e.y = max(y + mix(.85f, 1.15f, u), E.Hs(e.x, e.z) + .5f);
                  c.look(e + shake(t * 1.5f, .03f),
                         V(b.x + mix(-.3f, .2f, u), y + mix(1.15f, 2.15f, ez(u)), 0), 37);
                },
                [](Eng &E, F t) {
                  E.m = EMBER;
                  begin(E, t * 2.0f, .70f + .5f * env(t));
                  auMix(E, 1);
                  PP p, q;
                  A23.pose(E, t, p, .24f);
                  B23.pose(E, t, q, .24f);
                  q.kind = 1;
                  q.s = 1.05f;
                  for (PP *z : {&p, &q}) {
                    z->lean = .26f;
                    z->wind = 1.0f;
                    z->bob *= 2.0f;
                    z->headP = -.14f;
                    z->gust = .05f;
                  }
                  Hold(p, q);
                  V b(p.root.x - .4f, 0, 0);
                  E.glow0(V(b.x, 0, 3), 44);
                  E.gl1 = 1.6f;
                  E.gl2 = 1.4f;
                  drawPr(E, t, [&](const Pr &r, F ag) {
                    F f = expf(-ag / 3.0f);
                    return r.row ? V(.40f + .45f * f, .30f + .9f * f) : V(.32f + .35f * f, .15f + .5f * f);
                  });
                  for (auto &d : D23) {
                    F x = b.x + d.x + .55f * sinf(t * .55f + d.ph * 3);
                    for (int j = 0; j < 4; j++) {
                      E.gsp(E.gB, x - j * .8f, d.z, .60f, ember(.50f - .08f * j) * (.060f * expf(-j * .8f)));
                    }
                    E.gsp(E.gB, x, d.z, 1.5f, ember(.40f) * .020f);
                  }
                  E.L.push_back({q.root + V(0, 1.1f, 0), V(1, .38, .10) * .16f, .5f});
                  E.drawSky();
                  E.terrain();
                  F ez_ = dot(p.root - E.c.p, E.c.f);
                  drawHerd(
                      E, t, D23, b, PI / 2, 3.3f,
                      [&] {
                        Rig rq = person(q);
                        Eng::Dust D;
                        D.t = t;
                        D.heat = .80f;
                        D.bright = .135f;
                        D.solid = .70f;
                        V r0 = q.root;
                        D.coh = [=](V v) { return .96f - .6f * ss(.08f, .5f, -(v.x - r0.x)); };
                        D.wind = V(-.9, .25, 0);
                        dustP(E, rq.P, 82, q.root, 1.8f, D, 1.2f);
                        trav(E, p, rimE * 1.15f, 2.2f, .48f);
                      },
                      ez_, .140f, 1);
                  puff(E, t, 1.2f, V(-1, 0, 0));
                  E.snow(7000, V(E.c.p.x, E.c.p.y, -1.f), V(18, 8, 18), V(-1.4, -.5, 0), 1.0f);
                }});
  // ---------------------------------------------------------------- S24 from the air: a river of light
  static vector<Dr> D24;
  for (int i = 0, k = 0; i < 42 && k < 4000; k++) {
    F x = (h2(k, 1, 5) - .5f) * 17, z = (h2(k, 2, 5) - .5f) * 36 - 4;
    F e = x * x / 72 + (z + 4) * (z + 4) / 320;
    if (e > 1 || (fabsf(x) < 1.5f && fabsf(z) < 2.2f)) continue;
    bool ok = true;
    for (auto &d : D24)
      if (hypotf(d.x - x, (d.z - z) * .75f) < 1.55f) ok = false;
    if (!ok) continue;
    D24.push_back({x, z, h2(k, 3, 5) * TAU, 1, (uint32_t)400 + i});
    i++;
  }
  static Walk A24, B24;
  A24.path = [](F s) { return V(.4f + 9 * sinf(s * .035f), 0, s); };
  B24.path = [](F s) { return V(-.4f + 9 * sinf(s * .035f), 0, s); };
  SH.push_back({"24 river", BT(128), BT(135),
                [](Eng &E) {
                  dune.ox = 430;
                  dune.oz = 250;
                  E.duneA = 1.6f;
                  E.mtnA = 1.4f;
                  E.mtn0 = 160;
                  E.mtn1 = 1100;
                  for (auto *w : {&A24, &B24}) {
                    w->tb = BT(128);
                    w->per = 1.0811f / 3;
                    w->L = 1.55f;
                    w->duty = -.20f;
                    w->s0 = 0;
                  }
                },
                [](Eng &E, F t, Cam &c) {
                  F u = (t - BT(128)) / 7.57f;
                  V b = (A24.at(t) + B24.at(t)) * .5f;
                  F y = E.Hs(b.x, b.z, 8);
                  F an = mix(-.55f, .42f, ez(u));
                  F R_ = mix(26, 15.5f, ez(u));
                  V e(b.x - sinf(an) * R_, y + mix(20, 5.2f, ez(u)), b.z - cosf(an) * R_);
                  c.look(e + shake(t, .05f),
                         V(b.x + sinf(an) * mix(5, 20, ez(u)), y + mix(-.5f, 4.6f, ez(u)),
                           b.z + cosf(an) * mix(6, 24, ez(u))),
                         50, mix(.05f, -.05f, u));
                },
                [](Eng &E, F t) {
                  E.m = EMBER;
                  begin(E, t * 2.0f, .75f + .5f * env(t));
                  auMix(E, 1);
                  PP p, q;
                  A24.pose(E, t, p);
                  B24.pose(E, t, q);
                  q.kind = 1;
                  for (PP *z : {&p, &q}) {
                    z->lean = .26f;
                    z->wind = 1;
                  }
                  V b = (p.root + q.root) * .5f;
                  F F_ = A24.L / A24.per;
                  auto dps = [&](const Dr &d, F t2) {
                    F s = A24.bodyS(A24.phi(t2)) + d.z + 1.0f * sinf(t2 * .6f + d.ph * 3);
                    V o = A24.path(s);
                    o.x += d.x;
                    return o;
                  };
                  E.glow0(V(b.x, 0, b.z - 10), 90);
                  E.gl2 = 1.5f;
                  for (auto &d : D24)
                    for (int j = 0; j < 18; j++) {
                      V o = dps(d, t - j * .21f);
                      E.gsp(E.gB, o.x, o.z, .42f + .05f * j,
                            ember(.58f - .022f * j) * (.050f * expf(-j * .15f)));
                    }
                  {
                    V o = q.root;
                    for (int j = 0; j < 18; j++) {
                      V z = B24.path(B24.bodyS(B24.phi(t - j * .21f)));
                      E.gsp(E.gB, z.x, z.z, .5f, ember(.80f - .02f * j) * (.16f * expf(-j * .13f)));
                    }
                    (void)o;
                  }
                  E.drawSky();
                  E.terrain();
                  for (auto &d : D24) {
                    V o = dps(d, t), o2 = dps(d, t + .05f);
                    F an = atan2f(o2.x - o.x, o2.z - o.z);
                    deerDraw(E, t, o, an, TAU * bp(t) * 2 + d.ph, 1, d.sd, 1, V(-sinf(an), .2f, -cosf(an)), 1,
                             .60f, .16f, 1.6f);
                    hoof(E, t, o, an, F_, d.sd, 1.1f, 150);
                  }
                  Rig rq = person(q);
                  Eng::Dust D;
                  D.t = t;
                  D.heat = .92f;
                  D.bright = .22f;
                  D.solid = .7f;
                  dustP(E, rq.P, 83, q.root, 1.8f, D, 2.0f);
                  trav(E, p, rimE * 2.2f, 1.6f, .7f);
                  E.snow(4500, E.c.p + E.c.f * 14.f, V(34, 18, 34), V(-.6, -.7, -1), 1.0f, .0030f);
                }});
  // ---------------------------------------------------------------- S25 the herd runs through us
  static vector<Dr> D25 = {
      {-1.7f, 2.2f, .4f, 1.05f, 501}, {1.9f, 1.2f, 2.6f, 1.08f, 502}, {-3.4f, .2f, 4.1f, 1.0f, 503},
      {3.7f, 3.0f, 1.3f, 1.0f, 504},  {-5.4f, 3.6f, 5.2f, 1, 505},    {5.6f, .6f, 3.0f, 1, 506},
      {0.9f, 5.6f, .9f, 1, 507},      {-2.4f, 7.0f, 2.2f, 1, 508},    {3.1f, 8.2f, 3.8f, 1, 509},
      {-7.4f, 7.5f, 5.9f, 1, 510},    {7.6f, 6.4f, .2f, 1, 511},      {-.8f, 10.5f, 1.8f, 1, 512},
      {-4.8f, 11.5f, 3.3f, 1, 513},   {5.0f, 12.2f, 4.7f, 1, 514},    {1.6f, 14.5f, .6f, 1, 515},
      {-9.6f, 13, 2.7f, 1, 516},      {9.8f, 14, 4.2f, 1, 517}};
  static Walk A25, B25;
  A25.path = [](F s) { return V(.40f, 0, -s); };
  B25.path = [](F s) { return V(-.40f, 0, -s); };
  SH.push_back({"25 through us", BT(135), BT(142),
                [](Eng &E) {
                  dune.ox = 60;
                  dune.oz = 420;
                  E.duneA = .55f;
                  E.mtnA = 1.2f;
                  for (auto *w : {&A25, &B25}) {
                    w->tb = BT(135);
                    w->per = 1.0811f / 3;
                    w->L = 1.10f;
                    w->duty = -.20f;
                    w->lift = .22f;
                    w->g = .07f;
                    w->s0 = 0;
                  }
                  A25.prints(PR, -8, 24, 1.2f, .12f, 0);
                  vector<Pr> q;
                  B25.prints(q, -8, 24, 1.25f, .11f, 1);
                  PR.insert(PR.end(), q.begin(), q.end());
                  E.initP(V(0, 0, -9), 36);
                },
                [](Eng &E, F t, Cam &c) {
                  F u = (t - BT(135)) / 7.57f;
                  V b = A25.at(t);
                  F gap = mix(17.5f, 1.5f, powf(u, 1.25f));
                  V e(mix(.9f, -.05f, ez(u)), 0, b.z - gap);
                  e.y = E.Hs(0, e.z, 2) + mix(.55f, .95f, ez(u));
                  c.look(e + shake(t * 2.f, .02f + .05f * u),
                         V(mix(.2f, 0, u), E.Hs(0, b.z, 3) + mix(1.35f, 1.18f, u), b.z), mix(30, 46, ez(u)));
                },
                [](Eng &E, F t) {
                  F a = t - BT(135);
                  E.m = EMBER;
                  begin(E, t * 2.0f, .75f + .5f * env(t));
                  auMix(E, 1);
                  for (auto &k : E.cur) k.base -= 80;
                  PP p, q;
                  A25.pose(E, t, p, .24f);
                  B25.pose(E, t, q, .24f);
                  q.kind = 1;
                  q.s = 1.05f;
                  for (PP *z : {&p, &q}) {
                    z->lean = .24f;
                    z->wind = 1.0f;
                    z->bob *= 2.0f;
                    z->headP = -.12f;
                    z->gust = .05f;
                  }
                  {
                    V m_ = (p.root + q.root) * .5f + V(0, .98f, -.05f);
                    p.handW[0] = true;
                    p.hand[0] = m_ + V(-.0f + .055f, .05f, 0);
                    q.handW[1] = true;
                    q.hand[1] = m_ + V(-.06f, .05f, 0); /* facing -z: right is -x */
                    p.handW[1] = q.handW[0] = false;
                  }
                  V b(0, 0, p.root.z);
                  F ex = ss(BT(140.2f), BT(142), t);
                  vector<Dr> ds = D25;
                  for (auto &d : ds) d.z -= 9.0f * ex * ss(0, 1, 1);
                  E.glow0(V(0, 0, b.z + 4), 44);
                  E.gl1 = 1.6f;
                  E.gl2 = 1.4f;
                  drawPr(E, t, [&](const Pr &r, F ag) {
                    F f = expf(-ag / 3.0f);
                    return V(.40f + .45f * f, .30f + .7f * f);
                  });
                  for (auto &d : ds) {
                    for (int j = 0; j < 4; j++)
                      E.gsp(E.gB, d.x, b.z + d.z + j * .8f, .60f,
                            ember(.50f - .08f * j) * (.060f * expf(-j * .8f)));
                    E.gsp(E.gB, d.x, b.z + d.z, 1.5f, ember(.40f) * .020f);
                  }
                  E.L.push_back({q.root + V(0, 1.1f, -.2f), V(1, .38, .10) * .16f, .5f});
                  E.drawSky();
                  E.terrain();
                  F pz = dot(p.root - E.c.p, E.c.f);
                  drawHerd(
                      E, t, ds, b, PI, 3.3f,
                      [&] {
                        Rig rq = person(q);
                        Eng::Dust D;
                        D.t = t;
                        D.heat = .80f;
                        D.bright = .13f;
                        D.solid = .70f;
                        V r0 = q.root;
                        D.coh = [=](V v) { return .96f - .6f * ss(.08f, .5f, (v.z - r0.z)); };
                        D.wind = V(0, .25, .9);
                        dustP(E, rq.P, 84, q.root, 1.8f, D, 1.1f);
                        trav(E, p, rimE * 1.15f, 2.2f, .48f);
                      },
                      pz, .135f, .9f);
                  puff(E, t, 1.2f, V(0, 0, 1));
                  F fl = ss(BT(140.4f), BT(141.9f), t);
                  Rng z(3);
                  int n = (int)(9000 * fl) / (SC > 1 ? 3 : 1);
                  for (int i = 0; i < n; i++) {
                    F r1 = z.u(), r2 = z.u(), r3 = z.u(), r4 = z.u();
                    V o = E.c.p + E.c.f * (.5f + 2.6f * fr(r3 - t * 1.6f)) + E.c.r * ((r1 - .5f) * 3.4f) +
                          E.c.u * ((r2 - .5f) * 2.f);
                    E.mote(o, V(0, 0, -3.5), .0042f * (.4f + r4), ember(.6f + .35f * r4) * .9f, .8f);
                  }
                  E.fade = 1 + 5.5f * powf(ss(BT(141.0f), BT(142), t), 2.2f);
                  E.snow(6500, E.c.p + V(0, .3f, 4), V(12, 6, 12), V(-.4, -.5, 1.0), 1.0f);
                  (void)a;
                }});
  // ---------------------------------------------------------------- S26 held
  static auto embrace = [](Eng &E, F t, V g, PP &p, PP &q, F tight, F rot = 0.f) {
    p = PP();
    q = PP();
    p.root = g + V(0, -.02f, -.165f);
    p.ang = 0;
    p.foot[0] = g + V(.09f, 0, -.17f);
    p.foot[1] = g + V(-.09f, 0, -.17f);
    p.t = t;
    p.wind = .45f;
    q.kind = 1;
    q.s = 1.05f;
    q.root = g + V(0, -.02f, .185f);
    q.ang = PI;
    q.foot[0] = g + V(-.10f, 0, .19f);
    q.foot[1] = g + V(.10f, 0, .19f);
    q.t = t;
    q.wind = .4f;
    F sw = .012f * fsin(t * .9f);
    p.lean = .07f;
    q.lean = .08f;
    p.roll = sw;
    q.roll = -sw;
    p.handW[0] = p.handW[1] = q.handW[0] = q.handW[1] = true;
    p.hand[0] = g + mix(V(.20f, 1.10f, .16f), V(.13f, 1.20f, .36f), tight);
    p.hand[1] = g + mix(V(-.20f, 1.10f, .16f), V(-.12f, 1.10f, .37f), tight);
    p.palm[0] = V(-.3, 0, -1);
    p.palm[1] = V(.3, 0, -1);
    q.hand[0] = g + mix(V(-.24f, 1.2f, -.12f), V(-.10f, 1.20f, -.36f), tight);
    q.hand[1] = g + mix(V(.24f, 1.3f, -.12f), V(.12f, 1.33f, -.35f), tight);
    q.palm[0] = V(-.3, 0, -1);
    q.palm[1] = V(.3, 0, -1);
    q.grip = .35f;
    p.headY = .62f;
    p.headP = .10f;
    q.headP = .24f;
    q.headY = .30f;
    if (rot != 0) {
      F c = cosf(rot), s = sinf(rot);
      auto ro = [&](V v) {
        V d = v - g;
        return g + V(d.x * c + d.z * s, d.y, -d.x * s + d.z * c);
      };
      for (PP *z : {&p, &q}) {
        z->root = ro(z->root);
        z->ang += rot;
        for (int k = 0; k < 2; k++) {
          z->foot[k] = ro(z->foot[k]);
          z->hand[k] = ro(z->hand[k]);
        }
      }
    }
  };
  static auto compDust = [](Eng &E, F t, const PP &q, F heat, F br, F sp, uint32_t sd, F qn, F gone = 0,
                            V aw = V(0, 1.6, 0)) {
    Rig rq = person(q);
    Eng::Dust D;
    D.t = t;
    D.heat = heat;
    D.bright = br;
    D.solid = .74f;
    F y0 = q.root.y;
    D.coh = [=](V v) { return .60f + .36f * ss(0, .8f, v.y - y0); };
    D.wind = V(.3, .8, .2);
    D.spread = sp;
    D.gone = gone;
    D.away = [=](F a, F b) { return aw * (.4f + 1.0f * a) + V((b - .5f) * .9f, 0, (a - .5f) * .9f); };
    dustP(E, rq.P, sd, q.root, 1.8f, D, qn, 620000);
    return rq;
  };
  SH.push_back({"26 held", BT(142), BT(150),
                [](Eng &E) {
                  dune.ox = 300;
                  dune.oz = 20;
                  E.duneA = .5f;
                  E.mtnA = 1.2f;
                  Rng r(17);
                  for (int i = 0; i < 34; i++) {
                    Pr p;
                    F a = r.u() * TAU, d = .35f + 1.9f * sqrtf(r.u());
                    p.x = cosf(a) * d;
                    p.z = sinf(a) * d;
                    p.ang = r.u() * TAU;
                    p.sc = 1.15f;
                    p.dep = .10f;
                    p.tl = 0;
                    p.row = i & 1;
                    p.idx = i;
                    PR.push_back(p);
                  }
                  E.initP(V(), 12);
                },
                [](Eng &E, F t, Cam &c) {
                  F u = (t - BT(142)) / 8.65f;
                  V g = gy(E, V());
                  F an = mix(.45f, 2.30f, u + .05f * sinf(u * PI));
                  F R_ = mix(4.6f, 3.1f, ez(u));
                  V e = g + V(sinf(an) * R_, mix(1.05f, 1.45f, u), -cosf(an) * R_);
                  c.look(e + shake(t, .012f), g + V(0, mix(1.10f, 1.18f, u), 0), mix(36, 33, u));
                },
                [](Eng &E, F t) {
                  F a = t - BT(142);
                  E.m = EMBER;
                  begin(E, t * 1.6f, .75f + .5f * env(t));
                  auMix(E, 1);
                  E.fade = 1 + 4.5f * powf(1 - ss(0, .9f, a), 2.f);
                  V g = gy(E, V());
                  PP p, q;
                  embrace(E, t, g, p, q, ez((a + .3f) / 1.5f));
                  F pl = pulse(t, 2.6f);
                  E.glow0(V(), 30);
                  E.gl1 = 1.6f;
                  E.gl2 = 1.5f;
                  drawPr(E, 1e3f, [&](const Pr &r, F) { return V(.48f + .28f * pl, .38f + .45f * pl); });
                  for (int i = 0; i < 6; i++)
                    E.gsp(E.gB, 0, 0, .7f + .5f * i,
                          ember(.55f - .05f * i) * (.045f * expf(-i * .45f) * (1 + .9f * pl)));
                  vector<Dr> ring;
                  for (int i = 0; i < 9; i++) {
                    F an = i / 9.f * TAU + .42f * a;
                    F R_ = 7.4f + .7f * sinf(i * 2.1f);
                    V o(cosf(an) * R_, 0, sinf(an) * R_);
                    E.gsp(E.gB, o.x, o.z, .65f, ember(.48f) * .065f);
                    E.gsp(E.gB, o.x + sinf(an) * .9f, o.z - cosf(an) * .9f, .6f, ember(.42f) * .035f);
                    ring.push_back({o.x, o.z, an, 1, (uint32_t)600 + i});
                  }
                  E.L.push_back({g + V(0, 1.2f, .35f), V(1, .40, .11) * (.15f + .07f * pl), .4f});
                  E.drawSky();
                  E.terrain();
                  vector<std::pair<F, int>> od;
                  for (int i = 0; i < 9; i++)
                    od.push_back({-dot(V(ring[i].x, 0, ring[i].z) - E.c.p, E.c.f), i});
                  std::sort(od.begin(), od.end());
                  for (auto &o : od) {
                    if (-o.first < 1.2f) continue;
                    auto &d = ring[o.second];
                    F an = d.ph;
                    F hd = atan2f(-sinf(an), cosf(an));
                    deerDraw(E, t, V(d.x, 0, d.z), hd, TAU * bp(t) * 2 + o.second * 1.7f, 1, d.sd, 1,
                             V(sinf(an), .25f, -cosf(an)), .9f, .52f, .10f, .8f);
                    hoof(E, t, V(d.x, 0, d.z), hd, 3.1f, d.sd, .6f, 260);
                  }
                  E.focus = dot(g + V(0, 1.2f, 0) - E.c.p, E.c.f);
                  E.aper = .012f;
                  E.dof();
                  compDust(E, t, q, .80f, .115f, .55f, 85, 1.1f);
                  trav(E, p, rimG * .75f, 2.2f, .55f);
                  Rng z(44);
                  for (int i = 0; i < 5200 / (SC > 1 ? 2 : 1); i++) {
                    F r1 = z.u(), r2 = z.u(), r3 = z.u(), r4 = z.u();
                    F life = 4 + 3 * r1;
                    F u = fr(t / life + r2);
                    F R_ = (.45f + 2.6f * r3 * r3) * (1 - .25f * u);
                    F an = r4 * TAU + t * (1.1f / (.6f + R_)) + u * 2.f;
                    V o = g + V(cosf(an) * R_, .05f + 4.2f * u * (.4f + r1), sinf(an) * R_);
                    o += drift(o * 1.1f, t * .7f) * .10f;
                    F b = ss(0, .08f, u) * (1 - ss(.6f, 1, u));
                    E.mote(o, V(-sinf(an), .7f, cosf(an)) * .9f, .0025f * (.4f + r1),
                           ember(.80f - .35f * u) * (.55f * b * (.7f + .6f * pl) * (r2 > .95f ? 3.5f : 1.f)),
                           .6f);
                  }
                  E.snow(4500, g + V(0, 1.5f, 0), V(12, 6, 12), V(-.2, -.35, 0), .9f);
                }});
  // ---------------------------------------------------------------- S27 every step she ever took
  static vector<function<V(F)>> T27;
  T27.push_back([](F s) { return V(20 * sinf(s * .021f) + 8 * sinf(s * .05f + .4f), 0, .6f + s * .93f); });
  T27.push_back(
      [](F s) { return V(-s * .55f - 12 * sinf(s * .03f), 0, -.3f + s * .72f + 7 * sinf(s * .047f)); });
  T27.push_back([](F s) { return V(s * .62f + 10 * sinf(s * .033f), 0, s * .70f - 8 * sinf(s * .04f)); });
  T27.push_back([](F s) { return V(-s * .90f + 4 * sinf(s * .06f), 0, s * .30f + 9 * sinf(s * .028f)); });
  T27.push_back([](F s) { return V(s * .92f, 0, s * .26f + 8 * sinf(s * .035f)); });
  SH.push_back({"27 every step", BT(150), BT(158),
                [](Eng &E) {
                  dune.ox = 300;
                  dune.oz = 20;
                  E.duneA = 1.3f;
                  E.mtnA = 1.7f;
                  E.mtn0 = 330;
                  E.mtn1 = 1500;
                },
                [](Eng &E, F t, Cam &c) {
                  F u = (t - BT(150)) / 8.65f;
                  F k = ez(u);
                  V g = gy(E, V());
                  V e = g + V(mix(-1.5f, -7, k), mix(2.2f, 46, powf(k, 1.35f)), mix(-6.5f, -52, k));
                  V at = g + V(0, 1.3f, 1);
                  V far_ = e + V(4, -24, 100);
                  c.look(e + shake(t, .02f), mix(at, far_, ez((u - .15f) / .75f)), mix(38, 60, k));
                },
                [](Eng &E, F t) {
                  F a = t - BT(150);
                  E.m = EMBER;
                  begin(E, t * 1.6f, .75f + .5f * env(t));
                  auMix(E, 1);
                  V g = gy(E, V());
                  PP p, q;
                  embrace(E, t, g, p, q, 1, 1.25f);
                  F pl = pulse(t, 2.4f);
                  F wv = 560 * powf(cl((a - .6f) / 6.6f), 1.7f) + 3;
                  E.glow0(V(0, 0, 110), 300);
                  E.gl2 = 1.8f;
                  for (auto &T : T27)
                    for (F s = 1.2f; s < wv && s < 560; s += 1.3f) {
                      V o = T(s);
                      F I = (.16f + .5f * expf(-(wv - s) / 22)) * (.85f + .3f * pl);
                      E.gsp(E.gB, o.x, o.z, .8f, ember(.50f) * (I * .22f));
                      E.gsp(E.gB, o.x, o.z, 3.4f, ember(.40f) * (I * .012f));
                    }
                  for (int i = 0; i < 4; i++)
                    E.gsp(E.gB, 0, 0, 1 + 1.6f * i, ember(.52f) * (.075f * expf(-i * .7f) * (1 + .8f * pl)));
                  E.L.push_back({g + V(0, 1.2f, .3f), V(1, .40, .11) * .3f, .5f});
                  E.drawSky();
                  E.terrain();
                  for (size_t n = 0; n < T27.size(); n++) {
                    auto &T = T27[n];
                    int i = 0;
                    for (F s = 1.0f; s < wv && s < 560; s += .64f, i++) {
                      V o = T(s), o2 = T(s + .05f);
                      V d = nrm(o2 - o);
                      F sd = (i & 1) ? .16f : -.16f;
                      o += V(d.z, 0, -d.x) * sd;
                      o.y = E.Hh(o.x, o.z) + .06f;
                      F I = (.75f + 2.2f * expf(-(wv - s) / 16)) * (.85f + .35f * pl);
                      F ds_ = dot(o - E.c.p, E.c.f);
                      E.mote(o, V(), mix(.030f, .075f, ss(7, 45, ds_)),
                             ember(.50f + .40f * expf(-(wv - s) / 25)) * (I * .8f), .6f);
                    }
                  }
                  compDust(E, t, q, .85f, .16f, .6f, 85, 1.4f);
                  trav(E, p, rimG, 2.0f, .6f);
                  Rng z(45);
                  for (int i = 0; i < 2600 / (SC > 1 ? 2 : 1); i++) {
                    F r1 = z.u(), r2 = z.u(), r3 = z.u(), r4 = z.u();
                    F u = fr(t / (3 + 3 * r1) + r2);
                    F R_ = .4f + 2.6f * r3;
                    F an = r4 * TAU + t * .8f + u * 2;
                    V o = g + V(cosf(an) * R_, 6.0f * u * (.4f + r1), sinf(an) * R_);
                    E.mote(o, V(0, 1, 0), .0055f * (.5f + r1),
                           ember(.8f - .35f * u) * (.8f * ss(0, .08f, u) * (1 - u)), .6f);
                  }
                  E.snow(4500, E.c.p + E.c.f * 12.f, V(30, 18, 30), V(-.4, -.6, 0), .9f, .0030f);
                }});
  // ---------------------------------------------------------------- S28 heat travels outwards on every beat
  static vector<V> ST = {{-9, 0, 9},     {-13, 0, 4}, {10.5f, 0, 8}, {14, 0, 13},
                         {-5.5f, 0, 17}, {6, 0, 19},  {17, 0, 3},    {-18, 0, 14}};
  SH.push_back(
      {"28 heat rings", BT(158), BT(166),
       [](Eng &E) {
         dune.ox = 430;
         dune.oz = 250;
         E.duneA = .9f;
         E.mtnA = 1.5f;
         E.mtn0 = 170;
         E.mtn1 = 1300;
       },
       [](Eng &E, F t, Cam &c) {
         F u = (t - BT(158)) / 8.65f;
         V g = gy(E, V());
         V e = g + V(mix(-1.2f, 1.0f, u), 0, mix(-9.5f, -15.5f, ez(u)));
         e.y = max(E.Hs(e.x, e.z) + .9f, g.y + mix(1.0f, 2.6f, ez(u)));
         c.look(e + shake(t, .015f), g + V(0, mix(2.6f, 5.6f, ez(u)), 0), mix(44, 56, u));
       },
       [](Eng &E, F t) {
         F a = t - BT(158);
         E.m = EMBER;
         begin(E, t * 2.0f, .95f + .55f * env(t));
         auMix(E, 1);
         E.cur[2].I *= 2.4f;
         V g = gy(E, V());
         PP p, q;
         embrace(E, t, g, p, q, 1, 1.25f);
         F pl = pulse(t, 2.4f);
         E.glow0(V(), 60);
         E.gl2 = 1.5f;
         for (int i = 0; i < 6; i++)
           E.gsp(E.gB, 0, 0, .8f + .9f * i,
                 ember(.56f - .05f * i) * (.055f * expf(-i * .55f) * (1 + 1.2f * pl)));
         for (auto &s : ST) {
           E.gsp(E.gB, s.x, s.z, .7f, ember(.45f) * .05f);
         }
         F n0 = floorf(bp(t));
         E.field = [=](F x, F z) {
           F d = sqrtf(x * x + z * z);
           F s = 0;
           for (int m = 0; m < 7; m++) {
             F n = n0 - m;
             if (n < 157) break;
             F r = (t - BT(n)) * 8.5f;
             F w = .55f + .10f * r;
             F q_ = (d - r) / w;
             if (q_ > 3 || q_ < -9) continue;
             s += (q_ > 0 ? expf(-q_ * q_) : expf(q_ * .55f)) * expf(-r / 26) * (m == 0 ? 1 : 1);
           }
           return V(1.0, .25, .05) * (s * .13f) + V(1, .55, .2) * (s * s * .05f);
         };
         E.L.push_back({g + V(0, 1.2f, -.1f), V(1, .40, .11) * (.25f + .2f * pl), .5f});
         E.drawSky();
         E.terrain();
         for (size_t i = 0; i < ST.size(); i++) {
           V s = ST[i];
           F an = atan2f(-s.x, -s.z) + .3f * sinf(i * 2.f);
           deerDraw(E, t, s, an, 1.2f + i, 1, 700 + i, 1, V(0, .5, .1), .10f, .55f, .13f, 1.2f);
         }
         compDust(E, t, q, .88f, .15f, .6f, 85, 1.3f);
         trav(E, p, rimG, 2.0f, .6f);
         Rng z(46);
         for (int i = 0; i < 9000 / (SC > 1 ? 2 : 1); i++) {
           F r1 = z.u(), r2 = z.u(), r3 = z.u(), r4 = z.u();
           F u = fr(t / (5 + 4 * r1) + r2);
           F R_ = 1 + 26 * sqrtf(r3);
           F an = r4 * TAU + t * .12f;
           V o(cosf(an) * R_, 0, sinf(an) * R_);
           o.y = E.H0(o.x, o.z) + 7.5f * u * (.35f + r1);
           o += drift(o * .6f, t * .6f) * .25f;
           E.mote(o, V(0, .9f, 0), .0085f * (.4f + r1),
                  ember(.70f - .35f * u) * (.55f * ss(0, .06f, u) * (1 - u) * (r2 > .95f ? 3.f : 1.f)), .6f);
         }
         E.snow(3500, E.c.p + E.c.f * 7.f, V(18, 9, 18), V(-.2, -.4, 0), .8f);
         (void)a;
       }});
  // ---------------------------------------------------------------- S29 he goes with the last note
  SH.push_back(
      {"29 letting go", BT(166), 188.0f,
       [](Eng &E) {
         dune.ox = 233;
         dune.oz = 171;
         E.duneA = .5f;
         E.mtnA = 1.0f;
       },
       [](Eng &E, F t, Cam &c) {
         F u = (t - BT(166)) / 7.57f;
         V g = gy(E, V());
         c.look(g + V(mix(.02f, .16f, u), 1.52f, mix(-2.05f, -1.75f, ez(u))) + shake(t, .006f),
                g + V(mix(.20f, .17f, u), 1.44f, 0), 29);
       },
       [](Eng &E, F t) {
         F a = t - BT(166);
         F gn = cl((t - 183.0f) / 4.7f);
         F dw = ss(2.0f, 7.4f, a);
         Mood PD{V(.016, .026, .070),
                 V(.012, .014, .034),
                 V(.050, .026, .030),
                 V(.16, .075, .085),
                 V(.20, .095, .10),
                 V(.008, .018, .062),
                 .5f,
                 1.35f,
                 2400};
         E.m = mix(EMBER, PD, dw);
         begin(E, t * 1.5f, (1 - .92f * dw) * (.8f + .4f * env(t)));
         auMix(E, 1);
         for (auto &k : E.cur) k.base -= 300;
         E.sunD = nrm(V(.55, .01, 1));
         E.sunGlow = V(1, .42, .13) * (.55f * dw);
         E.sunDisc = 0;
         E.focus = 1.85f;
         E.aper = .018f;
         V g = gy(E, V());
         PP p;
         p.root = g;
         p.ang = PI / 2;
         p.foot[0] = g + V(0, 0, -.09f);
         p.foot[1] = g + V(0, 0, .09f);
         p.t = t;
         p.wind = .25f;
         p.lean = .06f;
         p.headP = .16f - .10f * ss(5.2f, 7.4f, a);
         p.handW[0] = true;
         p.hand[0] = g + V(.265f, 1.235f, -.12f);
         p.palm[0] = V(-.8, .1, .4);
         p.grip = .15f;
         PP q;
         q.kind = 1;
         q.s = 1.05f;
         q.ang = -PI / 2;
         q.root = g + V(.425f, -.09f, .0f);
         q.foot[0] = q.root + V(0, .0f, .09f);
         q.foot[1] = q.root + V(0, .0f, -.09f);
         q.t = t;
         q.wind = .2f;
         q.lean = .08f;
         q.headP = .26f;
         q.handW[1] = true;
         q.hand[1] = g + V(.215f, 1.36f, -.13f);
         q.palm[1] = V(1, .1, .35);
         q.grip = .25f;
         F vis = 1 - ss(.15f, .95f, gn);
         Rig rq = person(q);
         E.L.push_back({rq.headC + V(-.03f, -.05f, -.16f), V(1, .42, .13) * (.10f * vis + .006f), .16f});
         E.L.push_back({rq.handP[1] + V(.02f, 0, -.06f), V(1, .44, .14) * (.018f * vis), .07f});
         E.drawSky();
         E.terrain();
         E.dof();
         trav(E, p, mix(mix(V(.40, .20, .09), V(.16, .12, .14), dw), V(.26, .16, .15), gn), 2.3f, .6f, 1.05f);
         if (gn < 1) compDust(E, t, q, .76f, .115f, .45f, 86, .60f, gn, V(1.5, 1.35, .35));
         E.snow(3000, g + V(.2f, 1.5f, .2f), V(4, 2.4, 4), V(-.08, -.26, .05), 1.1f);
       }});
  // ---------------------------------------------------------------- S30 first sun: one shadow, two rows
  static Walk A30, B30;
  A30.path = [](F s) { return V(.55f - 1.25f * sinf(s * .20f + .2f), 0, s); };
  B30.path = [](F s) { return V(.55f - 1.25f * sinf(s * .20f + .2f) - .72f, 0, s); };
  static vector<Prim> SP;
  static V SM;
  SH.push_back({"30 two rows", 188.0f, 197.6f,
                [](Eng &E) {
                  dune.ox = 233;
                  dune.oz = 171;
                  E.duneA = .45f;
                  E.detA = .55f;
                  E.mtnA = .70f;
                  E.mtn0 = 400;
                  E.mtn1 = 2400;
                  A30.L = .68f;
                  A30.g = .12f;
                  A30.s0 = 0;
                  A30.tb = 188 - 40 * .54055f;
                  A30.stopAt = 17;
                  A30.prints(PR, -6, 17, 1.2f, .125f, 0);
                  B30 = Walk(B30);
                  B30.L = .74f;
                  B30.g = .13f;
                  B30.s0 = 0;
                  B30.tb = A30.tb;
                  B30.stopAt = 15;
                  vector<Pr> q;
                  B30.prints(q, -5, 15, 1.25f, .105f, 1);
                  PR.insert(PR.end(), q.begin(), q.end());
                  E.initP(V(0, 0, 5), 26);
                },
                [](Eng &E, F t, Cam &c) {
                  F u = (t - 188.0f) / 9.6f;
                  F k = ez((u - .06f) / .80f);
                  V m = gy(E, A30.path(11.7f));
                  V e = m + mix(V(.10f, 1.42f, -3.6f), V(.30f, 3.15f, -13.4f), k);
                  e.y = max(e.y, E.Hs(e.x, e.z) + .6f);
                  c.look(e + shake(t, .010f), m + mix(V(-.30f, 1.52f, 0), V(-.25f, .80f, -.2f), k),
                         mix(33, 40, k));
                },
                [](Eng &E, F t) {
                  F a = t - 188.0f;
                  F su = ss(.2f, 9.f, a);
                  E.m = DAWN;
                  E.m.fogD = 2600;
                  E.m.stars = .25f * (1 - ss(0, 3, a));
                  begin(E, t, 0);
                  E.sun = true;
                  E.sunD = nrm(V(-.185f, mix(.066f, .112f, su), 1));
                  E.sunC = V(1.0, .36, .12) * mix(2.9f, 4.9f, su);
                  E.sunGlow = V(1, .42, .13) * mix(1.15f, 1.6f, su);
                  E.gl1 = 2.6f;
                  E.gl2 = 2.4f;
                  E.grain = .30f;
                  V m = gy(E, A30.path(11.62f), -.04f);
                  PP p;
                  p.root = m;
                  p.ang = .05f;
                  p.s = 1.05f;
                  p.foot[0] = m + V(.10f, .0f, .05f);
                  p.foot[1] = m + V(-.09f, .0f, -.05f);
                  p.t = t;
                  p.wind = .18f;
                  p.lean = .0f;
                  p.headP = -.05f + .02f * fsin(t * .6f);
                  p.headY = -.85f * ss(4.0f, 5.6f, a);
                  p.hand[0] = V(.245f, .808f, .03f);
                  p.hand[1] = V(-.245f, .808f, .03f);
                  SP = person(p).P;
                  SM = m;
                  E.shadow = [](V o, V d) -> F {
                    V q = SM + V(0, .95f, 0) - o;
                    F t_ = dot(q, d);
                    if (t_ < 0 || len(q - d * t_) > 1.25f) return 1;
                    F s = 1;
                    for (auto &pr : SP) {
                      V a_ = pr.a - o, b_ = pr.b - o;
                      int n = len(pr.b - pr.a) > .15f ? 3 : 1;
                      for (int i = 0; i <= n; i++) {
                        V c_ = mix(a_, b_, i / (F)n);
                        F r_ = mix(pr.ra, pr.rb, i / (F)n);
                        F tt = dot(c_, d);
                        if (tt < 0) continue;
                        F dd = len(c_ - d * tt) - r_;
                        s = min(s, cl(dd / (.004f + tt * .010f) + .5f));
                      }
                      if (s <= 0) break;
                    }
                    return s;
                  };
                  E.glow0(V(0, 0, 5), 26);
                  drawPr(E, 1e3f, [&](const Pr &r, F) {
                    if (!r.row) return V(0, 0, 0);
                    F fl = .92f + .08f * fsin(t * 2 + r.idx);
                    return V(.24f + .20f * ss(-5, 15, r.idx), (.46f + .26f * ss(-5, 15, r.idx)) * fl);
                  });
                  E.drawSky();
                  E.terrain();
                  Rig r = trav(E, p, V(1.0, .34, .11) * mix(.7f, 1, su), 2.8f, .5f, .55f);
                  for (auto &pp : PR)
                    if (pp.row)
                      for (int i = 0; i < 90 / (SC > 1 ? 2 : 1); i++) {
                        uint32_t h = hu(pp.idx * 911u + i * 77u + 5);
                        F r1 = h1(h), r2 = h1(h + 1), r3 = h1(h + 2);
                        F u = fr(t / (3 + 2 * r1) + r2);
                        V o(pp.x + (r1 - .5f) * .22f, 0, pp.z + (r3 - .5f) * .28f);
                        o.y = E.Hh(o.x, o.z) + .8f * u * (.3f + r3);
                        o += drift(o * 1.3f, t * .5f + r1) * (.18f * u);
                        E.mote(o, V(0, .2f, 0), .0038f * (.5f + r2),
                               ember(.55f + .3f * r3) * (.8f * (1 - u) * ss(0, .1f, u)), .6f);
                      }
                  breath(E, r.mouth, nrm(V(-.3f, .08f, 1)), V(), t, 190.4f, .9f, .8f);
                  E.snow(1800, E.c.p + V(0, .2f, 4), V(9, 5, 9), V(-.10, -.22, .03), .55f);
                }});
  // ---------------------------------------------------------------- S31 the last warm print
  SH.push_back({"31 last print", 197.6f, 204.2f,
                [](Eng &E) {
                  dune.ox = 233;
                  dune.oz = 171;
                  E.duneA = .3f;
                  E.detA = .8f;
                  E.mtnA = 0;
                  for (int i = 0; i < 4; i++) {
                    Pr r;
                    r.x = (i & 1 ? .12f : -.12f);
                    r.z = -.62f + i * .70f;
                    r.ang = (i & 1 ? .1f : -.1f) + .05f;
                    r.sc = 1.2f;
                    r.dep = .10f;
                    r.tl = 0;
                    r.row = 1;
                    r.idx = i;
                    PR.push_back(r);
                    Pr q = r;
                    q.x += .72f;
                    q.z -= .2f;
                    q.row = 0;
                    q.idx = 10 + i;
                    q.sc = 1.12f;
                    q.dep = .12f;
                    PR.push_back(q);
                  }
                  E.initP(V(.2f, 0, .4f), 7);
                },
                [](Eng &E, F t, Cam &c) {
                  F u = (t - 197.6f) / 6.4f;
                  V g = gy(E, V());
                  c.look(g + V(mix(-.55f, -.42f, u), mix(.72f, .60f, ez(u)), mix(-1.15f, -.95f, ez(u))) +
                             shake(t, .004f),
                         g + V(.04f, 0, .12f), 36);
                },
                [](Eng &E, F t) {
                  F a = t - 197.6f;
                  E.m = DAWN;
                  begin(E, t, 0);
                  E.sun = true;
                  E.sunD = nrm(V(-.60f, .17f, 1));
                  E.sunC = V(1.0, .36, .12) * 2.6f;
                  E.sunGlow = V(1, .42, .13);
                  E.gl1 = 2.6f;
                  E.gl2 = 1.6f;
                  E.focus = 1.45f;
                  E.aper = .012f;
                  E.fade = 1 - ss(2.0f, 3.6f, a);
                  F w = 1 - ss(.2f, 3.0f, a);
                  E.glow0(V(.2f, 0, .4f), 7);
                  for (auto &p : PR) {
                    E.setP(p, 1);
                    if (!p.row) continue;
                    F I = (p.idx == 1 ? 1 : .45f) * w * (.9f + .1f * fsin(t * 3 + p.idx));
                    E.gprint(p, ember(.22f + .36f * w) * (I * 1.0f));
                  }
                  E.drawSky();
                  E.terrain();
                  E.dof();
                  for (auto &pp : PR)
                    if (pp.row)
                      for (int i = 0; i < 160 / (SC > 1 ? 2 : 1); i++) {
                        uint32_t h = hu(pp.idx * 911u + i * 77u + 5);
                        F r1 = h1(h), r2 = h1(h + 1), r3 = h1(h + 2);
                        F u = fr(t / (2.6f + 2 * r1) + r2);
                        V o(pp.x + (r1 - .5f) * .2f, 0, pp.z + (r3 - .5f) * .28f);
                        o.y = E.Hh(o.x, o.z) + .5f * u * (.3f + r3);
                        o += drift(o * 1.6f, t * .5f + r1) * (.12f * u);
                        E.mote(o, V(0, .15f, 0), .0019f * (.5f + r2),
                               ember(.50f + .3f * r3) * (.75f * w * (1 - u) * ss(0, .1f, u)), .6f);
                      }
                }});
}
