#include "common.h"
#include "m2c_macros.h"

extern "C" {
void func_0017CCB8(void *);
void func_0017E008(void *);
void func_0017E1A8(void *);
void func_0017EA10(void *);
void func_0017ECBC(void *);
void func_0017F0E8(void *);
void func_0017F5A4(void *);
void func_0020D104(void *);
void Octaword_fromText(void *, const char *);
void func_00441F40(void *);
void func_004432CC(void *);
M2C_UNK **func_004A0EE0(void);
void func_004A14F0(void *);
void func_004B4DFC(void *);
extern s64 D_006A2F28;
extern M2C_UNK D_006A6A80;
extern M2C_UNK D_006A6A90;
extern M2C_UNK D_006A6AA8;
extern M2C_UNK D_006A6AC0;
extern M2C_UNK D_006A6B20;
extern M2C_UNK D_006A89E8;
extern M2C_UNK D_006AB760;
extern M2C_UNK D_006AB7E8;
extern M2C_UNK D_006AB7F8;
extern M2C_UNK D_006AB808;
extern M2C_UNK D_006AB818;
extern M2C_UNK D_006AB828;
extern M2C_UNK D_006AB840;
extern M2C_UNK D_006AB850;
extern M2C_UNK D_006AB868;
extern M2C_UNK D_006AB880;
extern M2C_UNK D_006AB898;
extern M2C_UNK D_006AB8B0;
extern M2C_UNK D_006AB8C8;
extern M2C_UNK D_006AB8E0;
extern s8 D_0072C830;
extern s8 D_0072C840;
extern s8 D_0072C850;
extern s8 D_0072C890;
extern s8 D_0072C8A8;
extern s8 D_0072C8C0;
extern s8 D_0072C8E0;
extern s8 D_0072C8E8;
extern s8 D_0072C900;
extern M2C_UNK *D_0072C920;
extern M2C_UNK *D_0072C998;
extern M2C_UNK *D_0072C9F0;
extern M2C_UNK *D_0072CA40;
extern M2C_UNK *D_0072CAF8;
extern s8 D_0072CB00;
extern M2C_UNK *D_0072CB10;
extern M2C_UNK *D_0072CB88;
extern M2C_UNK *D_0072CC60;
extern M2C_UNK *D_0072CC68;
extern M2C_UNK *D_0072CD20;

}

/* The guard and its default entry are shared by several members. */
#define INIT_FIRST(guard, entry, value) \
    do {                                \
        if (!(guard)) {                 \
            (guard) = 1;                \
            (entry) = (value);          \
        }                               \
    } while (0)

#define INIT_LAST(guard, entry, value)  \
    do {                                \
        if (!(guard)) {                 \
            (entry) = (value);          \
            (guard) = 1;                \
        }                               \
    } while (0)

struct Place {};
inline void *operator new(unsigned int, void *p, Place) { return p; }

/* matching device: the owner is a const member set by its constructor, so the
 * compiler keeps its store behind the register saves. */
struct Owner {
    void **const current;
    Owner(void **value) : current(value) {}
};

/* Member offsets are inferred from the constructors and virtual calls.
 * EnemyEntity_zak_kiz_cam_construct passes the address of the current object pointer. */
extern "C" void func_004A9374(char *self, void **incoming_current)
{
    f32 zero = 0.0f;
    char *member5C4;
    char *member5F4;
    char *member614;
    M2C_UNK **member620;
    M2C_UNK **member470;
    M2C_UNK **member47C;
    M2C_UNK **member4B8;
    M2C_UNK **member560;
    M2C_UNK **member5A4;
    M2C_UNK **member5B0;
    M2C_UNK **member5DC;
    M2C_UNK **member608;
    M2C_UNK **entry48C;
    M2C_UNK **entry4CC;
    M2C_UNK **entry574;
    M2C_UNK **entry5C0;
    M2C_UNK **entry5F0;
    M2C_UNK **entry61C;
    M2C_UNK **entry430;
    M2C_UNK **entry434;
    M2C_UNK **entry498;
    M2C_UNK **entry4D8;
    M2C_UNK **entry58C;
    M2C_UNK **entry590;
    M2C_UNK **entry5CC;
    M2C_UNK **entry5F8;
    s128 empty;
    s32 remaining;
    s32 handler;
    s64 serial;
    char *member578;
    char *member490;
    char *member4D0;
    char *member400;
    char *cursor;

    void **current = incoming_current;
    M2C_FIELD(self, M2C_UNK **, 0) = &D_006AB760;
    member400 = self + 0x400;
    M2C_FIELD(self, M2C_UNK **, 8) = &D_006AB8E0;
    new (self + 0xC, Place()) Owner(current);
    M2C_FIELD(self, s32 *, 4) = 0;
    M2C_FIELD(self, s32 *, 0x10) = 0;
    M2C_FIELD(self, s32 *, 0x14) = 0;
    M2C_FIELD(self, s32 *, 0x18) = 0;
    M2C_FIELD(self, s32 *, 0x1C) = 0;
    func_00441F40(self + 0x30);

    M2C_FIELD(self, s32 *, 0x90) = 0;
    M2C_FIELD(self, s32 *, 0x94) = 0;
    func_004432CC(self + 0xA0);

    serial = D_006A2F28++;
    M2C_FIELD(self, f32 *, 0x350) = zero;
    empty = (s128)0;
    M2C_FIELD(self, s128 *, 0x330) = empty;
    M2C_FIELD(self, s128 *, 0x340) = empty;
    M2C_FIELD(self, s128 *, 0x360) = empty;
    M2C_FIELD(self, s64 *, 0x370) = serial;
    func_004B4DFC(self + 0x380);

    M2C_FIELD(self, s32 *, 0x3F4) = (s32)current;
    M2C_FIELD(self, M2C_UNK **, 0x3F0) = &D_006AB7F8;
    func_0017E1A8(member400);

    M2C_FIELD(self, s32 *, 0x474) = (s32)current;
    M2C_FIELD(self, s32 *, 0x478) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x470) = &D_006AB8B0;
    M2C_FIELD(self, s32 *, 0x480) = (s32)current;
    M2C_FIELD(self, void **, 0x484) = NULL;
    M2C_FIELD(self, M2C_UNK **, 0x47C) = &D_006AB898;
    INIT_LAST(D_0072C8A8, D_0072C9F0, &D_006A6B20);
    member490 = self + 0x490;
    M2C_FIELD(self, M2C_UNK ***, 0x48C) = &D_0072C9F0;
    M2C_FIELD(self, s32 *, 0x488) = (s32)func_004A0EE0();
    func_0017EA10(member490);

    M2C_FIELD(self, s32 *, 0x4BC) = (s32)current;
    M2C_FIELD(self, s32 *, 0x4C0) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x4B8) = &D_006AB880;
    M2C_FIELD(self, void **, 0x4C4) = NULL;
    INIT_FIRST(D_0072C8A8, D_0072C9F0, &D_006A6B20);
    M2C_FIELD(self, M2C_UNK ***, 0x4CC) = &D_0072C9F0;
    member4D0 = self + 0x4D0;
    M2C_FIELD(self, s32 *, 0x4C8) = (s32)func_004A0EE0();
    func_0017F5A4(member4D0);

    M2C_FIELD(self, s32 *, 0x564) = (s32)current;
    M2C_FIELD(self, s32 *, 0x568) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x560) = &D_006AB868;
    M2C_FIELD(self, void **, 0x56C) = NULL;
    INIT_FIRST(D_0072C8A8, D_0072C9F0, &D_006A6B20);
    M2C_FIELD(self, M2C_UNK ***, 0x574) = &D_0072C9F0;
    member578 = self + 0x578;
    M2C_FIELD(self, s32 *, 0x570) = (s32)func_004A0EE0();
    func_0017ECBC(member578);

    M2C_FIELD(self, s32 *, 0x5A8) = (s32)current;
    M2C_FIELD(self, s32 *, 0x5AC) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x5A4) = &D_006AB850;
    M2C_FIELD(self, s32 *, 0x5B4) = (s32)current;
    M2C_FIELD(self, void **, 0x5B8) = NULL;
    M2C_FIELD(self, M2C_UNK **, 0x5B0) = &D_006AB840;
    INIT_FIRST(D_0072C8A8, D_0072C9F0, &D_006A6B20);
    M2C_FIELD(self, M2C_UNK ***, 0x5C0) = &D_0072C9F0;
    member5C4 = self + 0x5C4;
    M2C_FIELD(self, s32 *, 0x5BC) = (s32)func_004A0EE0();
    func_0017F0E8(member5C4);

    M2C_FIELD(self, s32 *, 0x5E0) = (s32)current;
    M2C_FIELD(self, s32 *, 0x5E4) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x5DC) = &D_006AB828;
    M2C_FIELD(self, void **, 0x5E8) = NULL;
    INIT_FIRST(D_0072C8A8, D_0072C9F0, &D_006A6B20);
    M2C_FIELD(self, M2C_UNK ***, 0x5F0) = &D_0072C9F0;
    member5F4 = self + 0x5F4;
    member614 = self + 0x614;
    M2C_FIELD(self, s32 *, 0x5EC) = (s32)func_004A0EE0();
    func_0017E008(member5F4);

    M2C_FIELD(self, s32 *, 0x60C) = (s32)current;
    M2C_FIELD(self, s32 *, 0x610) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x608) = &D_006AB8C8;
    M2C_FIELD(self, void **, 0x614) = NULL;
    INIT_FIRST(D_0072C8A8, D_0072C9F0, &D_006A6B20);
    M2C_FIELD(member614, M2C_UNK ***, 8) = &D_0072C9F0;
    handler = (s32)func_004A0EE0();
    M2C_FIELD(member614, s32 *, 4) = handler;
    M2C_FIELD(self, M2C_UNK **, 0x620) = &D_006A6AC0;
    M2C_FIELD(self, void **, 0x624) = (void *) (self + 0x14);
    M2C_FIELD(self, f32 *, 0x628) = zero;
    M2C_FIELD(self, f32 *, 0x62C) = zero;
    M2C_FIELD(self, f32 *, 0x630) = zero;
    M2C_FIELD(self, s8 *, 0x638) = 1;
    M2C_FIELD(self, f32 *, 0x63C) = zero;
    M2C_FIELD(self, f32 *, 0x640) = zero;
    M2C_FIELD(self, s8 *, 0x644) = 0;
    M2C_FIELD(self, s8 *, 0x645) = 0;
    M2C_FIELD(self, s32 *, 0x648) = 0;
    M2C_FIELD(self, s8 *, 0x64C) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x650) = &D_006AB818;
    M2C_FIELD(self, s32 *, 0x654) = (s32)current;
    M2C_FIELD(self, M2C_UNK **, 0x658) = &D_006AB808;
    M2C_FIELD(self, s32 *, 0x65C) = (s32)current;
    M2C_FIELD(self, s32 *, 0x660) = 0;
    func_00441F40(self + 0x670);

    func_00441F40(self + 0x6B0);
    func_00441F40(self + 0x6F0);

    INIT_FIRST(D_0072CB00, D_0072CD20, &D_006A89E8);
    M2C_FIELD(self, s32 *, 0x754) = (s32)current;
    M2C_FIELD(self, s32 *, 0x758) = 0;
    M2C_FIELD(self, M2C_UNK ***, 0x664) = &D_0072CD20;
    M2C_FIELD(self, s32 *, 0x760) = 0;
    M2C_FIELD(self, s32 *, 0x780) = 0;
    cursor = self + 0x7F0;
    M2C_FIELD(self, M2C_UNK **, 0x750) = &D_006AB7E8;
    remaining = 0;
    Octaword_fromText(self + 0x790, NULL);
    M2C_FIELD(self, s8 *, 0x7EC) = 1;
    do {
        remaining -= 1;
        func_004A14F0(cursor);
        cursor += 0xD0;
    } while (remaining != -1);
    func_0017CCB8(self + 0x8C0);
    func_0017CCB8(self + 0x918);
    M2C_FIELD(self, s16 *, 0x970) = remaining;
    M2C_FIELD(self, s16 *, 0x972) = remaining;
    M2C_FIELD(self, s32 *, 0x974) = 0;
    func_0020D104(self + 0x9A0);

    member470 = (M2C_UNK **)(self + 0x470);
    INIT_LAST(D_0072C8C0, D_0072CA40, &D_006A6AA8);
    entry430 = member470 ? member470 : &D_0072CA40;
    M2C_FIELD(self, M2C_UNK ***, 0x430) = entry430;
    member47C = (M2C_UNK **)(self + 0x47C);
    INIT_LAST(D_0072C830, D_0072C998, &D_006A6A90);
    entry434 = member47C ? member47C : &D_0072C998;
    M2C_FIELD(self, M2C_UNK ***, 0x434) = entry434;
    char *link484 = self + 0x484;
    member620 = (M2C_UNK **)(self + 0x620);
    INIT_LAST(D_0072C8A8, D_0072C9F0, &D_006A6B20);
    entry48C = member620 ? member620 : &D_0072C9F0;
    M2C_FIELD(self, M2C_UNK ***, 0x48C) = entry48C;
    M2C_FIELD(self, void **, 0x484) = member400;
    M2C_FIELD(M2C_FIELD(self, void **, 0x400), M2C_UNK (**)(void *, void *), 0x34)(member400, link484);

    member4B8 = (M2C_UNK **)(self + 0x4B8);
    INIT_LAST(D_0072C8E8, D_0072CB88, &D_006A6AA8);
    entry498 = member4B8 ? member4B8 : &D_0072CB88;
    M2C_FIELD(self, M2C_UNK ***, 0x498) = entry498;
    char *link4C4 = self + 0x4C4;
    INIT_LAST(D_0072C8A8, D_0072C9F0, &D_006A6B20);
    entry4CC = member620 ? member620 : &D_0072C9F0;
    M2C_FIELD(self, M2C_UNK ***, 0x4CC) = entry4CC;
    M2C_FIELD(self, void **, 0x4C4) = member490;
    M2C_FIELD(M2C_FIELD(self, void **, 0x490), M2C_UNK (**)(void *, void *), 0x34)(member490, link4C4);

    member560 = (M2C_UNK **)(self + 0x560);
    INIT_LAST(D_0072C890, D_0072C920, &D_006A6AA8);
    entry4D8 = member560 ? member560 : &D_0072C920;
    M2C_FIELD(self, M2C_UNK ***, 0x4D8) = entry4D8;
    char *link56C = self + 0x56C;
    INIT_LAST(D_0072C8A8, D_0072C9F0, &D_006A6B20);
    entry574 = member620 ? member620 : &D_0072C9F0;
    M2C_FIELD(self, M2C_UNK ***, 0x574) = entry574;
    M2C_FIELD(self, void **, 0x56C) = member4D0;
    M2C_FIELD(M2C_FIELD(self, void **, 0x4D0), M2C_UNK (**)(void *, void *), 0x34)(member4D0, link56C);

    member5A4 = (M2C_UNK **)(self + 0x5A4);
    INIT_LAST(D_0072C840, D_0072CAF8, &D_006A6AA8);
    entry58C = member5A4 ? member5A4 : &D_0072CAF8;
    M2C_FIELD(self, M2C_UNK ***, 0x58C) = entry58C;
    member5B0 = (M2C_UNK **)(self + 0x5B0);
    INIT_LAST(D_0072C8E0, D_0072CB10, &D_006A6A80);
    entry590 = member5B0 ? member5B0 : &D_0072CB10;
    M2C_FIELD(self, M2C_UNK ***, 0x590) = entry590;
    char *link5B8 = self + 0x5B8;
    INIT_LAST(D_0072C8A8, D_0072C9F0, &D_006A6B20);
    entry5C0 = member620 ? member620 : &D_0072C9F0;
    M2C_FIELD(self, M2C_UNK ***, 0x5C0) = entry5C0;
    M2C_FIELD(self, void **, 0x5B8) = member578;
    M2C_FIELD(M2C_FIELD(self, void **, 0x578), M2C_UNK (**)(void *, void *), 0x34)(member578, link5B8);

    s32 one = 1;
    M2C_FIELD(self, s8 *, 0x5A1) = one;
    member5DC = (M2C_UNK **)(self + 0x5DC);
    INIT_LAST(D_0072C850, D_0072CC60, &D_006A6AA8);
    entry5CC = member5DC ? member5DC : &D_0072CC60;
    M2C_FIELD(self, M2C_UNK ***, 0x5CC) = entry5CC;
    char *link5E8 = self + 0x5E8;
    INIT_LAST(D_0072C8A8, D_0072C9F0, &D_006A6B20);
    entry5F0 = member620 ? member620 : &D_0072C9F0;
    M2C_FIELD(self, void **, 0x5E8) = member5C4;
    M2C_FIELD(self, M2C_UNK ***, 0x5F0) = entry5F0;
    M2C_FIELD(M2C_FIELD(self, void **, 0x5C4), M2C_UNK (**)(void *, void *), 0x34)(member5C4, link5E8);

    member608 = (M2C_UNK **)(self + 0x608);
    INIT_LAST(D_0072C900, D_0072CC68, &D_006A6AA8);
    entry5F8 = member608 ? member608 : &D_0072CC68;
    M2C_FIELD(self, M2C_UNK ***, 0x5F8) = entry5F8;
    INIT_LAST(D_0072C8A8, D_0072C9F0, &D_006A6B20);
    entry61C = member620 ? member620 : &D_0072C9F0;
    M2C_FIELD(self, M2C_UNK ***, 0x61C) = entry61C;
    M2C_FIELD(self, void **, 0x614) = member5F4;
    M2C_FIELD(M2C_FIELD(self, void **, 0x5F4), M2C_UNK (**)(void *, void *), 0x34)(member5F4, member614);

}
