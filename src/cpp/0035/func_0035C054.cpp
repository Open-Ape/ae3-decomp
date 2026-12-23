#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

static inline s32 Eq128(const u128 &a, u128 b)
{
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    s32 r;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

struct Name {
    u128 a, b;
    bool IsZero() const { return Eq128(a, 0) && Eq128(b, 0); }
    bool IsValid() const { return !IsZero(); }
};

struct Obj {
    v4sf q30pad[3];
    v4sf q30;
};

struct Snd {
    s32 i0, i4, i8;
    u8 bC;
    u128 q10;
    u8 b20;
    s32 i24;
    Name n30;
    s32 pad50;
    u8 b54;
    s32 pad58;
    u8 b5C;
    s32 i60, i64, i68, i6C;
    u8 b70;
    s32 i74;
    u8 b78, b79;
    s32 i7C;
    u8 b80;
    s32 i84, i88;
    s32 pad8C, i90, pad94, pad98, pad9C;
    Name nA0;
    s32 iC0;
    u8 bC4;
};

extern "C" {
extern s32 D_00647A60;
s32 func_00403808(s32) throw();
s32 DIntr() throw();
s32 func_003C7D78(s32, s32) throw();
s32 EIntr() throw();
Obj *entities_find_0020B130(const Name *) throw();
void func_0035BF64(Snd *, v4sf) throw();
s32 func_00363AD8(u128) throw();
s32 func_003C72E8(s32, s32, s32, s32, s32, s32, s32) throw();
s32 func_003C7FD0(s32, s32) throw();
s32 func_00366C64(Name) throw();
s32 func_00366880(Name) throw();
s32 func_00366724(Name) throw();
void func_0035C378(Snd *, s32) throw();
void func_0035C4D0(Snd *, s32) throw();
void func_0035C5B0(Snd *) throw();
s32 func_0035BEDC(Snd *) throw();
void func_0035BF7C(Snd *) throw();
}


extern "C" void func_0035C054(Snd *p)
{
    p->i60++;
    p->i74++;
    if (p->bC == 0) {
        func_00403808(p->i68);
    }
    if (p->i88 == 0 && p->i60 >= 60) {
        p->i88 = 1;
    }
    if (p->bC == 1) {
        s32 s1 = p->i88;
        if (s1 == 1) {
            s32 intr = DIntr();
            if (p->b78) {
                func_003C7D78(p->i6C, p->b79);
            } else if (!p->b80 && p->i7C <= 0 && !p->b5C) {
                p->b80 = s1;
                p->i84 = 0;
                func_003C7D78(p->i6C, 0);
            }
            if (intr) {
                EIntr();
            }
        }
        if (p->nA0.IsValid() && D_00647A60 == p->iC0) {
            Obj *o = entities_find_0020B130(&p->nA0);
            if (o) {
                func_0035BF64(p, o->q30);
            }
        }
    }
    if (p->b80) {
        if (p->i7C > 0 || p->b5C) {
            s32 n = p->i24;
            if (p->b5C && n < 2) {
                n = 1;
            }
            p->i6C = func_003C72E8(1, p->i0, p->i4, p->i8, n, func_00363AD8(p->q10), 0x40);
            if (p->i6C == -1) {
                func_003C7FD0(1, 0);
            } else {
                p->b80 = 0;
            }
        }
        if (p->i7C <= 0 && func_00366C64(p->n30)) {
            goto stop;
        }
    }
    if (p->bC == 0) {
        func_0035C378(p, p->i64);
        if (!func_00403808(p->i68)) {
            goto stop;
        }
        if (p->b20 && p->i74 >= 2) {
            func_0035C4D0(p, 1);
        }
        if (p->bC4) {
            func_0035C4D0(p, 1);
            goto stop;
        }
    } else {
        if (p->b20 && p->i74 >= 2) {
            goto release;
        }
        if (!func_0035BEDC(p)) {
            goto stop;
        }
        func_0035BF7C(p);
        if (p->bC4) {
        release:
            func_003C7D78(p->i6C, p->b79);
            goto stop;
        }
    }
    if (!func_00366880(p->n30)) {
        if (!func_00366724(p->nA0)) {
            return;
        }
    }
    func_0035C4D0(p, 1);
    return;
stop:
    func_0035C5B0(p);
}
