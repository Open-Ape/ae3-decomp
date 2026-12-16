#include "common.h"

struct Matrix_00277E6C {
    s128 r[4];
    Matrix_00277E6C(void *, const void *);
};

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
/* matching device: VU constant vector */
register v4sf vz asm("vf0");

struct Name {
    s128 q[2];
    Name(const char *) throw();
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};

struct Self {
    u8 pad0[0x121];
    bool b121;
    u8 pad122[0xEE];
    s128 q210;
    v4sf v220, v230;
    u8 pad240[0x100];
    v4sf v340;
    u8 pad350[0x3A4];
    s32 flags;
    u8 pad6F8[8];
    s32 s700;
    u8 pad704[0x18];
    f32 timer;
    u8 pad720[0xC];
    f32 duration, f730, weight;
    f32 f738;
    u8 pad73C[4];
    void (*next)(Self *);
    u8 pad744[12];
    f32 scale;
};

extern "C" {
extern Name D_006FF2D0, D_006FF2F0, D_006FF310, D_006FF330, D_006FF350;
extern f32 D_00635488;
void func_002BD3D8(Name, s32);
void func_002E1604(Self *);
f32 func_0054F6A4(Self *, Name, f32, f32) throw();
void func_00441F40(void *);
Matrix_00277E6C func_00277E6C(void *, const Name &);
}

static inline f32 Dot(v4sf a, v4sf b)
{
    v4sf d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 x;
    /* matching device: read the low word of the vector. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(d));
    return x;
}

static inline f32 GetY(s128 v)
{
    v4si r = __builtin_mips5900_prot3w((v4si)v);
    f32 x;
    /* matching device: read the low word of the vector. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(r));
    return x;
}

static inline v4sf UnitZ()
{
    v4sf v = __builtin_mips5900_vsub(11, vz, vz, v);
    return __builtin_mips5900_vaddbc(4, vz, vz, 8, v);
}

extern "C" void func_002E13EC(Self *self)
{
    if (self->timer == 0) {
        s128 m[4];
        func_00441F40(m);
        self->b121 = false;
        Matrix_00277E6C tmp = func_00277E6C(self, Name(D_006FF2D0));
        m[0] = tmp.r[0];
        m[1] = tmp.r[1];
        m[2] = tmp.r[2];
        m[3] = tmp.r[3];
        self->duration = func_0054F6A4(self, D_006FF2F0, 0, 0);
        self->q210 = (s128)__builtin_mips5900_vadd(15, (v4sf)m[3], __builtin_mips5900_vmulf(15, self->v340, 4.0f, self->v340), (v4sf)m[3]);
    }
    self->timer += D_00635488;
    self->flags |= 0x4121;
    if (self->timer > D_00635488) {
        s128 m[4];
        func_00441F40(m);
        Matrix_00277E6C tmp = func_00277E6C(self, Name(D_006FF310));
        m[0] = tmp.r[0];
        m[1] = tmp.r[1];
        m[2] = tmp.r[2];
        m[3] = tmp.r[3];
        if (GetY(m[3]) - self->f738 < 1.0f) {
            self->timer = 0;
            self->flags |= 0x10;
            self->next = func_002E1604;
            if (Dot(self->v340, UnitZ()) > 0.1f)
                func_002BD3D8(D_006FF330, 0);
            else
                func_002BD3D8(D_006FF350, 1);
        }
    }

    /* matching device: reserve the unused quadword slots in the local frame. */
    u128 reserved[3];
}
