#include "m2c_ee_packed.h"
#include "m2c_macros.h"

void _ZdlPv(void *);
void *_Znwj(u32);
void func_00104470(void *, s32);
void boss_Blue2_create(void *);
void func_00105378(void *);
void func_00106094(s128, u8);
void boss_Util_MotionCamera_construct(void *, void *, s32, const void *);
void func_00107E28(void *, s32);
void func_00107FC0(void *);
void func_0010857C(void);
void func_00108990(void *, f32);
void func_0010A3DC(void *);
void func_0010ACA8(void *);
void func_0010B1F0(s32);
void func_0010B2AC(void *, const void *);
void func_0010B334(void *);
s32 func_0010B37C(void *);
s32 func_0010BC3C(void);
void func_0010BCD0(void);
void func_0010CD9C(void *);
void func_0010DF0C(void *);
void func_0010EFE0(void *, const void *);
void func_00207F90(void *);
void Entity_kill(void *);
void func_0026CCF0(f32);
void func_0026CD6C(f32);
void func_0026CDE0(f32);
void func_0026CE64(f32);
void func_0027651C(void *, s32);
extern s32 D_006A3238;
extern s32 D_006B8610;
extern s32 D_006B9280;
extern s32 D_006B9288;
extern s32 D_006B9298;

/* Offset of a field given by its place in the later class. The Japanese class starts with its body, which comes 0x10 bytes
   later in the others, and is 0x20 bytes smaller between 0x184 and 0x1C0. */
#ifdef VERSION_SCPS_15096
#define AT(offset) ((offset) >= 0x1C0 ? (offset) - 0x30 : (offset) - 0x10)
#else
#define AT(offset) (offset)
#endif

/* State and control fields are inferred from the switch and the repeated calls. */
/* matching device: -fno-optimize-sibling-calls keeps the exit calls in the common return path. */
void func_004459D4(void *self)
{
    void *control;
    f32 duration;
    s128 axis;
    s128 zeros;
    u32 state;
    void *effect;
    void *pending;
    void *request;
    void *created;

    state = -1U;
    if ((M2C_FIELD(self, u8 *, AT(0x88)) == 0) && !(M2C_FIELD(self, f32 *, AT(0x7C)) > 0.0f)) {
        state = M2C_FIELD(self, u32 *, AT(0x70));
    }
    switch (state) {
    case 0:
        duration = 0.5f;
        func_0010BCD0();
        func_0026CCF0(duration);
        func_00207F90(self + AT(0x240));
        func_00104470(self + AT(0x10), 1);
        M2C_FIELD(self, f32 *, AT(0x7C)) = duration;
        break;
    case 1:
        request = _Znwj(8);
        M2C_FIELD(request, s32 *, 4) = 0;
        M2C_FIELD(request, s32 *, 0) = -1;
        M2C_FIELD(self, void **, AT(0x560)) = request;
        func_0010B2AC(request, &D_006B9280);
        func_00104470(self + AT(0x10), 1);
        break;
    case 2:
        if (func_0010B37C(M2C_FIELD(self, void **, AT(0x560))) != 0) {
            func_00104470(self + AT(0x10), 1);
            func_0010857C();
            func_00106094(m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 0.0f), 0);
        }
        break;
    case 3:
        control = self + AT(0x10);
        func_0026CD6C(0.5f);
        M2C_FIELD(self, _Bool *, AT(0x564)) = 1;
        func_0010B1F0(0);
        func_0010CD9C(self + AT(0x730));
        func_0010CD9C(self + AT(0x810));
        zeros = m2c_ee_ppacw_bits(0.0f, 0.0f);
        axis = m2c_ee_ppacw(m2c_ee_ppacw_bits(0.0f, 1.0f), zeros);
        M2C_FIELD(self, s128 *, AT(0x140)) = m2c_ee_ppacw(zeros, zeros);
        M2C_FIELD(self, s128 *, AT(0x110)) = axis;
        func_0010EFE0(M2C_FIELD(self, void **, AT(0xF0)), &D_006B8610);
        func_0010EFE0(M2C_FIELD(self, void **, AT(0x210)), &D_006B8610);
        func_0010EFE0(M2C_FIELD(self, void **, AT(0x214)), &D_006B8610);
        func_0010BCD0();
        created = _Znwj(0xF0);
        boss_Util_MotionCamera_construct(created, &D_006A3238, 2, &D_006B9288);
        M2C_FIELD(self, void **, AT(0x2A8)) = created;
        func_00107E28(created, 1);
        func_00108990(&D_006B9298, 0);
        func_00104470(control, 1);
        M2C_FIELD(self, f32 *, AT(0x7C)) = 5.0f;
        break;
    case 4:
        func_0026CDE0(0.48f);
        func_00104470(self + AT(0x10), 1);
        break;
    case 5:
        if (M2C_FIELD(M2C_FIELD(self, void **, AT(0x2A8)), u8 *, 0xD5) != 0) {
            func_0010ACA8(self + AT(0x2B0));
            func_00104470(self + AT(0x10), 1);
            func_0027651C(M2C_FIELD(self, void **, AT(0xF0)), 0);
            func_0027651C(M2C_FIELD(self, void **, AT(0x210)), 0);
            func_0027651C(M2C_FIELD(self, void **, AT(0x214)), 0);
            M2C_FIELD(self, f32 *, AT(0x7C)) = 0.1f;
        }
        break;
    case 6:
        func_0026CE64(0.5f);
        func_00104470(self + AT(0x10), 1);
        M2C_FIELD(self, f32 *, AT(0x7C)) = 2.8f;
        break;
    case 7:
        func_0026CDE0(0.5f);
        func_00104470(self + AT(0x10), 1);
        break;
    case 8:
        if (M2C_FIELD(M2C_FIELD(self, void **, AT(0x2A8)), u8 *, 0xD4) != 0) {
            func_0026CE64(0.5f);
            func_00104470(self + AT(0x10), 1);
        }
        break;
    case 9:
        func_0010CD9C(self + AT(0x730));
        func_0010CD9C(self + AT(0x810));
        func_0010CD9C(self + AT(0x570));
        func_0010CD9C(self + AT(0x650));
        func_0010DF0C(self + AT(0xA4));
        func_0010A3DC(self + AT(0x1C80));
        func_00107FC0(M2C_FIELD(self, void **, AT(0x2A8)));
        boss_Blue2_create(M2C_FIELD(self, void **, AT(0x560)));
        func_00105378(self + AT(0x240));
        Entity_kill(self + AT(0x10));
        break;
    }
    if (func_0010BC3C() != 0) {
        void *end = self + AT(0x10);
        if (M2C_FIELD(self, s32 *, AT(0x70)) < 3) {
            return;
        }
        func_0010CD9C(self + AT(0x730));
        func_0010CD9C(self + AT(0x810));
        func_0010CD9C(self + AT(0x570));
        func_0010CD9C(self + AT(0x650));
        func_0010DF0C(self + AT(0xA4));
        func_0010A3DC(self + AT(0x1C80));
        effect = M2C_FIELD(self, void **, AT(0x2A8));
        if (effect != NULL) {
            func_00107FC0(effect);
        }
        pending = M2C_FIELD(self, void **, AT(0x560));
        if (pending != NULL) {
            func_0010B334(pending);
            _ZdlPv(pending);
        }
        M2C_FIELD(self, void **, AT(0x560)) = NULL;
        boss_Blue2_create(NULL);
        func_00105378(self + AT(0x240));
        func_0026CE64(0.5f);
        Entity_kill(end);
    }
}
