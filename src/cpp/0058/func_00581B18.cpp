#include "common.h"
#include "m2c_macros.h"

/* Layout inferred from the name constructor and the paired state stores. */
struct Params { f32 start, end, rate; };
struct Name { s128 key[2]; Params params; };
struct State { void *handler, *adjustment; };
struct Part { u8 pad[0x40]; s32 enabled; };
struct Node { u8 pad[0x140]; Part *part; };

extern "C" {
void func_0031AE0C(Params *, f32, f32, f32);
s32 func_00350F54(s32, s32, void *);
void *func_00344DA0(void *);
Node *func_0031AF8C(void *, Name *, s32, f32);
s32 func_00351218(void *);
s32 func_00323F70(void *);
void func_00165220(u16 *);
void func_00323938(void *, s32);
s32 func_0032338C(void);
void func_002464B0(void *, s32, f32, f32);
void Octaword_fromText(s128 *, const char *);
void *func_00165578(u16 *, s128 *, s128);
void *func_0016533C(u16 *);
void func_001653D0(u16 *);
void func_00168B04(f32, f32);
void func_00349B2C(void *, const char *);
s32 func_00350D00(s32, s32, s32);
void func_00255284(void *, s128 *, s32);
f32 func_0057F644(f32);
extern void *D_00649674;
extern const State D_00709E40, D_00709ED8;
extern const char D_00709EE0[], D_00709EF0[], D_00709F08[];
}

typedef f32 (*Curve)(f32);

extern "C" s32 func_00581B18(void *self)
{
    Name name;
    Params params;
    u16 handle[2];
    s128 key[2];
    char text[32];
    u8 *body = M2C_FIELD(self, u8 **, 0x20);
#ifndef VERSION_SCPS_15096
    s32 mode = func_00323F70(M2C_FIELD(body, void **, 4));
    if (M2C_FIELD(self, u8 *, 0x74) != mode) {
        f32 zero = 0.0f;
        M2C_FIELD(self, f32 *, 0x50) = zero;
        void *handler = D_00709E40.handler;
        void *adjustment = D_00709E40.adjustment;
        M2C_FIELD(self, s32 *, 0x34) = 2;
        M2C_FIELD(self, void **, 0x2C) = handler;
        M2C_FIELD(self, void **, 0x30) = adjustment;
        /* matching device: preserve the duration and the separate EE minimum. */
        register f32 duration asm("$f2") = 0.2f;
        register f32 start asm("$f3");
        __asm__("min.s %0,%2,%1" : "=f"(start), "+f"(duration) : "f"(zero));
        M2C_FIELD(self, f32 *, 0x50) = start;
        M2C_FIELD(self, f32 *, 0x60) = zero;
        M2C_FIELD(self, f32 *, 0x5C) = zero;
        /* matching device: store the duration after the clamped time. */
        __asm__("swc1 %1,%0" : "=m"(M2C_FIELD(self, f32 *, 0x54))
                : "f"(duration), "m"(M2C_FIELD(self, f32 *, 0x50)));
        M2C_FIELD(self, f32 *, 0x64) = -50.0f;
        M2C_FIELD(self, Curve *, 0x58) = func_0057F644;
        return func_00351218(self);
    } else
#endif
    {
#ifdef VERSION_SCPS_15096
        func_00165220((u16 *)((u8 *)self + 0x74));
#else
        func_00165220((u16 *)((u8 *)self + 0x76));
#endif
#ifdef VERSION_SCPS_15096
        u8 *position = body + 0x600;
#else
        /* matching device: retain the position address across the effect calls. */
        register u8 *position asm("s3") = body + 0x600;
        __asm__("" : "+r"(position));
#endif
        func_00323938(M2C_FIELD(M2C_FIELD(self, void **, 0x20), void **, 4), 0);
        func_0031AE0C(&params, 1.0f, 0.0f, 28.0f);
        func_00350F54((s32)&name, (s32)D_00709EE0, &params);
        Node *node = func_0031AF8C(func_00344DA0(body), &name, 0, 1.0f);
        node->part->enabled = 1;
        void *p = M2C_FIELD(M2C_FIELD(body, void **, 0x2E4), void **, 4);
        void *target = M2C_FIELD(p, void **, 8);
        func_002464B0(target, func_0032338C(), 1.0f, 1.0f);
        Octaword_fromText(key, D_00709EF0);
        func_00165578(handle, key, M2C_FIELD(body, s128 *, 0x600));
        M2C_FIELD(func_0016533C(handle), void **, 8) = position;
        void *effect = func_0016533C(handle);
        M2C_FIELD(effect, s32 *, 4) = 0;
        M2C_FIELD(effect, s32 *, 0) = 120;
        func_001653D0(handle);
        func_00168B04(0.4f, 0.8f);
        func_00349B2C(body + 0x3D0, D_00709F08);
        func_00350D00((s32)text, M2C_FIELD(self, s32 *, 0x38), 0);
        Octaword_fromText(key, text + 3);
        func_00255284(D_00649674, key, 1);
        M2C_FIELD(self, bool *, 0x70) = true;
        void *handler = D_00709ED8.handler;
        void *adjustment = D_00709ED8.adjustment;
        M2C_FIELD(self, void **, 0x2C) = handler;
        M2C_FIELD(self, void **, 0x30) = adjustment;
        return func_00351218(self);
    }
}
