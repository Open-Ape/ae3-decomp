#include "common.h"

/* Inferred from the state and timer tests common to these handlers. */
struct Handle { u8 pad[0x114]; f32 rate; };
struct Object {
    u8 pad[0x58];
    s32 state;
    u8 gap[4];
    s32 step;
    u8 gap64[8];
    f32 timer;
    u8 gap70[8];
    u8 disabled;
    u8 gap79[0x67];
    Handle *handle;
    u8 gapE4[12];
    s128 pos;
    u8 gap100[0x40];
    Handle *other;
    u8 gap144[0x41C];
    u8 first[0x260], second[0x200], third[4];
};

extern "C" {
extern const char D_006B8420[];
bool func_00108AB8();
void func_001043E8(Object *, s32, u8);
void func_00104470(Object *, s32);
void func_0010EFE0(Handle *, const char *);
void func_0010CD9C(void *);
void func_0010CD14(void *);
void func_0010CD64(void *, f32);
void func_00168838(f32, f32);
void func_00108A08(f32);
void func_0026CDE0(f32);
void func_00105618();
void func_0010BCD0();
void func_0026CE64(f32);
void func_0010BC58();
void func_00105634();

void func_0044B894(Object *p)
{
    s32 step = -1;
    if (!p->disabled && !(p->timer > 0.0f))
        step = p->step;
    switch (step) {
    case 0:
        if (!func_00108AB8()) {
            func_001043E8(p, 0, 1);
            return;
        }
        func_00104470(p, 1);
        p->handle->rate = 0.08f;
        func_0010EFE0(p->handle, D_006B8420);
        func_0010EFE0(p->other, D_006B8420);
        func_0010CD9C(p->third);
        func_0010CD14(p->first);
        func_0010CD64(p->second, 4.0f);
        func_00168838(2.0f, 0.4f);
        func_00108A08(0.2f);
        func_0026CDE0(1.3f);
        func_00105618();
        func_0010BCD0();
        p->timer = 1.5f;
        break;
    case 1:
        func_0026CE64(0.5f);
        func_0010BC58();
        func_00104470(p, 1);
        func_00105634();
        break;
    case 2:
        break;
    }
}
}
