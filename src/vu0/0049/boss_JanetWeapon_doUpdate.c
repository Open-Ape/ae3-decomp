/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for the vector addition. */
#include "common.h"
#include "m2c_macros.h"

void func_00103DD8(void *);
void func_0010CD14(void *);
void Entity_kill(void *);

/* Name size inferred from the paired quadword loads. */
typedef struct { s128 a, b; } Name;
Name Octaword_fromText(const char *);
s128 func_0036F83C(s32);
s32 func_0036F954(s32, f32);
s32 MessagePipe_send(s32, Name *);
s32 func_00497B20(s32, Name *, s128);
extern u8 D_0063189C;
extern s128 D_006C3F30;
extern const Name D_006C3F40;
extern s128 D_006C3F60;
extern char D_006C3F70[];

typedef float v4sf __attribute__((vector_size(16)));
/* matching device: pack the low lanes without converting to 128-bit arithmetic. */
#define EE_ppacw(a, b) ({ s128 xy; __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(a), "r"(b)); xy; })
/* matching device: use a full VU add with a defined merge operand. */
static inline s128 add(s128 a, s128 b)
{
    return (s128)__builtin_mips5900_vadd(15, (v4sf)a, (v4sf)b, (v4sf)a);
}

void boss_JanetWeapon_doUpdate(void *self) {
    Name names[2];
    s128 position;
    s32 track;
    s32 first;
    s32 second;
    s32 complete;
    void **object;
    void **other;

    s128 *dest = self + 0x130;
    track = (s32)self + 0x1A0;

    func_0036F954(track, M2C_FIELD(self, f32 *, 0x150) * M2C_FIELD(self, f32 *, 0x120));
    u32 enabled = M2C_FIELD(self, u32 *, 0x248) & 1;
    /* matching device: limit reordering at this point. */
    __asm__("" : "+r"(enabled));
    if ((u8)enabled) {
        position = M2C_FIELD(self, s128 *, 0x220);
    } else {
        position = func_0036F83C(track);
    }
    complete = 1;
    *dest = position;
    M2C_FIELD(self, f32 *, 0x154) += M2C_FIELD(self, f32 *, 0x158) * M2C_FIELD(self, f32 *, 0x120);
    if (!(M2C_FIELD(self, f32 *, 0x244) >= 1.0f)) {
        complete = 0;
    }
    if ((complete & 0xFF) && (M2C_FIELD(self, f32 *, 0x150) != 0.0f)) {
        M2C_FIELD(self, f32 *, 0x150) = 0.0f;
        M2C_FIELD(self, f32 *, 0x158) = 0.0f;
        func_0010CD14(self + 0x390);
        func_0010CD14(self + 0x2B0);
    }
    object = M2C_FIELD(self, void ***, 0x160);
    if (object != NULL) {
        first = M2C_FIELD(*object, s32 (**)(void **, s128), 8)(object, D_006C3F30);
        if (first != 0) {
            /* matching device: keep the zero pair in t5 when packing the Y offset. */
            register s128 pair0 asm("t5") = EE_ppacw(0, 0);
            s128 pair1 = EE_ppacw(8.0f, 0);
            s128 hi = D_006C3F40.b;
            s128 lo = D_006C3F40.a;
            /* matching device: let the high half of the name reach the stack first. */
            asm("sq %1,%0" : "=m"(names[0].a) : "r"(lo));
            names[0].b = hi;
            s128 offset = EE_ppacw(pair0, pair1);
            func_00497B20(first, &names[0], add(M2C_FIELD(self, s128 *, 0x180), offset));
        }
    }
    if (D_0063189C == 1) {
        other = M2C_FIELD(self, void ***, 0x160);
        if (other != NULL) {
            second = M2C_FIELD(*other, s32 (**)(void **, s128), 8)(other, D_006C3F60);
            if (second != 0) {
                names[1] = Octaword_fromText(D_006C3F70);
                MessagePipe_send(second, &names[1]);
            }
        }
        func_00103DD8(self);
        Entity_kill(self);
    }
}
