#include "common.h"
#include "m2c_ee_packed.h"

typedef struct Model {
    u8 pad[0xB0];
    f32 blend;
} Model;

/* Field names inferred from the calls that use them. */
typedef struct boss_Pink {
    u8 pad0[0x58];
    u32 state;
    u8 pad5C[0x84];
    Model *model;
    u8 padE4[0x3C];
    f32 step;
    u8 pad124[4];
    void *f128, *f12C;
    u8 pad130[0x15];
    u8 counting;
    u8 pad146[2];
    f32 volume;
    u8 pad14C[4];
    u8 gauge[0x2B0];
    void *action;
    u8 pad404[0x39C];
    u8 sound[0xE0], soundB[0xE0];
    u8 pad960[0x2064];
    f32 value;
    u8 pad29C8[4];
    f32 maximum;
    u8 pad29D0[0x60];
    u8 fade[0x44];
    f32 opacity;
    u8 pad2A78[0x44];
    f32 count;
    u8 pad2AC0[0x2A4];
    u8 f2D64[0x20];
    u8 f2D84[4];
} boss_Pink;

void func_0010A474(void *, void *);
void func_0010B244(void *, void *);
void func_00278550(Model *);
void func_001043E8(void *, s32, s32);
void func_0010CD9C(void *);
void func_002464D0(void *);
s32 func_0010F894(Model *);
void func_0026AF80(s32, s32);
void func_0026AF54(s32, f32);
void func_0026AF28(s32, s128);
f32 func_00203420(void);
void func_0010ACF0(void *, f32);
void func_004653BC(boss_Pink *);
void func_004659F0(boss_Pink *);
void func_00465C80(boss_Pink *);
void func_00465F54(boss_Pink *);
void func_00466578(boss_Pink *);
void func_00466628(boss_Pink *);
void func_00466738(boss_Pink *);
void func_00466C5C(boss_Pink *);
void func_00466E58(boss_Pink *);
void func_00467254(boss_Pink *);
void func_00467740(boss_Pink *);
void func_00467800(boss_Pink *);
void func_0046798C(boss_Pink *);
void func_00467D48(boss_Pink *);
void func_00468444(boss_Pink *);

void boss_Pink_doUpdate(boss_Pink *p)
{
    func_0010A474(p->f2D64, &p->f128);
    func_0010B244(p->f2D84, &p->f12C);
    func_00278550(p->model);
    if (p->action != NULL && p->state != 10) {
        func_001043E8(p->action, 3, 1);
        p->action = NULL;
        func_0010CD9C(p->sound);
        func_0010CD9C(p->soundB);
    }
    switch (p->state) {
    case 0:
        break;
    case 1:
        func_004653BC(p);
        break;
    case 3:
        func_004659F0(p);
        break;
    case 4:
        func_00468444(p);
        break;
    case 6:
        func_00467800(p);
        break;
    case 7:
        func_00465F54(p);
        break;
    case 8:
        func_00466E58(p);
        break;
    case 9:
        func_00466738(p);
        break;
    case 10:
        func_00467254(p);
        break;
    case 11:
        func_00466578(p);
        break;
    case 12:
        func_00466628(p);
        break;
    case 13:
        func_00465C80(p);
        break;
    case 14:
        func_00467740(p);
        break;
    case 15:
        func_0046798C(p);
        break;
    case 16:
        func_00467D48(p);
        break;
    case 17:
        func_00466C5C(p);
        break;
    }
    if (p->model != NULL) {
        f32 opacity;
        func_002464D0(p->fade);
        opacity = p->opacity;
        if (opacity != 1.0f) {
            func_0026AF80(func_0010F894(p->model), 1);
            func_0026AF54(func_0010F894(p->model), 1.0f - opacity);
            func_0026AF28(func_0010F894(p->model), m2c_ee_vec4_bits(1.0f, 1.0f, 1.0f, 0.0f));
        } else {
            func_0026AF80(func_0010F894(p->model), 0);
        }
    }
    p->volume = func_00203420();
    func_0010ACF0(p->gauge, p->value / p->maximum);
    if (p->counting) {
        p->count += p->step;
    }
    if (p->model != NULL) {
        p->model->blend = p->opacity * 5.0f;
    }
}
