#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long v2di __attribute__((vector_size(16)));

/* matching device: move the low lane to a float with one shift. */
static inline f32 Low(v4si v) {
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

/* matching device: pack float pairs by their low words. */
static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w) {
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

struct Vec {
    v4si v;
    f32 X() const { return Low(v); }
    f32 Y() const { return Low(__builtin_mips5900_prot3w(v)); }
    f32 Z() const { return Low((v4si)__builtin_mips5900_pcpyud((v2di)v, (v2di)(u128)0)); }
};

struct Quat {
    v4si v;
    Quat(f32 x, f32 y, f32 z, f32 w) { v = Vec4(x, y, z, w); }
    Quat(const Quat &o) { v = o.v; }
};

struct Matrix {
    Vec row[4];
    Vec at(s32 i) const { return row[i]; }
};

inline bool Less(f32 a, f32 b) { return a < b; }

/* Convert the rotation part of a matrix to a quaternion. */
extern "C" Quat Quaternion_fromMatrix(const Matrix &m) {
    f32 x = 0.0f, y = 0.0f, z = 0.0f, w = 0.0f;
    f32 trace = m.at(0).X() + m.at(1).Y() + m.at(2).Z();
    f32 s;
    if (trace > 0.0f) {
        s = __builtin_sqrtf(trace + 1.0f);
        w = s * 0.5f;
        s = 0.5f / s;
        x = (m.at(1).Z() - m.at(2).Y()) * s;
        y = (m.at(2).X() - m.at(0).Z()) * s;
        z = (m.at(0).Y() - m.at(1).X()) * s;
    } else {
        /* Find the largest diagonal element. */
        s32 i;
        if (Less(m.at(0).X(), m.at(1).Y())) {
            i = 1;
            if (Less(m.at(1).Y(), m.at(2).Z()))
                i = 2;
        } else {
            bool less = Less(m.at(0).X(), m.at(2).Z());
            /* matching device: keep the byte test of the comparison result. */
            __asm__("" : "+r"(less));
            i = less ? 2 : 0;
        }
        switch (i) {
        case 0:
            s = __builtin_sqrtf(m.at(0).X() - (m.at(1).Y() + m.at(2).Z()) + 1.0f);
            x = s * 0.5f;
            s = 0.5f / s;
            y = (m.at(1).X() + m.at(0).Y()) * s;
            z = (m.at(0).Z() + m.at(2).X()) * s;
            w = (m.at(1).Z() - m.at(2).Y()) * s;
            break;
        case 1:
            s = __builtin_sqrtf(m.at(1).Y() - (m.at(2).Z() + m.at(0).X()) + 1.0f);
            y = s * 0.5f;
            s = 0.5f / s;
            z = (m.at(2).Y() + m.at(1).Z()) * s;
            x = (m.at(1).X() + m.at(0).Y()) * s;
            w = (m.at(2).X() - m.at(0).Z()) * s;
            break;
        case 2:
            s = __builtin_sqrtf(m.at(2).Z() - (m.at(0).X() + m.at(1).Y()) + 1.0f);
            z = s * 0.5f;
            s = 0.5f / s;
            x = (m.at(0).Z() + m.at(2).X()) * s;
            y = (m.at(2).Y() + m.at(1).Z()) * s;
            w = (m.at(0).Y() - m.at(1).X()) * s;
            break;
        }
    }
    return Quat(x, y, z, w);
}
