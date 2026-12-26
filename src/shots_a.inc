// Shots 01-17: she walks alone, the storm, the last spark, the light runs back to her.
static Walk WK, WC;
static F Tloc(F t, F a) { return t - a; }
static V gy(Eng &E, V p, F up = 0) {
  p.y = E.Hs(p.x, p.z, .6f) + up;
  return p;
}
static void walkLights(Eng &E, V chest, V col, F r = .5f) { E.L.push_back({chest, col, r}); }
static V g_(Eng &E) { return gy(E, V()); }
static void buildA() {
  // ---------------------------------------------------------------- S01 prints without a walker
  static Walk W0;
  W0.per = 1.0811f;
  W0.tb = BT(0);
  W0.L = .68f;
  W0.path = [](F s) { return V(.42f * sinf(s * .55f + .4f), 0, s); };
  SH.push_back({"01 prints", 0, BT(7),
                [](Eng &E) {
                  E.duneA = .45f;
                  W0.prints(PR, -1, 8, 1.12f, .105f, 0);
                  PR[0].tl = .42;
                  E.initP(V(0, 0, 2), 14);
                },
                [](Eng &E, F t, Cam &c) {
                  F u = t / BT(7);
                  F s = W0.L * (W0.phi(t) * .96f + .35f);
                  V p = gy(E, W0.path(s) * V(.6f, 1, 1));
                  V e = p + V(mix(1.05f, -.75f, ss(0, 1, u)), mix(1.75f, 2.7f, u), mix(-1.9f, -2.6f, u)) +
                        shake(t, .012f);
                  c.look(e, p + V(0, 0, -.30f), 40);
                },
                [](Eng &E, F t) {
                  E.m = BLACK;
                  begin(E, t);
                  E.glow0(V(0, 0, 2), 14);
                  E.gl1 = 1.15f;
                  E.gl2 = 1.3f;
                  drawPr(E, t, [&](const Pr &p, F a) {
                    F fl = .93f + .07f * fsin(t * 7 + p.idx * 2);
                    return V(.30f + .55f * expf(-a / 2.6f),
                             (1.3f * expf(-a * 2.2f) + .80f * expf(-a / 11)) * ss(0, .07f, a) * fl);
                  });
                  for (auto &p : PR) {
                    F a = t - p.tl;
                    if (a > 0 && a < 4)
                      E.L.push_back({V(p.x, E.H0(p.x, p.z) + .16f, p.z),
                                     V(1, .42, .12) * (.012f * expf(-a * 1.6f)), .16f});
                  }
                  E.drawSky();
                  E.terrain();
                  puff(E, t, 1.f);
                  risers(E, t, 46, 2.6f, .42f, .30f, V(.04, 0, .03), [&](const Pr &p) {
                    F a = t - p.tl;
                    return ss(.2f, 1.5f, a) * expf(-a / 8);
                  });
                }});
  // ---------------------------------------------------------------- S02 prints come to the lens
  static Walk W1;
  W1.per = 1.0811f;
  W1.tb = BT(0);
  W1.L = .70f;
  W1.path = [](F s) { return V(.05f + .30f * sinf((10.55f - s) * .50f), 0, 10.55f - s); };
  SH.push_back({"02 toward lens", BT(7), 18.27f,
                [](Eng &E) {
                  E.duneA = .35f;
                  W1.prints(PR, -6, 14, 1.12f, .105f, 0);
                  E.initP(V(0, 0, 6), 17);
                  E.mtnA = .8f;
                },
                [](Eng &E, F t, Cam &c) {
                  F u = (t - BT(7)) / 9.7f;
                  V e = gy(E, V(.30f - .12f * u, 0, mix(.25f, -.25f, ez(u))));
                  e.y += mix(.95f, .52f, ez(u));
                  c.look(e + shake(t, .006f), gy(E, V(.02f, 0, mix(5.0f, 2.3f, ez(u))), .02f),
                         mix(20, 42, ez(u * 1.1f)));
                },
                [](Eng &E, F t) {
                  E.m = BLACK;
                  E.m.stars = .7f;
                  begin(E, t);
                  F out = 1 - ss(16.95f, 17.75f, t);
                  E.fade = 1 - ss(17.3f, 18.05f, t);
                  E.focus = mix(4.6f, 1.15f, ez((W1.phi(t) - 8) / 5.f));
                  E.aper = .0045f;
                  E.glow0(V(0, 0, 6), 17);
                  E.gl1 = 1.15f;
                  E.gl2 = 1.3f;
                  drawPr(E, t, [&](const Pr &p, F a) {
                    F fl = .93f + .07f * fsin(t * 7 + p.idx * 2);
                    return V(.30f + .55f * expf(-a / 2.6f),
                             (1.3f * expf(-a * 2.2f) + .80f * expf(-a / 13)) * ss(0, .07f, a) * fl * out);
                  });
                  for (auto &p : PR) {
                    F a = t - p.tl;
                    if (a > 0 && a < 4)
                      E.L.push_back({V(p.x, E.H0(p.x, p.z) + .16f, p.z),
                                     V(1, .42, .12) * (.012f * expf(-a * 1.6f) * out), .16f});
                  }
                  E.drawSky();
                  E.terrain();
                  E.dof();
                  puff(E, t, 1.0f * out);
                  risers(E, t, 40, 2.8f, .40f, .26f * out, V(.05, 0, -.03), [&](const Pr &p) {
                    F a = t - p.tl;
                    return ss(.2f, 1.5f, a) * expf(-a / 9);
                  });
                }});
  // ---------------------------------------------------------------- S03 first breath
  SH.push_back({"03 breath", 18.27f, BT(18),
                [](Eng &E) {
                  E.duneA = .5f;
                  E.mtnA = .8f;
                },
                [](Eng &E, F t, Cam &c) {
                  F u = (t - 18.27f) / 2.2f;
                  V g = gy(E, V());
                  c.look(g + V(.30f + .05f * u, 1.55f, -1.22f + .06f * u) + shake(t, .006f),
                         g + V(.26f + .04f * u, 1.51f, 0), 27);
                },
                [](Eng &E, F t) {
                  F a = t - 18.27f;
                  E.m = mix(BLACK, NIGHT, .10f + .35f * ss(0, 2.2f, a));
                  begin(E, t, .25f * ss(.6f, 2.2f, a));
                  auNight(E);
                  E.focus = 1.25f;
                  E.aper = .016f;
                  V g = gy(E, V());
                  PP p;
                  p.root = g + V(0, -.03f, 0);
                  p.ang = PI / 2;
                  p.foot[0] = g + V(.0f, 0, -.09f);
                  p.foot[1] = g + V(0, 0, .09f);
                  p.t = t;
                  p.wind = .16f;
                  p.lean = .05f;
                  p.headP = mix(.10f, -.06f, ss(0, 1.6f, a));
                  Rig r = person(p);
                  F w = ss(0, .12f, a) * (.25f + .75f * expf(-a * 1.1f));
                  E.L.push_back({r.mouth + V(.10f + .12f * min(a, 1.f), .015f, -.03f),
                                 V(1, .46, .16) * (.040f * w), .10f});
                  E.drawSky();
                  E.terrain();
                  E.dof();
                  r = trav(E, p, rimN * (.45f + .4f * ss(0, 2, a)), 2.6f, .50f, 1.15f);
                  breath(E, r.mouth, nrm(V(1, .10f, -.12f)), V(), t, 18.27f, 2.6f, .62f);
                  E.snow(1500, g + V(.3f, 1.5f, 0), V(3, 2, 3), V(-.15, -.35, .05), 1.0f);
                }});
  // ---------------------------------------------------------------- S04 aurora ignites, title
  static Walk W4;
  W4.path = [](F s) { return V(.2f + .9f * sinf(s * .16f), 0, s); };
  SH.push_back({"04 title", BT(18), BT(24),
                [](Eng &E) {
                  E.mtnA = 1.7f;
                  E.mtn0 = 230;
                  E.mtn1 = 1700;
                  E.duneA = .9f;
                  dune.ox = 120;
                  dune.oz = 330;
                  W4.tb = BT(18) - 30 * W4.per;
                  W4.stopAt = 30;
                  W4.L = .62f;
                  W4.prints(PR, 3, 30, 1.35f, .12f, 0);
                  E.initP(V(0, 0, 14), 26);
                },
                [](Eng &E, F t, Cam &c) {
                  F u = (t - BT(18)) / 6.5f;
                  V e = gy(E, V(.4f, 0, mix(3.4f, 1.2f, ez(u))));
                  e.y = max(e.y, E.Hs(0, 18)) + mix(1.7f, 2.6f, u);
                  c.look(e + shake(t, .012f), e + V(-.05f, mix(4.6f, 5.6f, ez(u)), 20), mix(58, 60, u));
                },
                [](Eng &E, F t) {
                  F a = t - BT(18);
                  E.m = mix(BLACK, NIGHT, .22f + .78f * ss(0, 4.2f, a));
                  E.fade = .35f + .65f * ss(0, .8f, a);
                  begin(E, t * 1.3f, .55f + .6f * env(t));
                  auNight(E, 1.0f);
                  E.reveal = mix(-.1f, 1.35f, ss(.1f, 4.6f, a));
                  E.m.aurC = E.m.aurC * ss(.5f, 4, a);
                  E.glow0(V(0, 0, 14), 26);
                  E.gl1 = 2.0f;
                  E.gl2 = 1.3f;
                  drawPr(E, t, [&](const Pr &p, F ag) {
                    return V(.25f + .5f * ss(3, 30, p.idx), .12f + .75f * ss(3, 30, p.idx));
                  });
                  E.drawSky();
                  E.terrain();
                  PP p;
                  W4.pose(E, t, p);
                  p.wind = .35f;
                  p.headP = -.35f * ss(1, 3, a);
                  p.s = 1.12f;
                  Rig r = person(p);
                  trav(E, p, V(.06, .34, .30) * (.25f + .75f * ss(.5f, 4, a)), 2.f, .55f);
                  E.snow(4500, E.c.p + V(0, 0, 9), V(20, 9, 20), V(-.25, -.5, -.1), 1.0f);
                }});
  // ---------------------------------------------------------------- S05 wide: she walks away, leaving light
  static Walk W5;
  W5.path = [](F s) { return V(1.6f - 4.2f * sinf(s * .070f + .10f) - 1.0f * sinf(s * .15f), 0, s); };
  SH.push_back({"05 track", BT(24), BT(32),
                [](Eng &E) {
                  E.mtnA = 1.55f;
                  E.mtn0 = 260;
                  E.mtn1 = 1900;
                  E.duneA = 1.15f;
                  W5.L = .66f;
                  W5.g = .13f;
                  W5.s0 = 20.5f;
                  W5.tb = BT(24);
                  W5.prints(PR, -27, 18, 1.55f, .13f, 0);
                  E.initP(V(0, 0, 20), 42);
                  E.org = V(0, 0, 40);
                },
                [](Eng &E, F t, Cam &c) {
                  F u = (t - BT(24)) / 8.65f;
                  F yb = max(E.Hs(.6f, 0) + 3.7f, E.Hs(-2, 30) + 3.7f);
                  V e(mix(1.3f, -.6f, u), yb + mix(-1.3f, 2.9f, ez(u)), mix(-1.2f, 2.4f, u));
                  e.y = max(e.y, E.Hs(e.x, e.z) + 1.3f);
                  c.look(e + shake(t, .015f), V(mix(.3f, -.9f, u), e.y + mix(2.8f, -1.9f, ez(u)), 40), 50);
                },
                [](Eng &E, F t) {
                  E.m = NIGHT;
                  F ev = env(t);
                  E.m.aurC = E.m.aurC * (.6f + .7f * ev);
                  begin(E, t * 1.3f, .65f + .55f * ev);
                  auNight(E);
                  E.glow0(V(0, 0, 20), 42);
                  E.gl1 = 2.3f;
                  E.gl2 = 1.5f;
                  F ph = W5.phi(t);
                  drawPr(E, t, [&](const Pr &p, F a) {
                    F d = ph - p.idx;
                    F k = expf(-max(d, 0.f) / 20);
                    return V(.28f + .60f * k, .28f + .62f * k + .9f * expf(-a * 3));
                  });
                  PP p;
                  W5.pose(E, t, p);
                  p.s = 1.18f;
                  p.wind = .55f;
                  walkLights(E, p.root + V(0, 1.1f, -.4f), V(1.0, .42, .12) * .12f, .6f);
                  E.drawSky();
                  E.terrain();
                  trav(E, p, V(.06, .34, .30), 2.f, .55f);
                  risers(E, t, 14, 3.f, .7f, .30f, V(.15, 0, 0), [&](const Pr &p) { return .6f; }, .006f);
                  E.snow(6000, E.c.p + V(0, -1, 14), V(30, 14, 30), V(-.4, -.55, -.1), 1.0f);
                }});
  // ---------------------------------------------------------------- S06 the aurora's words fall
  static Walk W6;
  W6.path = [](F s) { return V(.55f + .25f * sinf(s * .4f), 0, s); };
  SH.push_back(
      {"06 look up", BT(32), BT(39),
       [](Eng &E) {
         dune.ox = 300;
         E.mtnA = 1.15f;
         E.mtn0 = 300;
         W6.tb = BT(32) - 12 * W6.per + 2 * W6.per;
         W6.stopAt = 12;
         W6.s0 = -2.6f;
         W6.prints(PR, 2, 12, 1.2f, .115f, 0);
         E.initP(V(0, 0, 3), 14);
       },
       [](Eng &E, F t, Cam &c) {
         F u = (t - BT(32)) / 7.6f;
         V g = gy(E, V(.5f, 0, 0));
         V e = g + V(mix(-.55f, -.1f, u), mix(.75f, 1.0f, u), mix(.15f, .9f, ez(u)));
         c.look(e + shake(t, .010f), e + V(mix(.42f, .34f, u), mix(1.35f, 1.95f, ez(u)), 5), mix(50, 56, u));
       },
       [](Eng &E, F t) {
         F a = t - BT(32);
         E.m = NIGHT;
         F ev = env(t);
         begin(E, t * 1.5f, .8f + .6f * ev);
         auNight(E, 1.1f);
         E.fall = 1.9f * ss(.4f, 2.0f, a);
         E.m.aurC = E.m.aurC * (.8f + .7f * ev);
         E.glow0(V(0, 0, 3), 14);
         E.gl1 = 1.8f;
         E.gl2 = 1.2f;
         drawPr(E, t, [&](const Pr &p, F ag) {
           return V(.35f + .35f * expf(-ag / 5), .45f + .4f * expf(-ag / 3));
         });
         E.drawSky();
         E.terrain();
         PP p;
         W6.pose(E, t, p);
         p.wind = .32f + .1f * fsin(t);
         p.headP = -.62f * ss(.9f, 2.6f, a);
         p.lean = mix(.08f, -.03f, ss(.9f, 2.4f, a));
         F hu_ = ss(2.8f, 4.4f, a);
         p.hand[0] = mix(p.hand[0], V(.24f, 1.20f, .34f), hu_);
         p.palm[0] = V(0, 1, 0);
         Rig r = trav(E, p, V(.055, .27, .25), 2.3f, .45f);
         // falling syllables of light
         Rng q(5150);
         for (int i = 0; i < 520 / (SC > 1 ? 2 : 1); i++) {
           F x = q.u(), zz = q.u(), s = q.u(), v = .55f + .7f * q.u();
           F H_ = 7.5f;
           F y = H_ * (1 - fr(s + a * v / H_));
           V o(E.c.p.x + (x - .5f) * 9, E.Hs(.5f, 2) + y, E.c.p.z + 1.4f + zz * 8);
           F b = ss(0, .6f, y) * (1 - ss(H_ - 1.5f, H_, y)) * ss(.3f + s * 2.2f, 1.3f + s * 2.2f, a);
           o.x += .25f * fsin(a * .9f + i);
           E.mote(o, V(0, -v, 0), .0085f * (.4f + q.u()), mix(teal, V(.75, 1, .95), .35f) * (1.6f * b), .8f);
         }
         E.snow(3000, E.c.p + V(0, 1, 3), V(10, 7, 10), V(-.12, -.35, -.05), .9f);
       }});
  // ---------------------------------------------------------------- S07 side tracking walk
  static Walk W7;
  W7.path = [](F s) { return V(s, 0, .35f * sinf(s * .35f)); };
  SH.push_back({"07 side walk", BT(39), BT(47),
                [](Eng &E) {
                  dune.ox = 40;
                  dune.oz = 90;
                  E.mtnA = 1.25f;
                  E.mtn0 = 240;
                  E.duneA = .75f;
                  W7.L = .62f;
                  W7.tb = BT(39);
                  W7.s0 = 0;
                  W7.prints(PR, -14, 18, 1.12f, .115f, 0);
                  E.initP(V(3.6f, 0, 0), 26);
                },
                [](Eng &E, F t, Cam &c) {
                  F u = (t - BT(39)) / 8.65f;
                  V b = W7.at(t);
                  F y = E.Hs(b.x, b.z, 3);
                  V e(b.x + mix(-1.6f, .7f, ez(u)), 0, mix(-5.4f, -4.7f, u));
                  e.y = max(y + .95f, E.Hs(e.x, e.z) + .45f);
                  c.look(e + shake(t, .018f), V(b.x + mix(-.75f, .25f, ez(u)), y + 1.12f, 0), 31);
                },
                [](Eng &E, F t) {
                  E.m = NIGHT2;
                  F ev = env(t);
                  begin(E, t * 1.3f, .55f + .5f * ev);
                  auNight(E, .9f);
                  for (auto &k : E.cur) {
                    k.base -= 170;
                  }
                  E.focus = 5;
                  E.aper = .012f;
                  E.glow0(V(3.6f, 0, 0), 26);
                  E.gl1 = 1.5f;
                  E.gl2 = 1.3f;
                  F ph = W7.phi(t);
                  drawPr(E, t, [&](const Pr &p, F a) {
                    F k = expf(-max(ph - p.idx, 0.f) / 9);
                    return V(.30f + .5f * k, .22f + .6f * k + .6f * expf(-a * 4));
                  });
                  PP p;
                  W7.pose(E, t, p);
                  p.wind = .55f + .12f * fsin(t * 1.7f);
                  p.headP = .06f;
                  walkLights(E, p.root + V(.25f, 1.45f, 0), V(1, .5, .2) * .016f, .15f);
                  E.drawSky();
                  E.terrain();
                  E.dof();
                  Rig r = trav(E, p, rimN, 2.4f, .45f);
                  puff(E, t, .75f, V(.5, 0, 0));
                  risers(E, t, 26, 2.4f, .40f, .30f, V(-.25, 0, 0),
                         [&](const Pr &p) { return expf(-max(ph - p.idx, 0.f) / 8); });
                  for (int n = 39; n < 47; n += 2)
                    breath(E, r.mouth, nrm(V(1, .12f, -.1f)), V(W7.L / W7.per, 0, 0), t, BT(n) + .15f, 2.4f,
                           1.0f);
                  E.snow(6500, V(E.c.p.x, E.c.p.y + .4f, -.5f), V(12, 6, 12), V(-.7, -.55, .1), 1.1f);
                }});
  // ---------------------------------------------------------------- S08 aerial: one line across the white
  static Walk W8;
  W8.path = [](F s) { return V(20 * sinf(s * .055f) + 10 * sinf(s * .021f + 2), 0, s * .74f); };
  SH.push_back({"08 aerial", BT(47), BT(53),
                [](Eng &E) {
                  dune.ox = 420;
                  dune.oz = 60;
                  E.mtnA = 0;
                  E.duneA = 1.9f;
                  E.detA = 0;
                  W8.L = .62f;
                  W8.tb = BT(47);
                  W8.s0 = 150;
                  W8.prints(PR, -235, 12, 1.3f, .1f, 0);
                },
                [](Eng &E, F t, Cam &c) {
                  F u = (t - BT(47)) / 6.5f;
                  V b = W8.at(t);
                  V e(b.x + mix(6, -10, u), mix(30, 58, ez(u)), b.z - mix(20, 46, ez(u)));
                  c.look(e, V(b.x + mix(0, -3, u), 0, b.z - mix(3, 20, ez(u))), 44, mix(.05f, -.06f, u));
                },
                [](Eng &E, F t) {
                  E.m = NIGHT;
                  F ev = env(t);
                  E.m.amb = E.m.amb * .55f;
                  E.moonD = nrm(V(-.9f, .16f, .35f));
                  E.m.moonC = E.m.moonC * 1.25f;
                  E.m.aurC = V(.001, .010, .009) * (.6f + .7f * ev);
                  begin(E, t);
                  E.grain = .30f;
                  E.glow0(V(0, 0, 70), 190);
                  E.gl1 = 1.0f;
                  E.gl2 = 2.2f;
                  F ph = W8.phi(t);
                  for (auto &p : PR) {
                    F a = t - p.tl;
                    if (a < 0) continue;
                    F k = expf(-max(ph - p.idx, 0.f) / 70);
                    E.gsp(E.gB, p.x, p.z, .55f, ember(.26f + .6f * k) * (.022f + .060f * k));
                    E.gsp(E.gB, p.x, p.z, 1.9f, ember(.26f + .4f * k) * (.0008f + .0022f * k));
                  }
                  V sh = V(.6, .8, 0);
                  (void)sh;
                  E.field = [&](F x, F z) {
                    F n = nt(x * .018f + t * .05f, z * .012f + 3) * nt(x * .03f - t * .04f, z * .02f + 9);
                    return V(.004, .060, .046) * (n * n * 3.0f * (.5f + .8f * ev));
                  };
                  E.drawSky();
                  E.terrain();
                  for (auto &p : PR) {
                    F a = t - p.tl;
                    if (a < 0) continue;
                    F k = expf(-max(ph - p.idx, 0.f) / 70);
                    E.mote(V(p.x, E.H0(p.x, p.z) + .05f, p.z), V(), .085f,
                           ember(.35f + .6f * k) * (.45f + .9f * k), .6f);
                  }
                  PP p;
                  W8.pose(E, t, p);
                  p.s = 1.7f;
                  p.wind = .5f;
                  trav(E, p, V(.10, .42, .38), 1.6f, .6f);
                  E.snow(5000, E.c.p + V(0, -14, 10), V(46, 34, 46), V(-1.2, -1.0, -.4), .9f, .0035f);
                }});
  // ---------------------------------------------------------------- S09 boots
  static Walk W9;
  W9.path = [](F s) { return V(s, 0, .0f); };
  SH.push_back({"09 boots", BT(53), BT(56),
                [](Eng &E) {
                  dune.ox = 77;
                  dune.oz = 210;
                  E.mtnA = 1.0f;
                  E.duneA = .4f;
                  W9.L = .60f;
                  W9.tb = BT(53);
                  W9.s0 = -1.35f;
                  W9.prints(PR, -8, 9, 1.10f, .11f, 0);
                  E.initP(V(0, 0, 0), 10);
                },
                [](Eng &E, F t, Cam &c) {
                  F u = (t - BT(53)) / 3.25f;
                  V e = gy(E, V(mix(-.15f, .35f, u), 0, -1.75f));
                  e.y = E.Hs(0, 0) + .36f;
                  c.look(e + shake(t, .008f), V(mix(-.25f, .30f, u), E.Hs(0, 0) + .30f, 0), 37);
                },
                [](Eng &E, F t) {
                  E.m = NIGHT2;
                  begin(E, t, .5f);
                  auNight(E, .9f);
                  for (auto &k : E.cur) k.base -= 250;
                  E.focus = 1.75f;
                  E.aper = .014f;
                  E.glow0(V(0, 0, 0), 10);
                  E.gl1 = 1.8f;
                  E.gl2 = 1.3f;
                  drawPr(E, t, [&](const Pr &p, F a) {
                    return V(.38f + .5f * expf(-a / 2.5f), .45f + .9f * expf(-a * 2.5f));
                  });
                  E.drawSky();
                  E.terrain();
                  E.dof();
                  PP p;
                  W9.pose(E, t, p);
                  p.wind = .5f;
                  Rig r = trav(E, p, rimN, 2.4f, .5f);
                  puff(E, t, 1.4f, V(.6, 0, 0));
                  risers(E, t, 60, 2.0f, .34f, .42f, V(-.1, 0, 0), [&](const Pr &p) { return .8f; });
                  E.snow(4500, E.c.p + V(0, .3f, 1.6f), V(5, 2.6, 5), V(-.5, -.5, .1), 1.0f);
                }});
  // ---------------------------------------------------------------- S10 the hand reaching into empty air
  SH.push_back({"10 hand", BT(56), BT(58),
                [](Eng &E) {
                  E.duneA = .5f;
                  E.mtnA = 1;
                },
                [](Eng &E, F t, Cam &c) {
                  F u = (t - BT(56)) / 2.16f;
                  V g = gy(E, V());
                  c.look(g + V(1.02f, 1.66f - .03f * u, -.78f + .06f * u) + shake(t, .005f),
                         g + V(.60f, 1.17f, -.10f), 27);
                },
                [](Eng &E, F t) {
                  F a = t - BT(56);
                  E.m = NIGHT2;
                  begin(E, t * 1.3f, .9f);
                  auNight(E, 1.2f);
                  for (auto &k : E.cur) k.base -= 330;
                  E.focus = 1.05f;
                  E.aper = .018f;
                  V g = gy(E, V());
                  PP p;
                  p.root = g;
                  p.ang = PI / 2;
                  p.foot[0] = g + V(.1f, 0, -.09f);
                  p.foot[1] = g + V(-.1f, 0, .09f);
                  p.t = t;
                  p.wind = .3f;
                  p.lean = .06f;
                  F e = ez(a / 1.5f);
                  p.hand[0] = mix(V(.20f, 1.00f, .30f), V(.10f, 1.13f, .50f), e);
                  p.palm[0] = V(0, 1, .1f);
                  p.grip = mix(.6f, -.1f, e);
                  p.hand[1] = V(-.26f, .86f, .05f);
                  E.drawSky();
                  E.terrain();
                  E.dof();
                  Rig r = trav(E, p, V(.05, .21, .25), 1.9f, 1.0f, 1.2f);
                  Rng q(99);
                  for (int i = 0; i < 16; i++) {
                    F s = q.u(), xx = q.u(), zz = q.u();
                    F y = .75f - (a - 1.2f * s) * .42f;
                    V o = r.handP[0] + V((xx - .45f) * .30f, max(y, .030f + .01f * zz), (zz - .5f) * .14f);
                    if (a < 1.2f * s - .4f) continue;
                    E.mote(o, V(0, y > .03f ? -.42f : 0, 0), .0024f * (.6f + s), V(.65, .85, 1) * .50f, .7f);
                  }
                  E.snow(3800, g + V(.6f, 1.2f, .4f), V(3.4, 2.2, 3.4), V(-.12, -.40, .05), 1.5f);
                }});
  // ---------------------------------------------------------------- S11 cheek, and a whisper of dust
  SH.push_back({"11 cheek", BT(58), BT(64),
                [](Eng &E) {
                  E.duneA = .5f;
                  E.mtnA = 1;
                },
                [](Eng &E, F t, Cam &c) {
                  F u = (t - BT(58)) / 6.5f;
                  V g = gy(E, V());
                  c.look(g + V(mix(.62f, .40f, ez(u)), 1.56f, mix(-.98f, -1.12f, u)) + shake(t, .005f),
                         g + V(mix(.10f, .04f, u), 1.505f, 0), mix(26, 29, u));
                },
                [](Eng &E, F t) {
                  F a = t - BT(58);
                  E.m = NIGHT2;
                  begin(E, t * 1.3f, .9f);
                  auNight(E, 1.1f);
                  for (auto &k : E.cur) k.base -= 330;
                  E.focus = 1.05f;
                  E.aper = .018f;
                  V g = gy(E, V());
                  PP p;
                  p.root = g;
                  p.ang = PI / 2;
                  p.foot[0] = g + V(.0f, 0, -.09f);
                  p.foot[1] = g + V(0, 0, .09f);
                  p.t = t;
                  p.wind = .22f;
                  p.lean = .05f;
                  p.headP = .05f + .10f * ss(2, 2.8f, a) - .08f * ss(3, 5.5f, a);
                  p.headY = .12f - .05f * ss(0, 2, a) + .30f * ss(3.4f, 5.2f, a);
                  Rig r = person(p);
                  V ck = r.headC + V(.062f, -.045f, -.074f);
                  F la = 2.05f;
                  F ml = ss(la, la + .35f, a) * (1 - .45f * ss(la + 1.5f, la + 4, a));
                  E.L.push_back({r.headC + V(.35f, .15f, -.55f), V(.012, .028, .045), .25f});
                  E.L.push_back({ck + V(.03f, 0, -.09f), V(1, .42, .14) * (.0065f * ml), .055f});
                  V sp = r.headC + V(-.16f, .0f, -.10f);
                  F wh = ss(2.8f, 4.2f, a);
                  E.L.push_back({sp, V(1, .44, .14) * (.016f * wh), .12f});
                  E.drawSky();
                  E.terrain();
                  E.dof();
                  r = trav(E, p, V(.045, .19, .24), 2.5f, .60f, 1.25f);
                  if (a < la + .3f) {
                    F k = cl(a / la);
                    V o = ck + V(-.05f * sinf(k * 7) * (1 - k) + .05f * (1 - k), .42f * (1 - k), -.012f);
                    E.mote(o, V(0, -.2f * (1 - k), 0), .0042f,
                           mix(V(.75, .92, 1), V(1, .6, .3), ss(la, la + .3f, a)) *
                               (1.3f * (1 - ss(la + .1f, la + .3f, a))),
                           .8f);
                  }
                  {
                    Rng q(12);
                    int n = 9000 / (SC > 1 ? 3 : 1);
                    for (int i = 0; i < n; i++) {
                      F s = q.u(), r1 = q.n(), r2 = q.n(), r3 = q.n(), b = q.u();
                      F k = (a - 2.6f) * .42f - s * .75f;
                      if (k < 0 || k > 1.15f) continue;
                      F th = mix(-2.7f, .42f, k);
                      F R = .235f + .05f * sinf(k * 6);
                      V o = r.headC +
                            V(sinf(th) * R * 1.0f - .03f, -.20f + .26f * k + .035f * sinf(k * 8 + t * .8f),
                              -cosf(th) * R * .92f) +
                            V(r1, r2, r3) * (.010f + .030f * fabsf(sinf(s * 19)) * .8f);
                      o += drift(o * 5.f, t) * .022f;
                      o = o + V(-.9f * (1 - ss(0, .35f, k)), -.22f * (1 - ss(0, .35f, k)), 0);
                      E.mote(o, V(.35, .1, 0), .0013f * (.5f + b),
                             ember(.75f - .25f * s) *
                                 (.17f * ss(0, .15f, k) * (1 - ss(.85f, 1.15f, k)) * (b > .97f ? 6.f : 1.f)),
                             .6f);
                    }
                  }
                  breath(E, r.mouth, nrm(V(1, .10f, -.25f)), V(), t, BT(61), 1.5f, .6f);
                  E.snow(3000, g + V(.2f, 1.5f, .3f), V(3.2, 2, 3.2), V(-.12, -.36, .05), 1.2f);
                }});
  // ---------------------------------------------------------------- S12 the prints stir behind her
  static Walk W12;
  W12.path = [](F s) { return V(.16f * sinf(s * .5f + .6f), 0, s); };
  SH.push_back(
      {"12 stir", BT(64), BT(68),
       [](Eng &E) {
         dune.ox = 510;
         dune.oz = 140;
         E.duneA = .45f;
         E.mtnA = 1.2f;
         W12.L = .64f;
         W12.tb = BT(64);
         W12.s0 = 6.2f;
         W12.prints(PR, -9, 8, 1.12f, .11f, 0);
         E.initP(V(0, 0, 6), 16);
       },
       [](Eng &E, F t, Cam &c) {
         F u = (t - BT(64)) / 4.3f;
         V e = gy(E, V(-.42f + .10f * u, 0, -.55f + .25f * u));
         e.y = E.Hs(0, 1) + .34f;
         c.look(e + shake(t, .006f), gy(E, V(.12f, 0, 3.2f), .42f), 36);
       },
       [](Eng &E, F t) {
         F a = t - BT(64);
         E.m = NIGHT2;
         begin(E, t * 1.3f, .6f);
         auNight(E, .9f);
         for (auto &k : E.cur) k.base -= 170;
         F pl = pulse(t, 3.0f);
         PP p;
         W12.pose(E, t, p);
         p.wind = .4f;
         E.focus = 1.9f;
         E.aper = .0065f;
         E.glow0(V(0, 0, 6), 16);
         E.gl1 = 1.7f;
         E.gl2 = 1.4f;
         drawPr(E, t, [&](const Pr &q, F ag) {
           F nr = 1 - ss(0, 5, E.c.p.z < q.z ? q.z : 0.f);
           F k = ss(.2f, 1.6f, a) * nr;
           return V(.34f + .30f * k * pl + .35f * expf(-ag / 3), .40f + .95f * k * pl + .35f * expf(-ag / 3));
         });
         E.drawSky();
         E.terrain();
         trav(E, p, rimN, 2.2f, .5f);
         E.dof();
         // embers lift on the beat, hover, sink
         for (auto &q : PR) {
           if (q.z > 4.4f || t < q.tl) continue;
           F y0 = E.H0(q.x, q.z);
           for (int i = 0; i < 420 / (SC > 1 ? 3 : 1); i++) {
             uint32_t h = hu(q.idx * 911u + i * 77u);
             F r1 = h1(h), r2 = h1(h + 1), r3 = h1(h + 2), r4 = h1(h + 3);
             F n0 = floorf(bp(t));
             F up = 0;
             for (int m = 0; m < 2; m++) {
               F aa = t - BT(n0 - m) - .05f * r1;
               if (aa < 0 || n0 - m < 64) continue;
               up += (1 - expf(-5 * aa)) * expf(-1.05f * aa) * (1 + .35f * (n0 - m - 64));
             }
             V o(q.x + (r1 - .5f) * .16f, y0 - .03f + (.05f + .34f * r3 * r3) * up, q.z + (r2 - .5f) * .26f);
             o += drift(o * 3.f + V(r4, 0, 0), t * 1.2f) * (.045f * up);
             E.mote(o, V(0, .1f, 0), .0020f * (.6f + r2),
                    ember(.50f + .35f * r4) * (.42f * min(up * 1.5f, 1.f) * (r4 > .96f ? 4.f : 1.f)), .6f);
           }
         }
         E.snow(3500, E.c.p + V(0, .6f, 2.5f), V(7, 3, 7), V(-.3, -.45, 0), 1.0f);
       }});
  // ---------------------------------------------------------------- S13 she turns: nothing there
  static Walk W13;
  W13.path = [](F s) { return V(.10f * sinf(s * .6f), 0, s); };
  SH.push_back({"13 turn", BT(68), BT(73),
                [](Eng &E) {
                  dune.ox = 510;
                  dune.oz = 140;
                  E.duneA = .45f;
                  E.mtnA = 1.2f;
                  W13.tb = BT(68) - 7 * W13.per;
                  W13.stopAt = 8;
                  W13.s0 = -.6f;
                  W13.prints(PR, -3, 8, 1.12f, .11f, 0);
                  E.initP(V(0, 0, 2), 12);
                },
                [](Eng &E, F t, Cam &c) {
                  F u = (t - BT(68)) / 5.4f;
                  V g = gy(E, V());
                  c.look(V(.55f - .2f * u, E.Hs(0, 2) + 1.05f - .12f * u, mix(-.7f, .35f, ez(u))) +
                             shake(t, .010f),
                         V(.06f, E.Hs(0, 4) + .98f, 4.4f), 33);
                },
                [](Eng &E, F t) {
                  F a = t - BT(68);
                  F tT = 1.55f;
                  E.m = NIGHT2;
                  begin(E, t * 1.3f, .5f);
                  auNight(E, .8f);
                  for (auto &k : E.cur) k.base -= 170;
                  E.focus = 4.3f;
                  E.aper = .012f;
                  F drop = ss(tT - .05f, tT + .40f, a);
                  F tr = ez((a - tT + .15f) / 1.1f);
                  PP p;
                  W13.pose(E, t, p);
                  p.wind = .35f;
                  p.ang += PI * .93f * tr;
                  if (tr > 0) {
                    for (int k = 0; k < 2; k++) {
                      F sx = k ? -1 : 1;
                      V q = p.root;
                      V tg = q + V(cosf(p.ang) * .09f * sx, 0, -sinf(p.ang) * .09f * sx);
                      tg.y = q.y;
                      F st = k ? ss(0, .6f, tr) : ss(.4f, 1, tr);
                      p.foot[k] = mix(p.foot[k], tg, st);
                      p.foot[k].y += .07f * sinf(st * PI);
                      p.fyaw[k] = 0;
                      p.fpit[k] = 0;
                    }
                    p.headY = -.75f * sinf(tr * PI) * 1.f;
                    p.headP = .10f + .26f * ss(2.9f, 4.0f, a);
                    p.hand[0] = mix(p.hand[0], V(.28f, .86f, .08f), tr);
                    p.hand[1] = mix(p.hand[1], V(-.28f, .86f, .08f), tr);
                  }
                  E.glow0(V(0, 0, 2), 12);
                  E.gl1 = 1.7f;
                  E.gl2 = 1.4f;
                  E.gsp(E.gB, p.root.x, p.root.z, .22f, V(-.004, -.014, -.032));
                  drawPr(E, t, [&](const Pr &q, F ag) {
                    F up = (1 - drop);
                    return V(.36f + .32f * up, .38f + .62f * up);
                  });
                  E.L.push_back({V(.8f, E.Hs(0, 3) + 1.9f, 2.3f), V(.030, .060, .095), .5f});
                  E.drawSky();
                  E.terrain();
                  Rig r = trav(E, p, rimN, 2.4f, .6f);
                  for (auto &q : PR) {
                    if (t < q.tl) continue;
                    F y0 = E.H0(q.x, q.z);
                    F fa = max(0.f, a - tT);
                    for (int i = 0; i < 460 / (SC > 1 ? 3 : 1); i++) {
                      uint32_t h = hu(q.idx * 911u + i * 77u);
                      F r1 = h1(h), r2 = h1(h + 1), r3 = h1(h + 2), r4 = h1(h + 3);
                      F hh = (.10f + .80f * r3 * r3) * (.5f + .5f * ss(0, 1.2f, a));
                      F y = hh - 1.9f * fa * fa * (.7f + .6f * r1);
                      if (y < 0) continue;
                      V o(q.x + (r1 - .5f) * .22f, y0 + y, q.z + (r2 - .5f) * .30f);
                      o += drift(o * 2.4f + V(r4, 0, 0), t * 1.1f) * (.07f * (1 - drop));
                      E.mote(o, V(0, -3.8f * fa, 0), .0022f * (.6f + r2),
                             ember(.50f + .35f * r4) * (.42f * (r4 > .96f ? 4.f : 1.f)), .6f);
                    }
                  }
                  breath(E, r.mouth, nrm(V(1, .02f, -.35f)), V(), t, BT(68) + 3.0f, 1.0f, .8f);
                  E.snow(5200, V(0, E.Hs(0, 3) + 1.3f, 3), V(9, 4.5, 9), V(-.35, -.5, 0), 1.05f);
                }});
  // ---------------------------------------------------------------- S14 the weather turns
  static Walk W14;
  W14.path = [](F s) { return V(s, 0, .5f * sinf(s * .22f)); };
  SH.push_back({"14 storm front", BT(73), BT(80),
                [](Eng &E) {
                  dune.ox = 120;
                  dune.oz = 480;
                  E.mtnA = 1.5f;
                  E.mtn0 = 200;
                  E.mtn1 = 1500;
                  E.duneA = 1.1f;
                  W14.tb = BT(73);
                  W14.s0 = -5;
                  W14.prints(PR, -26, 14, 1.35f, .12f, 0);
                  E.initP(V(-4, 0, 0), 34);
                },
                [](Eng &E, F t, Cam &c) {
                  F u = (t - BT(73)) / 7.57f;
                  V e = V(mix(-1.5f, 3.2f, u), 0, mix(-15.5f, -13.0f, u));
                  e.y = max(E.Hs(e.x, e.z) + 1.6f, E.Hs(0, 0) + 2.3f);
                  c.look(e + shake(t, .02f + .05f * u),
                         V(mix(-1.6f, 2.6f, u), E.Hs(0, 0) + mix(3.0f, 2.0f, u), 0), 40);
                },
                [](Eng &E, F t) {
                  F a = t - BT(73), u = a / 7.57f;
                  F k = ss(1.2f, 7.2f, a);
                  E.m = mix(NIGHT, STORM, k);
                  E.m.fogD = mix(2200, 50, powf(k, .45f));
                  begin(E, t * 1.6f, (.9f * (1 - ss(.5f, 5, a))) * (.6f + .5f * env(t)));
                  auNight(E, 1);
                  E.glow0(V(-4, 0, 0), 34);
                  E.gl1 = 1.9f;
                  E.gl2 = 1.4f;
                  F ph = W14.phi(t);
                  drawPr(E, t, [&](const Pr &p, F ag) {
                    F q = expf(-max(ph - p.idx, 0.f) / 11);
                    return V(.26f + .5f * q, (.18f + .6f * q) * (1 - .45f * k));
                  });
                  PP p;
                  W14.pose(E, t, p);
                  p.lean = mix(.08f, .24f, k);
                  p.wind = mix(.4f, 1, k);
                  p.gust = mix(.03f, .07f, k);
                  E.drawSky();
                  E.terrain();
                  trav(E, p, mix(V(.06, .30, .28), V(.07, .12, .20), k), 2.1f, .5f);
                  E.snow(4000 + 9000 * k, V(E.c.p.x, E.c.p.y, -8), V(22, 11, 18),
                         V(mix(-.6f, -9.f, k), mix(-.5f, -1.8f, k), .6f * k), mix(1.0f, 2.0f, k), .0034f);
                }});
  // ---------------------------------------------------------------- S15 blizzard: lights go out one by one
  static Walk W15;
  W15.path = [](F s) { return V(s, 0, .2f * sinf(s * .5f)); };
  SH.push_back({"15 blizzard", BT(80), BT(87),
                [](Eng &E) {
                  dune.ox = 40;
                  dune.oz = 90;
                  E.mtnA = 0;
                  E.duneA = .6f;
                  W15.per = 1.0811f;
                  W15.L = .44f;
                  W15.tb = BT(80);
                  W15.s0 = 0;
                  W15.prints(PR, -9, 8, 1.12f, .12f, 0);
                  E.initP(V(0, 0, 0), 18);
                },
                [](Eng &E, F t, Cam &c) {
                  F u = (t - BT(80)) / 7.57f;
                  V b = W15.at(t);
                  F y = E.Hs(b.x, 0, 3);
                  V e(b.x + mix(-1.3f, -.6f, u), y + .95f, mix(-5.3f, -4.3f, ez(u)));
                  e.y = max(e.y, E.Hs(e.x, e.z) + .5f);
                  c.look(e + shake(t * 1.8f, .05f), V(b.x + mix(-.95f, -.35f, u), y + .92f, 0), 31);
                },
                [](Eng &E, F t) {
                  E.m = STORM;
                  E.m.fogD = mix(26, 18, ss(BT(80), BT(86), t));
                  begin(E, t);
                  E.glow0(V(0, 0, 0), 18);
                  E.gl1 = 1.7f;
                  E.gl2 = 1.4f;
                  int ph = floorf(W15.phi(t));
                  drawPr(E, t, [&](const Pr &p, F ag) {
                    F dieAt = BT(80) + (p.idx + 9) * (6.2f / 17) + .2f;
                    F al = 1 - ss(dieAt, dieAt + .55f, t);
                    F fl = .75f + .25f * fsin(t * 11 + p.idx * 3) * fsin(t * 7.3f + p.idx);
                    return V(.28f + .30f * expf(-ag / 2), (.50f + .35f * expf(-ag * 1.5f)) * al * fl);
                  });
                  (void)ph;
                  PP p;
                  W15.pose(E, t, p, .05f);
                  p.lean = .36f + .05f * fsin(t * 1.7f);
                  p.headP = .30f;
                  p.wind = 1.f;
                  p.gust = .085f;
                  p.crouch = .06f + .02f * fsin(t * 2.3f);
                  p.hand[0] = V(.10f, 1.30f, .36f);
                  p.palm[0] = V(0, 0, -1);
                  p.hand[1] = V(-.02f, 1.10f, .24f);
                  p.palm[1] = V(0, 0, -1);
                  E.drawSky();
                  E.terrain();
                  trav(E, p, V(.055, .095, .16), 2.2f, .55f);
                  risers(E, t, 30, .9f, .18f, .30f, V(-5.5, 0, 0), [&](const Pr &p) {
                    F d = BT(80) + (p.idx + 9) * (6.2f / 17) + .2f;
                    return 1 - ss(d, d + .4f, t);
                  });
                  E.snow(17000, V(E.c.p.x, E.c.p.y + .2f, -1.2f), V(14, 6, 11), V(-11, -1.6, 1.2), 2.3f,
                         .0030f);
                }});
  // ---------------------------------------------------------------- S16 one spark left
  SH.push_back({"16 spark", BT(87), BT(91),
                [](Eng &E) {
                  dune.ox = 40;
                  dune.oz = 90;
                  E.mtnA = 0;
                  E.duneA = .25f;
                  Pr r;
                  r.x = 0;
                  r.z = 0;
                  r.ang = .35f;
                  r.sc = 1.12f;
                  r.dep = .085f;
                  r.tl = 0;
                  r.row = 0;
                  r.idx = 0;
                  PR.push_back(r);
                  r.x = .30f;
                  r.z = .74f;
                  r.idx = 1;
                  r.ang = .2f;
                  PR.push_back(r);
                  r.x = .02f;
                  r.z = 1.45f;
                  r.idx = 2;
                  PR.push_back(r);
                  E.initP(V(0, 0, .5f), 5);
                },
                [](Eng &E, F t, Cam &c) {
                  F u = (t - BT(87)) / 4.32f;
                  V g = gy(E, V());
                  c.look(g + V(mix(-.36f, -.20f, u), mix(.56f, .42f, ez(u)), mix(-.86f, -.60f, ez(u))) +
                             shake(t * 1.4f, .006f),
                         g + V(.03f, -.02f, .10f * (1 - u) + .01f), 34);
                },
                [](Eng &E, F t) {
                  F a = t - BT(87);
                  E.m = STORM;
                  E.m.fogD = 9;
                  F cy = ss(2.6f, 4.3f, a);
                  E.m.amb = E.m.amb * mix(.75f, .35f, cy);
                  E.m.moonC = E.m.moonC * (1 - .4f * cy);
                  begin(E, t);
                  E.focus = .90f;
                  E.aper = .0045f;
                  F fl = .55f + .30f * fsin(t * 9.1f) * fsin(t * 5.3f) + .15f * fsin(t * 17);
                  F I = (.42f * (1 - ss(.4f, 2.0f, a)) + .075f) * fl +
                        .16f * ss(2.4f, 3.6f, a) * (.8f + .2f * fl) + .75f * ss(3.95f, 4.32f, a);
                  E.glow0(V(0, 0, .5f), 5);
                  E.gl1 = 1.2f;
                  E.gl2 = 1.0f;
                  for (auto &p : PR) E.setP(p, mix(1, .62f, ss(0, 3.5f, a)) * (p.idx ? .9f : 1));
                  V sp = V(.035f, 0, .045f);
                  E.gsp(E.gA, sp.x, sp.z, .022f, ember(.55f + .4f * cy) * (I * 2.2f));
                  E.gsp(E.gA, sp.x, sp.z, .060f, ember(.40f + .3f * cy) * (I * .60f));
                  E.gsp(E.gB, sp.x, sp.z, .15f, ember(.35f + .3f * cy) * (I * .09f));
                  E.drawSky();
                  E.terrain();
                  E.dof();
                  V o = sp;
                  o.y = E.Hh(sp.x, sp.z) + .008f;
                  E.mote(o, V(), .0062f, ember(.70f + .4f * cy) * (5.f * min(I * 2.2f, 1.6f)), 1.0f);
                  E.mote(o, V(), .018f, ember(.5f) * (.5f * min(I * 2.f, 1.5f)), 1.0f);
                  Rng q(8);
                  for (int i = 0; i < 60; i++) {
                    F s = q.u(), r1 = q.u(), r2 = q.u(), r3 = q.u();
                    F u = fr(a * (.35f + .5f * s) + r1);
                    V p = o + V(-.35f * u * u * (1 - cy * .8f) + (r2 - .5f) * .03f * u, .16f * u * (.4f + r3),
                                (r3 - .5f) * .05f * u);
                    E.mote(p, V(-.3f * (1 - cy), .1f, 0), .0013f,
                           ember(.8f - .4f * u) *
                               (1.2f * (1 - u) * min(I * 2.f, 1.f) * (s > .4f + .4f * (1 - cy) ? 1 : 0)),
                           .6f);
                  }
                  E.snow(7000, g_(E) + V(0, .2f, 0), V(3.4, 1.5, 3.4), V(mix(-7.f, -1.2f, cy), -.5, .8),
                         mix(2.0f, 1.4f, cy), .0017f);
                }});
  // ---------------------------------------------------------------- S17 the light runs to her
  static Walk W17;
  W17.path = [](F s) { return V(1.5f * sinf(s * .22f) + .5f * sinf(s * .5f), 0, s); };
  static auto wave = [](F t) {
    F a = (t - BT(91)) / (BT(96) - BT(91));
    return 34.0f * powf(cl(a), 1.75f) * .97f + .2f;
  };
  SH.push_back(
      {"17 chain", BT(91), BT(96),
       [](Eng &E) {
         dune.ox = 300;
         dune.oz = 20;
         E.duneA = .7f;
         E.mtnA = 1.2f;
         W17.L = .62f;
         W17.s0 = 0;
         W17.tb = 0;
         W17.per = .0001f;
         W17.prints(PR, 0, 55, 1.15f, .10f, 0);
         for (auto &p : PR) p.tl = -1;
         E.initP(V(0, 0, 17), 40);
       },
       [](Eng &E, F t, Cam &c) {
         F s = wave(t) - 1.0f;
         s = max(s * .93f - .6f, -.9f);
         V p = W17.path(s), q = W17.path(s + 3.2f);
         V e = V(p.x + .16f, E.Hs(p.x, p.z, 1.5f) + .42f, p.z);
         F fin = ss(BT(94.6f), BT(96), t);
         e.y += .35f * fin;
         V at = gy(E, q, .10f);
         V h = gy(E, W17.path(35.5f), .75f);
         c.look(e + shake(t * 1.5f, .012f), mix(at, h, fin * .85f), mix(46, 40, fin), -.06f * sinf(s * .22f));
       },
       [](Eng &E, F t) {
         F a = t - BT(91);
         F k = ss(0, 4.2f, a);
         E.m = mix(STORM, NIGHT2, k);
         E.m.fogD = mix(12, 600, k * k);
         begin(E, t * 1.4f, .5f * k);
         auMix(E, .05f);
         F wv = wave(t);
         E.focus = 2.4f;
         E.aper = .008f;
         E.glow0(V(0, 0, 17), 40);
         E.gl1 = 1.2f;
         E.gl2 = 1.4f;
         for (auto &p : PR) {
           E.setP(p, 1);
           F d = wv - p.idx * W17.L;
           if (d < 0) continue;
           F I = .72f * ss(0, .25f, d) + 1.6f * expf(-d * 1.3f) * ss(0, .15f, d);
           E.gprint(p, ember(.42f + .45f * expf(-d * .6f)) * I);
         }
         PP p;
         V r = gy(E, W17.path(35.4f), -.03f);
         p.root = r;
         p.ang = 0;
         p.foot[0] = r + V(.10f, 0, .10f);
         p.foot[1] = r + V(-.10f, 0, -.12f);
         p.t = t;
         p.wind = mix(.8f, .3f, k);
         p.crouch = .13f;
         p.lean = .30f;
         p.headP = .42f;
         p.hand[0] = V(-.02f, 1.10f, .24f);
         p.hand[1] = V(.02f, 1.04f, .25f);
         E.gsp(E.gB, r.x, r.z, .26f, V(-.006, -.018, -.040));
         E.gsp(E.gB, r.x, r.z, .6f, V(-.002, -.006, -.014));
         {
           V l = W17.path(min(wv, 33.6f));
           E.L.push_back({V(l.x, E.H0(l.x, l.z) + .35f, l.z), V(1, .45, .13) * (.10f * ss(0, .5f, a)), .35f});
         }
         E.drawSky();
         E.terrain();
         trav(E, p, rimN, 2.2f, .5f);
         E.dof();
         for (auto &p : PR) {
           F d = wv - p.idx * W17.L;
           if (d < 0 || d > 7) continue;
           F y0 = E.H0(p.x, p.z);
           for (int i = 0; i < 150 / (SC > 1 ? 2 : 1); i++) {
             uint32_t h = hu(p.idx * 311u + i * 77u);
             F r1 = h1(h), r2 = h1(h + 1), r3 = h1(h + 2);
             F u = d * (.22f + .35f * r1);
             if (u > 1) continue;
             V o(p.x + (r1 - .5f) * .2f + (r2 - .5f) * .3f * u, y0 + .75f * r3 * eo(u),
                 p.z + (r3 - .5f) * .2f + .9f * u * r2);
             o += drift(o * 2.f, t + r1) * (.10f * u);
             F nz = ss(1.0f, 2.4f, dot(o - E.c.p, E.c.f));
             if (nz > 0)
               E.mote(o, V(0, .4f, 1.2f), .0020f * (.5f + r2), ember(.85f - .4f * u) * (.60f * (1 - u) * nz),
                      .6f);
           }
         }
         E.snow(6000, V(E.c.p.x, E.c.p.y + .5f, E.c.p.z + 3), V(9, 4, 9), V(mix(-7.f, -.5f, k), -.6f, 0),
                mix(1.8f, 1.1f, k), .0022f);
       }});
}
