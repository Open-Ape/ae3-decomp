/* matching device: -fno-gcse keeps spilled link addresses in separate slots. */
/* Constructor of a larger object: header link, two serial-numbered records, then the named parts, their links and one loop element. */
#include "common.h"
#include "m2c_macros.h"

extern "C" {
void ClutAnimation_construct(void *);
void enemy_Timer_construct(void *);
void enemy_Move_construct(void *);
void enemy_Jump_construct(void *);
void enemy_Anim_construct(void *);
void enemy_Flash_construct(void *);
void enemy_Vibration_construct(void *);
void enemy_Spin_construct(void *);
void enemy_Knockback_construct(void *);
void EnemyDebris_construct(void *);
void ClutBlender_construct(void *);
void Matrix_construct(void *);
void boss_HitHistory_construct(void *);
M2C_UNK **enemy_ActionMachine_initialState(void);
void Zenmai_construct(void *);
void NavMover_construct(void *);
M2C_UNK **shield_Machine_initialState(void);
void shield_Machine_setTracer(void *, M2C_UNK **);
void enemy_Shield_construct(void *, void *);
M2C_UNK sprintf(s128 *, M2C_UNK *, void *);
extern s64 D_006A2F28;
extern M2C_UNK enemy_SignalHandler_vtable;
extern M2C_UNK enemy_MoveGuide_vtable;
extern M2C_UNK enemy_ActionListener_vtable;
extern M2C_UNK enemy_ActionLogTracer_vtable;
extern M2C_UNK enemy_ActionTracer_vtable;
extern M2C_UNK shield_LogTracer_vtable;
extern M2C_UNK enemy_Butanko_vtable;
extern M2C_UNK ButankoWallListener_vtable;
extern M2C_UNK ButankoPlayerInReach_vtable;
extern M2C_UNK ButankoPlayerSeen_vtable;
extern M2C_UNK ButankoKnockbackEnd_vtable;
extern M2C_UNK ButankoVibrationEnd_vtable;
extern M2C_UNK ButankoFlashEnd_vtable;
extern M2C_UNK ButankoCommands_vtable;
extern M2C_UNK ButankoAnimEnd_vtable;
extern M2C_UNK ButankoSpinEnd_vtable;
extern M2C_UNK ButankoJumpEnd_vtable;
extern M2C_UNK ButankoMoveGuide_vtable;
extern M2C_UNK ButankoMoveEnd_vtable;
extern M2C_UNK ButankoTimerEnd_vtable;
extern M2C_UNK ButankoEnemyPart_vtable;
/* Guards of the shared null links; each is tested and set through its first byte. */
extern s64 D_0072C830;
extern s64 D_0072C840;
extern s64 D_0072C850;
extern s64 D_0072C868;
extern s64 D_0072C878;
extern s64 D_0072C890;
extern s64 D_0072C8A8;
extern s64 D_0072C8C0;
extern s64 D_0072C8E0;
extern s64 D_0072C8E8;
extern s64 D_0072C900;
extern M2C_UNK *D_0072C920;
extern M2C_UNK *D_0072C998;
extern M2C_UNK *D_0072C9F0;
extern M2C_UNK *D_0072CA40;
extern M2C_UNK *D_0072CAF8;
extern M2C_UNK *D_0072CB10;
extern M2C_UNK *D_0072CB18;
extern M2C_UNK *D_0072CB88;
extern M2C_UNK *D_0072CBE0;
extern M2C_UNK *D_0072CC60;
extern M2C_UNK *D_0072CC68;
}

typedef __SIZE_TYPE__ Size;
inline void *operator new(Size, void *p) { return p; }
/* matching device: the union store is ordered against every other memory access. */
union Quad { s128 value; };
/* The owner is a const member set by its constructor: such a store is ordered only against the register saves. */
struct Owner { const s32 value; Owner(s32 v) : value(v) {} };

extern "C" void enemy_Butanko_construct(u8 *self, s32 current) {
    f32 zero = 0.0f;
    void *member614;
    void *member650b;
    void *member68C;
    void *member6A0;
    void *member708;
    M2C_UNK **member734;
    M2C_UNK **member4C0;
    M2C_UNK **member71C;
    M2C_UNK **member4CC;
    M2C_UNK **member508;
    M2C_UNK **member5B0;
    M2C_UNK **member5F4;
    M2C_UNK **member600;
    M2C_UNK **member62C;
    M2C_UNK **member680;
    M2C_UNK **member6F0;
    M2C_UNK **entry4DC;
    M2C_UNK **entry51C;
    M2C_UNK **entry5C4;
    M2C_UNK **entry610;
    M2C_UNK **entry640;
    M2C_UNK **entry694;
    M2C_UNK **entry704;
    M2C_UNK **entry730;
    M2C_UNK **entry6A8;
    M2C_UNK **entry70C;
    M2C_UNK **entry480;
    M2C_UNK **entry484;
    M2C_UNK **entry4E8;
    M2C_UNK **entry528;
    M2C_UNK **entry5DC;
    M2C_UNK **entry5E0;
    M2C_UNK **entry61C;
    M2C_UNK **entry658;
    s128 empty;
    s32 handler;
    s32 pairs;
    s64 serial;
    void *member5C8;
    void *member8A0;
    void *member4E0;
    void *member520;
    void *member450;
    u8 *cursor;
    u8 *pair;
    void *member650;

    M2C_FIELD(self, M2C_UNK **, 0) = &enemy_Butanko_vtable;
    member450 = self + 0x450;
    M2C_FIELD(self, M2C_UNK **, 8) = &ButankoEnemyPart_vtable;

    new (self + 0xC) Owner(current);
    M2C_FIELD(self, s32 *, 4) = 0;
    M2C_FIELD(self, s32 *, 0x10) = 0;
    M2C_FIELD(self, s32 *, 0x14) = 0;
    M2C_FIELD(self, s32 *, 0x18) = 0;
    M2C_FIELD(self, s32 *, 0x1C) = 0;
    M2C_FIELD(self, s32 *, 0x20) = 0;
    Matrix_construct(self + 0x30);
    M2C_FIELD(self, s32 *, 0x90) = 0;
    M2C_FIELD(self, s32 *, 0x94) = 0;
    boss_HitHistory_construct(self + 0xA0);
    serial = D_006A2F28;
    M2C_FIELD(self, f32 *, 0x350) = zero;
    empty = ((s128)0);
    M2C_FIELD(self, s128 *, 0x330) = empty;
    M2C_FIELD(self, s128 *, 0x340) = empty;
    M2C_FIELD(self, s128 *, 0x360) = empty;
    M2C_FIELD(self, s64 *, 0x370) = serial;
    serial++;
    M2C_FIELD(self, s128 *, 0x380) = empty;
    M2C_FIELD(self, s128 *, 0x390) = empty;
    M2C_FIELD(self, f32 *, 0x3A0) = zero;
    D_006A2F28 = serial + 1;
    M2C_FIELD(self, s64 *, 0x3C0) = serial;
    M2C_FIELD(self, Quad *, 0x3B0).value = empty;
    NavMover_construct(self + 0x3D0);
    M2C_FIELD(self, s32 *, 0x444) = current;
    M2C_FIELD(self, M2C_UNK **, 0x440) = &ButankoWallListener_vtable;
    enemy_Move_construct(member450);
    M2C_FIELD(self, s32 *, 0x4C4) = current;
    M2C_FIELD(self, s32 *, 0x4C8) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x4C0) = &ButankoMoveEnd_vtable;
    M2C_FIELD(self, s32 *, 0x4D0) = current;
    M2C_FIELD(self, void **, 0x4D4) = NULL;
    M2C_FIELD(self, M2C_UNK **, 0x4CC) = &ButankoMoveGuide_vtable;
    if (*(char *)&D_0072C8A8 == 0) {
        D_0072C9F0 = &enemy_ActionTracer_vtable;
        *(char *)&D_0072C8A8 = 1;
    }
    member4E0 = self + 0x4E0;
    M2C_FIELD(self, M2C_UNK ***, 0x4DC) = &D_0072C9F0;
    M2C_FIELD(self, s32 *, 0x4D8) = (s32)enemy_ActionMachine_initialState();
    enemy_Jump_construct(member4E0);
    M2C_FIELD(self, s32 *, 0x50C) = current;
    M2C_FIELD(self, s32 *, 0x510) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x508) = &ButankoJumpEnd_vtable;
    M2C_FIELD(self, void **, 0x514) = NULL;
    if (*(char *)&D_0072C8A8 == 0) {
        *(char *)&D_0072C8A8 = 1;
        D_0072C9F0 = &enemy_ActionTracer_vtable;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x51C) = &D_0072C9F0;
    member520 = self + 0x520;
    M2C_FIELD(self, s32 *, 0x518) = (s32)enemy_ActionMachine_initialState();
    enemy_Spin_construct(member520);
    M2C_FIELD(self, s32 *, 0x5B4) = current;
    M2C_FIELD(self, s32 *, 0x5B8) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x5B0) = &ButankoSpinEnd_vtable;
    M2C_FIELD(self, void **, 0x5BC) = NULL;
    if (*(char *)&D_0072C8A8 == 0) {
        *(char *)&D_0072C8A8 = 1;
        D_0072C9F0 = &enemy_ActionTracer_vtable;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x5C4) = &D_0072C9F0;
    member5C8 = self + 0x5C8;
    M2C_FIELD(self, s32 *, 0x5C0) = (s32)enemy_ActionMachine_initialState();
    enemy_Anim_construct(member5C8);
    M2C_FIELD(self, s32 *, 0x5F8) = current;
    M2C_FIELD(self, s32 *, 0x5FC) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x5F4) = &ButankoAnimEnd_vtable;
    M2C_FIELD(self, s32 *, 0x604) = current;
    M2C_FIELD(self, void **, 0x608) = NULL;
    M2C_FIELD(self, M2C_UNK **, 0x600) = &ButankoCommands_vtable;
    if (*(char *)&D_0072C8A8 == 0) {
        *(char *)&D_0072C8A8 = 1;
        D_0072C9F0 = &enemy_ActionTracer_vtable;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x610) = &D_0072C9F0;
    member614 = self + 0x614;
    M2C_FIELD(self, s32 *, 0x60C) = (s32)enemy_ActionMachine_initialState();
    enemy_Flash_construct(member614);
    M2C_FIELD(self, s32 *, 0x630) = current;
    M2C_FIELD(self, s32 *, 0x634) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x62C) = &ButankoFlashEnd_vtable;
    M2C_FIELD(self, void **, 0x638) = NULL;
    if (*(char *)&D_0072C8A8 == 0) {
        *(char *)&D_0072C8A8 = 1;
        D_0072C9F0 = &enemy_ActionTracer_vtable;
    }
    member650 = self + 0x650;
    M2C_FIELD(self, M2C_UNK ***, 0x640) = &D_0072C9F0;
    member650b = member650;
    member68C = self + 0x68C;
    M2C_FIELD(self, s32 *, 0x63C) = (s32)enemy_ActionMachine_initialState();
    enemy_Vibration_construct(member650b);
    M2C_FIELD(self, s32 *, 0x684) = current;
    M2C_FIELD(self, s32 *, 0x688) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x680) = &ButankoVibrationEnd_vtable;
    M2C_FIELD(self, void **, 0x68C) = NULL;
    if (*(char *)&D_0072C8A8 == 0) {
        *(char *)&D_0072C8A8 = 1;
        D_0072C9F0 = &enemy_ActionTracer_vtable;
    }
    member6A0 = self + 0x6A0;
    M2C_FIELD(member68C, M2C_UNK ***, 8) = &D_0072C9F0;
    M2C_FIELD(member68C, s32 *, 4) = (s32)enemy_ActionMachine_initialState();
    enemy_Knockback_construct(member6A0);
    M2C_FIELD(self, s32 *, 0x6F4) = current;
    M2C_FIELD(self, s32 *, 0x6F8) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x6F0) = &ButankoKnockbackEnd_vtable;
    M2C_FIELD(self, void **, 0x6FC) = NULL;
    if (*(char *)&D_0072C8A8 == 0) {
        *(char *)&D_0072C8A8 = 1;
        D_0072C9F0 = &enemy_ActionTracer_vtable;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x704) = &D_0072C9F0;
    member708 = self + 0x708;
    M2C_FIELD(self, s32 *, 0x700) = (s32)enemy_ActionMachine_initialState();
    enemy_Timer_construct(member708);
    M2C_FIELD(self, s32 *, 0x720) = current;
    M2C_FIELD(self, s32 *, 0x724) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x71C) = &ButankoTimerEnd_vtable;
    M2C_FIELD(self, void **, 0x728) = NULL;
    if (*(char *)&D_0072C8A8 == 0) {
        *(char *)&D_0072C8A8 = 1;
        D_0072C9F0 = &enemy_ActionTracer_vtable;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x730) = &D_0072C9F0;
    cursor = self + 0x7D0;
    handler = (s32)enemy_ActionMachine_initialState();
    s32 initial = 0;
    new (self + 0x768) Owner(current);
    new (self + 0x770) Owner(current);
    M2C_FIELD(self, M2C_UNK * *, 0x734) = &enemy_ActionLogTracer_vtable;
    M2C_FIELD(self, s32 *, 0x72C) = handler;
    M2C_FIELD(self, void * *, 0x738) = (void *)(self + 0x18);
    M2C_FIELD(self, f32 *, 0x73C) = zero;
    M2C_FIELD(self, f32 *, 0x740) = zero;
    M2C_FIELD(self, f32 *, 0x744) = zero;
    M2C_FIELD(self, bool *, 0x74C) = 1;
    M2C_FIELD(self, f32 *, 0x750) = zero;
    M2C_FIELD(self, f32 *, 0x754) = zero;
    M2C_FIELD(self, bool *, 0x758) = 0;
    M2C_FIELD(self, bool *, 0x759) = 0;
    M2C_FIELD(self, s32 *, 0x75C) = 0;
    M2C_FIELD(self, bool *, 0x760) = 0;
    M2C_FIELD(self, M2C_UNK * *, 0x764) = &ButankoPlayerSeen_vtable;
    M2C_FIELD(self, M2C_UNK * *, 0x76C) = &ButankoPlayerInReach_vtable;
    M2C_FIELD(self, s32 *, 0x774) = 0;
    M2C_FIELD(self, s32 *, 0x7A0) = 0;
    M2C_FIELD(self, bool *, 0x7AC) = 0;
    M2C_FIELD(self, bool *, 0x7C1) = 1;
    /* matching device: keep the element count apart from its initial value, after the owner stores. */
    asm("" : "+r"(initial) : "m"(M2C_FIELD(self, s32 *, 0x768)), "m"(M2C_FIELD(self, s32 *, 0x770)));
    s32 count = initial;
    do {
        count -= 1;
        Zenmai_construct(cursor);
        cursor += 0xD0;
    } while (count != -1);
    member8A0 = self + 0x8A0;
    M2C_FIELD(self, s32 *, 0x8A0) = 0;
    shield_Machine_setTracer(member8A0, NULL);
    M2C_FIELD(self, s32 *, 0x8A4) = (s32)shield_Machine_initialState();
    enemy_Shield_construct(self + 0x8B0, member8A0);
    M2C_FIELD(self, void **, 0xC84) = (void *) (self + 0x8B8);
    M2C_FIELD(self, M2C_UNK **, 0xC80) = &shield_LogTracer_vtable;
    shield_Machine_setTracer(member8A0, (M2C_UNK **)(self + 0xC80));
    ClutAnimation_construct(self + 0xC90);
    ClutAnimation_construct(self + 0xCE8);
    ClutBlender_construct(self + 0xD40);
    pair = self + 0xD68;
    M2C_FIELD(self, s16 *, 0xD60) = count;
    pairs = 1;
    M2C_FIELD(self, s16 *, 0xD62) = count;
    M2C_FIELD(self, s16 *, 0xD64) = count;
    M2C_FIELD(self, s16 *, 0xD66) = count;
    do {
        pairs -= 1;
        M2C_FIELD(pair, s16 *, 0) = -1;
        M2C_FIELD(pair, s16 *, 2) = -1;
        pair += 4;
    } while (pairs != -1);
    EnemyDebris_construct(self + 0xD90);
    member4C0 = (M2C_UNK **)(self + 0x4C0);
    if (*(char *)&D_0072C8C0 == 0) {
        D_0072CA40 = &enemy_ActionListener_vtable;
        *(char *)&D_0072C8C0 = 1;
    }
    entry480 = member4C0;
    if (member4C0 == NULL) {
        entry480 = &D_0072CA40;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x480) = entry480;
    member4CC = (M2C_UNK **)(self + 0x4CC);
    if (*(char *)&D_0072C830 == 0) {
        D_0072C998 = &enemy_MoveGuide_vtable;
        *(char *)&D_0072C830 = 1;
    }
    entry484 = member4CC;
    if (member4CC == NULL) {
        entry484 = &D_0072C998;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x484) = entry484;
    void *link4D4 = self + 0x4D4;
    member734 = (M2C_UNK **)(self + 0x734);
    if (*(char *)&D_0072C8A8 == 0) {
        D_0072C9F0 = &enemy_ActionTracer_vtable;
        *(char *)&D_0072C8A8 = 1;
    }
    entry4DC = member734;
    if (member734 == NULL) {
        entry4DC = &D_0072C9F0;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x4DC) = entry4DC;
    M2C_FIELD(self, void **, 0x4D4) = member450;
    M2C_FIELD(M2C_FIELD(self, void **, 0x450), M2C_UNK (**)(void *, void *), 0x34)(member450, link4D4);
    member508 = (M2C_UNK **)(self + 0x508);
    if (*(char *)&D_0072C8E8 == 0) {
        D_0072CB88 = &enemy_ActionListener_vtable;
        *(char *)&D_0072C8E8 = 1;
    }
    entry4E8 = member508;
    if (member508 == NULL) {
        entry4E8 = &D_0072CB88;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x4E8) = entry4E8;
    void *link514 = self + 0x514;
    if (*(char *)&D_0072C8A8 == 0) {
        D_0072C9F0 = &enemy_ActionTracer_vtable;
        *(char *)&D_0072C8A8 = 1;
    }
    entry51C = member734;
    if (member734 == NULL) {
        entry51C = &D_0072C9F0;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x51C) = entry51C;
    M2C_FIELD(self, void **, 0x514) = member4E0;
    M2C_FIELD(M2C_FIELD(self, void **, 0x4E0), M2C_UNK (**)(void *, void *), 0x34)(member4E0, link514);
    member5B0 = (M2C_UNK **)(self + 0x5B0);
    if (*(char *)&D_0072C890 == 0) {
        D_0072C920 = &enemy_ActionListener_vtable;
        *(char *)&D_0072C890 = 1;
    }
    entry528 = member5B0;
    if (member5B0 == NULL) {
        entry528 = &D_0072C920;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x528) = entry528;
    void *link5BC = self + 0x5BC;
    if (*(char *)&D_0072C8A8 == 0) {
        D_0072C9F0 = &enemy_ActionTracer_vtable;
        *(char *)&D_0072C8A8 = 1;
    }
    entry5C4 = member734;
    if (member734 == NULL) {
        entry5C4 = &D_0072C9F0;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x5C4) = entry5C4;
    M2C_FIELD(self, void **, 0x5BC) = member520;
    M2C_FIELD(M2C_FIELD(self, void **, 0x520), M2C_UNK (**)(void *, void *), 0x34)(member520, link5BC);
    member5F4 = (M2C_UNK **)(self + 0x5F4);
    if (*(char *)&D_0072C840 == 0) {
        D_0072CAF8 = &enemy_ActionListener_vtable;
        *(char *)&D_0072C840 = 1;
    }
    entry5DC = member5F4;
    if (member5F4 == NULL) {
        entry5DC = &D_0072CAF8;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x5DC) = entry5DC;
    member600 = (M2C_UNK **)(self + 0x600);
    if (*(char *)&D_0072C8E0 == 0) {
        D_0072CB10 = &enemy_SignalHandler_vtable;
        *(char *)&D_0072C8E0 = 1;
    }
    entry5E0 = member600;
    if (member600 == NULL) {
        entry5E0 = &D_0072CB10;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x5E0) = entry5E0;
    void *link608 = self + 0x608;
    if (*(char *)&D_0072C8A8 == 0) {
        D_0072C9F0 = &enemy_ActionTracer_vtable;
        *(char *)&D_0072C8A8 = 1;
    }
    entry610 = member734;
    if (member734 == NULL) {
        entry610 = &D_0072C9F0;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x610) = entry610;
    M2C_FIELD(self, void **, 0x608) = member5C8;
    M2C_FIELD(M2C_FIELD(self, void **, 0x5C8), M2C_UNK (**)(void *, void *), 0x34)(member5C8, link608);
    s32 active = 1;
    M2C_FIELD(self, s8 *, 0x5F1) = active;
    member62C = (M2C_UNK **)(self + 0x62C);
    if (*(char *)&D_0072C850 == 0) {
        D_0072CC60 = &enemy_ActionListener_vtable;
        *(char *)&D_0072C850 = 1;
    }
    entry61C = member62C;
    if (member62C == NULL) {
        entry61C = &D_0072CC60;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x61C) = entry61C;
    void *link638 = self + 0x638;
    if (*(char *)&D_0072C8A8 == 0) {
        D_0072C9F0 = &enemy_ActionTracer_vtable;
        *(char *)&D_0072C8A8 = 1;
    }
    entry640 = member734;
    if (member734 == NULL) {
        entry640 = &D_0072C9F0;
    }
    M2C_FIELD(self, void **, 0x638) = member614;
    M2C_FIELD(self, M2C_UNK ***, 0x640) = entry640;
    M2C_FIELD(M2C_FIELD(self, void **, 0x614), M2C_UNK (**)(void *, void *), 0x34)(member614, link638);
    member680 = (M2C_UNK **)(self + 0x680);
    if (*(char *)&D_0072C868 == 0) {
        D_0072CB18 = &enemy_ActionListener_vtable;
        *(char *)&D_0072C868 = 1;
    }
    entry658 = member680;
    if (member680 == NULL) {
        entry658 = &D_0072CB18;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x658) = entry658;
    if (*(char *)&D_0072C8A8 == 0) {
        D_0072C9F0 = &enemy_ActionTracer_vtable;
        *(char *)&D_0072C8A8 = 1;
    }
    entry694 = member734;
    if (member734 == NULL) {
        entry694 = &D_0072C9F0;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x694) = entry694;
    M2C_FIELD(self, void **, 0x68C) = member650b;
    M2C_FIELD(M2C_FIELD(self, void **, 0x650), M2C_UNK (**)(void *, void *), 0x34)(member650b, member68C);
    member6F0 = (M2C_UNK **)(self + 0x6F0);
    if (*(char *)&D_0072C878 == 0) {
        D_0072CBE0 = &enemy_ActionListener_vtable;
        *(char *)&D_0072C878 = 1;
    }
    entry6A8 = member6F0;
    if (member6F0 == NULL) {
        entry6A8 = &D_0072CBE0;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x6A8) = entry6A8;
    void *link6FC = self + 0x6FC;
    if (*(char *)&D_0072C8A8 == 0) {
        D_0072C9F0 = &enemy_ActionTracer_vtable;
        *(char *)&D_0072C8A8 = 1;
    }
    entry704 = member734;
    if (member734 == NULL) {
        entry704 = &D_0072C9F0;
    }
    M2C_FIELD(self, void **, 0x6FC) = member6A0;
    M2C_FIELD(self, M2C_UNK ***, 0x704) = entry704;
    M2C_FIELD(M2C_FIELD(self, void **, 0x6A0), M2C_UNK (**)(void *, void *), 0x34)(member6A0, link6FC);
    member71C = (M2C_UNK **)(self + 0x71C);
    if (*(char *)&D_0072C900 == 0) {
        D_0072CC68 = &enemy_ActionListener_vtable;
        *(char *)&D_0072C900 = 1;
    }
    entry70C = member71C;
    if (member71C == NULL) {
        entry70C = &D_0072CC68;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x70C) = entry70C;
    void *link728 = self + 0x728;
    if (*(char *)&D_0072C8A8 == 0) {
        D_0072C9F0 = &enemy_ActionTracer_vtable;
        *(char *)&D_0072C8A8 = 1;
    }
    entry730 = member734;
    if (member734 == NULL) {
        entry730 = &D_0072C9F0;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x730) = entry730;
    M2C_FIELD(self, void **, 0x728) = member708;
    M2C_FIELD(M2C_FIELD(self, void **, 0x708), M2C_UNK (**)(void *, void *), 0x34)(member708, link728);
}
