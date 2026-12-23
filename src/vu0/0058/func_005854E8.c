#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef struct { s32 a, b; } State;
typedef struct { u8 pad[0xE0]; Vec dir; } Body;
typedef struct { u8 pad[0x40]; s32 value; } Inner;
typedef struct { u8 pad[0x140]; Inner *inner; } Result;
typedef struct {
    u8 pad[0x20];
    Body *body;
    u8 pad24[8];
    u8 *list;
    State state;
    u8 pad38[0x20];
    s32 frames;
} Action;

extern s32 func_00351630(void *);
extern void func_003452F8(Body *, Vec, void *, f32, f32);
extern f32 func_0057F64C(f32);
extern s32 func_00350FA8(void *, void *);
extern void *func_00344DA0(void *);
extern Result *func_0031AF8C(void *, void *, s32, f32);
extern s32 func_00351218(Action *);
extern const State D_0070A548;
extern char D_0070A550[];
extern f32 D_00635484;

/* matching device: VU constant register */
register Vec unit asm("vf0");
s32 func_005854E8(Action *self)
{
    u8 buf[0x30];
    Body *body = self->body;
    int n = func_00351630(self->list + 0x60) + 2;
    Vec dir;
    dir = __builtin_mips5900_vsub(15, unit, unit, dir);
    dir = __builtin_mips5900_vsub(15, dir, body->dir, dir);
    func_003452F8(body, dir, func_0057F64C, n * 6.0f, 0.2f);
    func_00350FA8(buf, D_0070A550);
    Result *result = func_0031AF8C(func_00344DA0(body), buf, 0, 1.0f);
    result->inner->value = 1;
    self->state = D_0070A548;
    self->frames = (s32)(D_00635484 * 34.499996f * 0.016666666f);
    return func_00351218(self);
}
