#pragma once
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <algorithm>
#include <cstring>
#include <cstdint>
#include <functional>
#include <string>
// SC: preview divisor (2 = half size). WIDTH/HEIGHT: full output size.
#ifndef SC
#define SC 1
#endif
#ifndef WIDTH
#define WIDTH 1920
#define HEIGHT 1080
#endif
using std::function;
using std::max;
using std::min;
using std::vector;
typedef float F;
struct V {
  F x, y, z;
  V(F a = 0, F b = 0, F c = 0) : x(a), y(b), z(c) {}
};
inline V operator+(V a, V b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline V operator-(V a, V b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline V operator*(V a, F s) { return {a.x * s, a.y * s, a.z * s}; }
inline V operator*(V a, V b) { return {a.x * b.x, a.y * b.y, a.z * b.z}; }
inline V &operator+=(V &a, V b) {
  a = a + b;
  return a;
}
inline F dot(V a, V b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline F len(V a) { return sqrtf(dot(a, a)); }
inline V nrm(V a) { return a * (1.f / (len(a) + 1e-9f)); }
inline V cross(V a, V b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
inline F cl(F x, F a = 0, F b = 1) { return x < a ? a : (x > b ? b : x); }
inline F ss(F a, F b, F x) {
  x = cl((x - a) / (b - a));
  return x * x * (3 - 2 * x);
}
inline F mix(F a, F b, F t) { return a + (b - a) * t; }
inline V mix(V a, V b, F t) { return a + (b - a) * t; }
inline F fr(F x) { return x - floorf(x); }
const F PI = 3.14159265f, TAU = 6.2831853f;
inline F ez(F x) {
  x = cl(x);
  return x * x * x * (x * (x * 6 - 15) + 10);
}
inline F eo(F x) {
  x = 1 - cl(x);
  return 1 - x * x * x;
}
inline uint32_t hu(uint32_t x) {
  x ^= x >> 16;
  x *= 0x7feb352dU;
  x ^= x >> 15;
  x *= 0x846ca68bU;
  x ^= x >> 16;
  return x;
}
inline F h1(uint32_t a) { return hu(a) * (1.f / 4294967296.f); }
inline F h2(int a, int b, int c = 0) {
  return hu(hu(a * 374761393u + c * 974634777u) + b * 668265263u) * (1.f / 4294967296.f);
}
struct Rng {
  uint32_t s;
  Rng(uint32_t a) : s(hu(a + 1234567)) {}
  inline F u() {
    s = s * 1664525u + 1013904223u;
    return hu(s) * (1.f / 4294967296.f);
  }
  F n() { return sqrtf(-2 * logf(u() + 1e-9f)) * cosf(TAU * u()); }
};
inline F vn(F x) {
  int i = floorf(x);
  F f = x - i;
  f = f * f * (3 - 2 * f);
  return mix(h2(i, 7), h2(i + 1, 7), f);
}
inline F vn2(F x, F y) {
  int i = floorf(x), j = floorf(y);
  F a = x - i, b = y - j;
  a = a * a * (3 - 2 * a);
  b = b * b * (3 - 2 * b);
  return mix(mix(h2(i, j), h2(i + 1, j), a), mix(h2(i, j + 1), h2(i + 1, j + 1), a), b);
}
// 1-D noise morphing over time, table based (fast)
extern F NT[256][256];
void mkNT();
inline F nt(F x, F y) {
  int i = floorf(x), j = floorf(y);
  F a = x - i, b = y - j;
  a = a * a * (3 - 2 * a);
  b = b * b * (3 - 2 * b);
  const F *p = NT[j & 255], *q = NT[(j + 1) & 255];
  return mix(mix(p[i & 255], p[(i + 1) & 255], a), mix(q[i & 255], q[(i + 1) & 255], a), b);
}
inline F fsin(F x) {
  x = x * (1 / TAU);
  x -= floorf(x + .5f);
  x *= 2;
  F y = 4 * x * (1 - fabsf(x));
  return y * (.775f + .225f * fabsf(y));
}
inline V drift(V p, F t) {
  return V(fsin(p.y * 1.7f + t) + .5f * fsin(p.z * 3.1f - t * 1.3f + p.y * 2.f),
           fsin(p.x * 1.9f - t * .7f + 1) + .5f * fsin(p.z * 2.7f + p.x * 1.2f + t),
           fsin(p.x * 1.5f + p.y * 2.3f + t * .9f + 2) + .5f * fsin(p.y * 3.7f + t * 1.1f));
}
struct T4 {
  F h, gx, gz, q;
};
struct Tex {
  int n = 0;
  F size = 1, ox = 0, oz = 0;
  vector<T4> d;
  void alloc(int N, F S) {
    n = N;
    size = S;
    d.assign((size_t)N * N, T4{0, 0, 0, 0});
  }
  void grad() {
    F k = n / (2 * size);
    for (int j = 0; j < n; j++)
      for (int i = 0; i < n; i++) {
        d[j * n + i].gx = (d[j * n + (i + 1) % n].h - d[j * n + (i - 1 + n) % n].h) * k;
        d[j * n + i].gz = (d[((j + 1) % n) * n + i].h - d[((j - 1 + n) % n) * n + i].h) * k;
      }
  }
  inline void s(F x, F z, F &h, F &gx, F &gz) const {
    F fx = (x + ox) * n / size, fz = (z + oz) * n / size;
    int i = floorf(fx), j = floorf(fz);
    F u = fx - i, v = fz - j;
    int m = n - 1;
    i &= m;
    j &= m;
    int i1 = (i + 1) & m, j1 = (j + 1) & m;
    const T4 &a = d[j * n + i], &b = d[j * n + i1], &c = d[j1 * n + i], &e = d[j1 * n + i1];
    F A = (1 - u) * (1 - v), B = u * (1 - v), C = (1 - u) * v, E = u * v;
    h = a.h * A + b.h * B + c.h * C + e.h * E;
    gx = a.gx * A + b.gx * B + c.gx * C + e.gx * E;
    gz = a.gz * A + b.gz * B + c.gz * C + e.gz * E;
  }
  inline F hh(F x, F z) const {
    F fx = (x + ox) * n / size, fz = (z + oz) * n / size;
    int i = floorf(fx), j = floorf(fz);
    F u = fx - i, v = fz - j;
    int m = n - 1;
    i &= m;
    j &= m;
    int i1 = (i + 1) & m, j1 = (j + 1) & m;
    return (d[j * n + i].h * (1 - u) + d[j * n + i1].h * u) * (1 - v) +
           (d[j1 * n + i].h * (1 - u) + d[j1 * n + i1].h * u) * v;
  }
};
extern Tex dune, det, mtn;
void loadTex();
const int W = WIDTH / SC, H = HEIGHT / SC;
struct Cam {
  V p, f, r, u;
  F foc = 1000;
  void look(V pos, V at, F fov, F roll = 0) {
    p = pos;
    f = nrm(at - pos);
    r = nrm(cross(V(0, 1, 0), f));
    u = cross(f, r);
    if (roll != 0) {
      F c = cosf(roll), s = sinf(roll);
      V r2 = r * c + u * s;
      u = u * c - r * s;
      r = r2;
    }
    foc = (H / 2) / tanf(fov * .5f * PI / 180);
  }
  inline bool proj(V q, F &x, F &y, F &z) const {
    V d = q - p;
    z = dot(d, f);
    if (z < .05f) return false;
    F k = foc / z;
    x = W * .5f + dot(d, r) * k;
    y = H * .5f - dot(d, u) * k;
    return true;
  }
  inline V ray(F x, F y) const { return nrm(f + r * ((x - W * .5f) / foc) + u * ((H * .5f - y) / foc)); }
};
struct Light {
  V p, c;
  F r;
};
struct Prim {
  V a, b;
  F ra, rb;
  int m;
};
