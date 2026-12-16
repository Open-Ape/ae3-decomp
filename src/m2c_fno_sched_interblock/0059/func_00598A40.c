/* matching device: -Os -G0 -fno-sched-interblock for instruction scheduling and register allocation. */
#include "common.h"

typedef struct { void *labels[4]; } Names;
typedef struct {
    u8 pad[0x20];
    char *body;
    u8 pad24[0x148];
    int current;
    u8 pad170[12];
    f32 speed, direction;
    u8 pad184[8];
    int timer;
} Action;
typedef struct { u8 pad[0x34]; f32 value; } Inner;
typedef struct { u8 pad[0x148]; Inner *inner; } Part;
typedef struct { u8 pad[8]; Part *part; } Body;
extern const Names D_0070E448;
s32 func_00350FA8(void *, void *);
void *func_00344DA0(void *);
void *func_00344D90(void *);
void *func_0031AF8C(void *, void *, int, f32);

void func_00598A40(Action *p)
{
    Names names = D_0070E448;
    void *body = p->body;
    int i = 1;
    int mode = 4;
    if (!(p->direction <= 0.0f))
        i = 0;
    if (p->timer <= 0) {
        if (i < 2) {
            i += 2;
            mode = 18;
        }
    } else if (i >= 2) {
        i -= 2;
        mode = 30;
    }
    if (p->current != i) {
        u8 buf[0x30];
        p->current = i;
        func_00350FA8(buf, names.labels[i]);
        func_0031AF8C(func_00344DA0(body), buf, mode, 1.0f);
    }
    /* matching device: keep both absolute values in the same FP register */
    f32 speed = p->speed;
    __asm__("abs.s %0,%0" : "+f"(speed));
    speed /= 13.9626322f;
    /* matching device: use the same in-place operation on the quotient. */
    __asm__("abs.s %0,%0" : "+f"(speed));
    ((Body *)func_00344D90(body))->part->inner->value = speed;
}
