#include "common.h"
#include "m2c_macros.h"
s32 func_00343800(void *);
u16 func_00348488(void *);
void func_0034869C(void *, f32);
void func_00348760(void *);
void func_00349A38(void *);
void func_00349C1C(void *, void *, s128, s32);
void func_00349CB8(s32, s32);
void func_00349D04(void *, s32, f32);
int func_00350988(void);
extern s32 D_00711D20;

/* matching device: -fno-cse-skip-blocks preserves the conditional constant loads. */

/* matching device: max.s */
static inline f32 EE_fmaxx(f32 a, f32 b) { f32 r; __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
/* matching device: min.s */
static inline f32 EE_fminn(f32 a, f32 b) { f32 r; __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
void func_00348054(void *self) {
    f32 increased;
    f32 decreased;
    f32 threshold;
    f32 step;
    void *owner;

    func_00349A38(self);
    func_00348488(self);
    s32 mode = func_00350988();
    threshold = 40.0f;
    if (mode != 3) {
        threshold = 70.0f;
    }
    owner = M2C_FIELD(self, void **, 0);
    if (threshold <= M2C_FIELD(owner, f32 *, 0x330)) {
        if (M2C_FIELD(self, f32 *, 0x18) <= 0.0f) {
            func_00349C1C(self, &D_00711D20, M2C_FIELD(owner, s128 *, 0x540), 1);
        }
        increased = EE_fminn((f32) (M2C_FIELD(self, f32 *, 0x18) + 0.05f), 1.0f);
        M2C_FIELD(self, f32 *, 0x18) = increased;
        func_00349D04(self, 0, increased);
        func_0034869C(self, 0.02f);
    } else if (M2C_FIELD(self, f32 *, 0x18) > 0.0f) {
        s32 state = func_00343800(owner);
        step = 0.01f;

        if (state == 0) {
            step = 0.3f;
        }
        decreased = EE_fmaxx((f32) (M2C_FIELD(self, f32 *, 0x18) - step), 0.0f);
        M2C_FIELD(self, f32 *, 0x18) = decreased;
        func_00349D04(self, 0, decreased);
        if (M2C_FIELD(self, f32 *, 0x18) <= 0.0f) {
            func_00349CB8((s32)self, 1);
        }
    }
    func_00348760(self);
}
