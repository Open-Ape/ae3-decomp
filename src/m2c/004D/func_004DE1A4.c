#include "common.h"

/* Inferred from the countdown, completion value and cleanup calls. */
typedef struct {
    u8 pad[0x64];
    s32 state;
    s32 result, count;
    u8 active;
    u8 pad71[3];
    f32 timer;
} Object;

void func_0015A7C0(void *);
void func_0015A830(void *);
void func_0015A8A0(void *);
void func_0015A910(void *);
void func_0015A980(void *);
void func_0015A9F0(void *);
u8 func_00207F84(void);
void func_00208A4C(f32 *);
s32 func_00252DE4(void **);
void **func_00252E1C(void);
void func_002EB250(void);
s32 func_0035E3C8(void);
s32 func_0036900C(void **);
s32 func_0036A578(void **);
void func_004DE2B4(s32);
extern void **D_006981D0, **D_006981D8;

s32 func_004DE1A4(Object *self)
{
    s32 result;
    func_00208A4C(&self->timer);
    if (self->result) {
        s32 done;
        if (func_00207F84() && func_0035E3C8() > 0) {
            done = 0;
            func_002EB250();
        } else {
            done = 0;
            if (func_00252DE4(func_00252E1C()) && func_0036A578(D_006981D8) &&
                func_0036900C(D_006981D0) && --self->count < 0) {
                done = 1;
            }
        }
        result = 0;
        if ((u8)done)
            result = self->result;
    } else {
        if (self->active) {
            func_004DE2B4((s32)self);
            self->active = 0;
        }
        void *state = &self->state;
        func_0015A7C0(state);
        func_0015A8A0(state);
        func_0015A910(state);
        func_0015A980(state);
        func_0015A9F0(state);
        func_0015A830(state);
        result = 0;
    }
    return result;
}
