#include "common.h"

void func_0010CD9C(void *);
void func_0010EFE0(u8 *, const char *);
void func_0010CD14(void **);
void func_0010CD64(void *, f32);
void func_001043E8(void *, s32, s32);
extern char D_006C3288[];

typedef struct {
    u8 pad[0x58];
    s32 mode;
    u8 pad5C[0x20];
    f32 rate;
    u8 pad80[0x60];
    u8 *handle;
    u8 padE4[0x63C];
    u8 first[0x460];
    void *second[0x43C];
    void *third[0x220];
    u8 last[0x184];
    f32 elapsed, base, duration;
} boss_Yellow;

void boss_Yellow_virtual_78(boss_Yellow *self)
{
    func_0010CD9C(self->first);
    if (self->mode == 12) {
        func_0010EFE0(self->handle, D_006C3288);
        func_0010CD14(self->third);
        func_0010CD14(self->second);
        func_0010CD64(self->last, 0.5f);
        self->rate = 0.6f;
    } else if (self->elapsed / self->duration < 0.0f && self->mode != 7) {
        func_001043E8(self, 12, 1);
    } else if (self->mode == 7) {
        func_001043E8(self, 10, 1);
        self->rate = 1.0f;
    } else if (self->mode == 10) {
        func_001043E8(self, 11, 1);
    } else {
        func_001043E8(self, 9, 1);
    }
}
