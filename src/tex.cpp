#include "core.h"
Tex dune, det, mtn;
F NT[256][256];
void mkNT() {
  for (int j = 0; j < 256; j++)
    for (int i = 0; i < 256; i++) NT[j][i] = h2(i, j, 77);
}
static F pn(F x, F y, int per, int seed) {
  int i = floorf(x), j = floorf(y);
  F a = x - i, b = y - j;
  auto g = [&](int I, int J, F dx, F dy) {
    I = ((I % per) + per) % per;
    J = ((J % per) + per) % per;
    F t = TAU * h2(I, J, seed);
    return cosf(t) * dx + sinf(t) * dy;
  };
  F u = a * a * a * (a * (a * 6 - 15) + 10), v = b * b * b * (b * (b * 6 - 15) + 10);
  return mix(mix(g(i, j, a, b), g(i + 1, j, a - 1, b), u),
             mix(g(i, j + 1, a, b - 1), g(i + 1, j + 1, a - 1, b - 1), u), v) *
         1.5f;
}
void loadTex() {
  mkNT();
  dune.alloc(2048, 640);
  det.alloc(2048, 14);
  mtn.alloc(2048, 5200);
  FILE *f = fopen("tex.bin", "rb");
  if (f) {
    for (Tex *t : {&dune, &det, &mtn})
      if (!fread(t->d.data(), sizeof(T4), t->d.size(), f)) exit(3);
    fclose(f);
    return;
  }
  for (int j = 0; j < 2048; j++)
    for (int i = 0; i < 2048; i++) {
      F x = i / 2048.f, y = j / 2048.f;
      int k = j * 2048 + i;
      F w = pn(x * 24, y * 24, 24, 3);
      F h = 5.0f * pn(x * 5, y * 5, 5, 1) + 2.2f * pn(x * 13, y * 13, 13, 2) + .75f * w;
      F r = pn(x * 60 + w * .8f, y * 34, 1 << 20, 4);
      h += .14f * (1 - 2 * sqrtf(r * r + .02f)) + .10f * pn(x * 160, y * 160, 160, 5);
      dune.d[k].h = h;
      F q = pn(x * 7, y * 7, 7, 9);
      F r1 = pn(x * 9 + q * .35f, y * 30, 1 << 20, 11), r2 = pn(x * 22, y * 64, 1 << 20, 12);
      F e = ss(-.5f, .8f, r1);
      det.d[k].h = .030f * e * e + .010f * r2 + .0035f * pn(x * 150, y * 230, 1 << 20, 13) +
                   .0016f * pn(x * 420, y * 420, 420, 14);
      F wx = .05f * pn(x * 6, y * 6, 6, 31), wy = .05f * pn(x * 6, y * 6, 6, 32);
      F big = .5f + .62f * pn((x + wx) * 5, (y + wy) * 5, 5, 33) +
              .24f * pn((x + wx) * 11, (y + wy) * 11, 11, 34);
      big = max(big, 0.f);
      big = big * big * (3 - 2 * min(big, 1.f));
      F a = 0, amp = .5f, fq = 18;
      for (int o = 0; o < 6; o++) {
        F n = pn((x + wx) * fq, (y + wy) * fq, (int)fq, 40 + o);
        n = 1 - sqrtf(n * n + .012f) * 1.3f;
        a += n * amp;
        amp *= .5f;
        fq *= 2;
      }
      mtn.d[k].h = big * (300 + 130 * (a - .5f));
    }
  for (Tex *t : {&dune, &det}) {
    int n = t->n, b = 160;
    auto c = t->d;
    for (int j = 0; j < n; j++)
      for (int i = 0; i < b; i++)
        t->d[j * n + i].h = mix(c[j * n + (n - 1 - i)].h, c[j * n + i].h, ss(0, 1, i / (F)b));
    c = t->d;
    for (int j = 0; j < b; j++)
      for (int i = 0; i < n; i++)
        t->d[j * n + i].h = mix(c[(n - 1 - j) * n + i].h, c[j * n + i].h, ss(0, 1, j / (F)b));
  }
  for (Tex *t : {&dune, &det, &mtn}) t->grad();
  f = fopen("tex.bin", "wb");
  for (Tex *t : {&dune, &det, &mtn}) fwrite(t->d.data(), sizeof(T4), t->d.size(), f);
  fclose(f);
}
