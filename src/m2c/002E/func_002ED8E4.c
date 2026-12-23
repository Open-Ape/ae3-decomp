#include "common.h"

typedef struct { u128 a, b; } Name;
typedef struct {
    u8 pad[0x98];
    f32 duration;
    u8 tail[0xC0 - 0x9C];
} Entry;
typedef struct {
    u8 pad[0x238];
    s32 handle;
    s32 pad23C;
    f32 value;
    s32 pad244;
    f32 factor;
    s32 pad24C[2];
    f32 timer;
    u8 pad258[0x2A4 - 0x258];
    s32 index;
    u8 pad2A8[0x2D30 - 0x2A8];
    u8 active;
} Obj;

extern f32 D_00635488;
extern Entry D_006943B0[];
extern char D_00701C50[];
int func_00168A3C(void);
void func_002EC028(Obj *, Entry *);
s32 func_0025B1E0(void *);
void func_0025B2AC(void *);
void func_002EC93C(Obj *, s32);
void func_002ED3DC(Obj *, s32, void *);
void func_002EC0C0(Obj *);
void func_002EB964(Obj *);
void Octaword_fromText(Name *, const char *);
void func_0028FA34(s32, Name *, f32, f32);

static inline f32 maximum(f32 a, f32 b)
{
    f32 result;
    /* matching device: use the EE floating-point maximum instruction. */
    __asm__("max.s %0,%1,%2" : "=f"(result) : "f"(a), "f"(b));
    return result;
}

void func_002ED8E4(Obj *self, void *arg1)
{
    switch (func_0025B1E0(arg1)) {
    case 0:
        self->index = 0;
        if (self->value <= 0.0f) {
            func_002ED3DC(self, 8, arg1);
            func_002EB964(self);
            func_00168A3C();
            return;
        }
        self->factor = maximum(1.0f, 0.0f);
        func_002EC93C(self, 2);
        func_002EC028(self, &D_006943B0[self->index]);
        self->timer = 0.0f;
        /* matching device: keep self live between the timer store and the active flag test. */
        __asm__ volatile("" : : "r"(self));
        if (self->active) {
            Name n;
            Octaword_fromText(&n, D_00701C50);
            func_0028FA34(self->handle, &n, 1.0f, 1.0f);
        }
        func_0025B2AC(arg1);
        break;
    case 1:
        self->timer += D_00635488;
        if (D_006943B0[self->index].duration < self->timer) {
            func_002ED3DC(self, -1, arg1);
            func_002EC93C(self, 0);
        }
        break;
    }
    func_002EC0C0(self);
    func_002EB964(self);
}
