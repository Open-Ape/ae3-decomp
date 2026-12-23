#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 lo, hi; } Name;

void *_Znwj(u32);
s128 func_00108830(void);
s128 func_0010FC30(s32, s32);
void func_0020B498(void *, const Name *);
void func_0020B8F0(s32);
Name Octaword_fromText(const char *);
s128 func_0044BD3C(f32, f32, f32, f32);
void func_00452AB8(void *);
void func_00452B40(void *, s32, s32);

extern char D_006A3C48;
extern char D_006A3CF0;
extern char D_006BA4A8;
extern char D_006BA4B0;
extern char D_006BA500;
extern char D_006BA508;
extern char D_006BA510;

void func_00110334(void)
{
    Name name;
    s128 first;
    s128 second;
    void *owner;
    void *left;
    void *right;
    void *last;

    owner = _Znwj(0xA0);
    name = Octaword_fromText(&D_006BA500);
    func_0020B498(owner, &name);
    M2C_FIELD(owner, char **, 0) = &D_006A3CF0;
    first = func_0010FC30((s32)&D_006BA500, (s32)&D_006BA4A8);
    second = func_0010FC30((s32)&D_006BA500, (s32)&D_006BA4B0);
    M2C_FIELD(owner, s128 *, 0x30) = first;
    M2C_FIELD(owner, s128 *, 0x40) = second;
    func_0020B8F0((s32)owner);

    left = _Znwj(0x130);
    func_00452B40(left, (s32)&D_006BA508, 2);
    M2C_FIELD(left, char **, 0) = &D_006A3C48;
    M2C_FIELD(left, s128 *, 0x120) = func_0044BD3C(0.0f, 0.0f, 0.0f, 0.0f);
    M2C_FIELD(left, s128 *, 0x110) = func_00108830();
    func_0020B8F0((s32)left);

    right = _Znwj(0x130);
    func_00452B40(right, (s32)&D_006BA510, 2);
    M2C_FIELD(right, char **, 0) = &D_006A3C48;
    M2C_FIELD(right, s128 *, 0x120) = func_0044BD3C(0.0f, 0.0f, 0.0f, 0.0f);
    M2C_FIELD(right, s128 *, 0x110) = func_00108830();
    func_0020B8F0((s32)right);

    last = _Znwj(0xF0);
    func_00452AB8(last);
    func_0020B8F0((s32)last);
}
