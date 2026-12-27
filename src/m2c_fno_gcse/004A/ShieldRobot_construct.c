#include "common.h"
#include "m2c_macros.h"

void ClutAnimation_construct(void *);
void enemy_Timer_construct(void *);
void enemy_Move_construct(void *);
void enemy_Anim_construct(void *);
void enemy_Flash_construct(void *);
void enemy_Knockback_construct(void *);
void Matrix_construct(void *);
void boss_HitHistory_construct(void *);
M2C_UNK **enemy_ActionMachine_initialState(void);
void Zenmai_construct(void *);
void NavMover_construct(void *);
M2C_UNK **shield_Machine_initialState(void);
void shield_Machine_setTracer(void *, M2C_UNK **);
void enemy_Shield_construct(void *, void *);
extern s64 D_006A2F28;
extern M2C_UNK enemy_SignalHandler_vtable;
extern M2C_UNK enemy_MoveGuide_vtable;
extern M2C_UNK enemy_ActionListener_vtable;
extern M2C_UNK enemy_ActionLogTracer_vtable;
extern M2C_UNK enemy_ActionTracer_vtable;
extern M2C_UNK shield_LogTracer_vtable;
extern M2C_UNK ShieldRobot_vtable;
extern M2C_UNK ShieldRobotShoot_vtable;
extern M2C_UNK ShieldRobotTurn_vtable;
extern M2C_UNK ShieldRobotWallListener_vtable;
extern M2C_UNK ShieldRobotPlayerInReach_vtable;
extern M2C_UNK ShieldRobotPlayerSeen_vtable;
extern M2C_UNK ShieldRobotKnockbackEnd_vtable;
extern M2C_UNK ShieldRobotFlashEnd_vtable;
extern M2C_UNK ShieldRobotCommands_vtable;
extern M2C_UNK ShieldRobotAnimEnd_vtable;
extern M2C_UNK ShieldRobotRetreatGuide_vtable;
extern M2C_UNK ShieldRobotMoveGuide_vtable;
extern M2C_UNK ShieldRobotMoveEnd_vtable;
extern M2C_UNK ShieldRobotTimerEnd_vtable;
extern s8 D_0072C830;
extern s8 D_0072C840;
extern s8 D_0072C850;
extern s8 D_0072C878;
extern s8 D_0072C8A8;
extern s8 D_0072C8C0;
extern s8 D_0072C8E0;
extern s8 D_0072C900;
extern M2C_UNK *D_0072C998;
extern M2C_UNK *D_0072C9F0;
extern M2C_UNK *D_0072CA40;
extern M2C_UNK *D_0072CAF8;
extern M2C_UNK *D_0072CB10;
extern M2C_UNK *D_0072CBE0;
extern M2C_UNK *D_0072CC60;
extern M2C_UNK *D_0072CC68;

/* The current pointer follows the call in EnemyEntity_zak_shi_nrm_construct. The link names are provisional.
 * Each member receives the address of its link through the virtual call at offset 0x34. */
/* matching device: -fno-gcse keeps the spilled member pointers in their original stack slots. */
void ShieldRobot_construct(void *self, void **current)
{
    f32 zero = 0.0f;
    void *member54C;
    void *member580;
    void *member5E8;
    void *link608;
    M2C_UNK **member64C;
    M2C_UNK **member450;
    M2C_UNK **member45C;
    M2C_UNK **member4E0;
    M2C_UNK **member4EC;
    M2C_UNK **member52C;
    M2C_UNK **member538;
    M2C_UNK **member564;
    M2C_UNK **member5D0;
    M2C_UNK **member5FC;
    M2C_UNK **entry630;
    M2C_UNK **entry648;
    M2C_UNK **entry46C;
    M2C_UNK **entry4FC;
    M2C_UNK **entry548;
    M2C_UNK **entry578;
    M2C_UNK **entry5E4;
    M2C_UNK **entry610;
    M2C_UNK **entry5EC;
    M2C_UNK **entry410;
    M2C_UNK **entry414;
    M2C_UNK **entry4A0;
    M2C_UNK **entry4A4;
    M2C_UNK **entry514;
    M2C_UNK **entry518;
    M2C_UNK **entry554;
    M2C_UNK **entry588;
    s128 empty;
    M2C_UNK **handler;
    s32 remaining;
    s64 serial;
    void *member500;
    void *member8E0;
    void *member3E0;
    void *member470;
    void *member614;
    void *member634;
    /* matching device: the loop cursor occupies s0 while s2 counts down. */
    register void *cursor asm("s0");
    void *next_member;

    M2C_FIELD(self, s32 *, 4) = 0;
    M2C_FIELD(self, M2C_UNK **, 0) = &ShieldRobot_vtable;
    member3E0 = self + 0x3E0;
    M2C_FIELD(self, s32 *, 8) = 0;
    M2C_FIELD(self, s32 *, 0xC) = 0;
    M2C_FIELD(self, s32 *, 0x10) = 0;
    Matrix_construct(self + 0x20);
    M2C_FIELD(self, s32 *, 0x70) = 0;
    M2C_FIELD(self, s32 *, 0x74) = 0;
    boss_HitHistory_construct(self + 0x80);

    serial = D_006A2F28++;
    M2C_FIELD(self, f32 *, 0x330) = zero;
    empty = ((s128)0);
    M2C_FIELD(self, s128 *, 0x310) = empty;
    M2C_FIELD(self, s128 *, 0x320) = empty;
    M2C_FIELD(self, s128 *, 0x340) = empty;
    M2C_FIELD(self, s64 *, 0x350) = serial;
    NavMover_construct(self + 0x360);
    M2C_FIELD(self, s32 *, 0x3D4) = (s32)current;
    M2C_FIELD(self, M2C_UNK **, 0x3D0) = &ShieldRobotWallListener_vtable;
    enemy_Move_construct(member3E0);
    M2C_FIELD(self, s32 *, 0x454) = (s32)current;
    M2C_FIELD(self, s32 *, 0x458) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x450) = &ShieldRobotMoveEnd_vtable;
    M2C_FIELD(self, s32 *, 0x460) = (s32)current;
    M2C_FIELD(self, M2C_UNK **, 0x45C) = &ShieldRobotMoveGuide_vtable;
    M2C_FIELD(self, void **, 0x464) = NULL;
    if (D_0072C8A8 == 0) {
        D_0072C9F0 = &enemy_ActionTracer_vtable;
        D_0072C8A8 = 1;
    }
    member470 = self + 0x470;
    M2C_FIELD(self, M2C_UNK ***, 0x46C) = &D_0072C9F0;
    M2C_FIELD(self, s32 *, 0x468) = (s32)enemy_ActionMachine_initialState();
    enemy_Move_construct(member470);
    M2C_FIELD(self, M2C_UNK **, 0x4E0) = &ShieldRobotMoveEnd_vtable;
    M2C_FIELD(self, s32 *, 0x4E4) = (s32)current;
    M2C_FIELD(self, M2C_UNK **, 0x4EC) = &ShieldRobotRetreatGuide_vtable;
    M2C_FIELD(self, s32 *, 0x4E8) = 0;
    M2C_FIELD(self, s32 *, 0x4F0) = (s32)current;
    M2C_FIELD(self, void **, 0x4F4) = NULL;
    if (D_0072C8A8 == 0) {
        D_0072C8A8 = 1;
        D_0072C9F0 = &enemy_ActionTracer_vtable;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x4FC) = &D_0072C9F0;
    member500 = self + 0x500;
    M2C_FIELD(self, s32 *, 0x4F8) = (s32)enemy_ActionMachine_initialState();
    enemy_Anim_construct(member500);
    M2C_FIELD(self, s32 *, 0x530) = (s32)current;
    M2C_FIELD(self, s32 *, 0x534) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x52C) = &ShieldRobotAnimEnd_vtable;
    M2C_FIELD(self, s32 *, 0x53C) = (s32)current;
    M2C_FIELD(self, void **, 0x540) = NULL;
    M2C_FIELD(self, M2C_UNK **, 0x538) = &ShieldRobotCommands_vtable;
    if (D_0072C8A8 == 0) {
        D_0072C8A8 = 1;
        D_0072C9F0 = &enemy_ActionTracer_vtable;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x548) = &D_0072C9F0;
    member54C = self + 0x54C;
    M2C_FIELD(self, s32 *, 0x544) = (s32)enemy_ActionMachine_initialState();
    enemy_Flash_construct(member54C);
    M2C_FIELD(self, s32 *, 0x568) = (s32)current;
    M2C_FIELD(self, s32 *, 0x56C) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x564) = &ShieldRobotFlashEnd_vtable;
    M2C_FIELD(self, void **, 0x570) = NULL;
    if (D_0072C8A8 == 0) {
        D_0072C8A8 = 1;
        D_0072C9F0 = &enemy_ActionTracer_vtable;
    }
    next_member = self + 0x580;
    M2C_FIELD(self, M2C_UNK ***, 0x578) = &D_0072C9F0;
    member580 = next_member;
    M2C_FIELD(self, s32 *, 0x574) = (s32)enemy_ActionMachine_initialState();
    enemy_Knockback_construct(member580);
    M2C_FIELD(self, s32 *, 0x5D4) = (s32)current;
    M2C_FIELD(self, s32 *, 0x5D8) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x5D0) = &ShieldRobotKnockbackEnd_vtable;
    M2C_FIELD(self, void **, 0x5DC) = NULL;
    if (D_0072C8A8 == 0) {
        D_0072C8A8 = 1;
        D_0072C9F0 = &enemy_ActionTracer_vtable;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x5E4) = &D_0072C9F0;
    member5E8 = self + 0x5E8;
    link608 = self + 0x608;
    M2C_FIELD(self, s32 *, 0x5E0) = (s32)enemy_ActionMachine_initialState();
    enemy_Timer_construct(member5E8);
    M2C_FIELD(self, s32 *, 0x600) = (s32)current;
    M2C_FIELD(self, s32 *, 0x604) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x5FC) = &ShieldRobotTimerEnd_vtable;
    M2C_FIELD(self, void **, 0x608) = NULL;
    if (D_0072C8A8 == 0) {
        D_0072C8A8 = 1;
        D_0072C9F0 = &enemy_ActionTracer_vtable;
    }
    M2C_FIELD(link608, M2C_UNK ***, 8) = &D_0072C9F0;
    handler = enemy_ActionMachine_initialState();
    M2C_FIELD(link608, void **, 4) = (void *)handler;
    M2C_FIELD(self, s32 *, 0x618) = (s32)current;
    M2C_FIELD(self, M2C_UNK **, 0x614) = &ShieldRobotShoot_vtable;
    M2C_FIELD(self, void **, 0x628) = NULL;
    if (D_0072C8A8 == 0) {
        D_0072C8A8 = 1;
        D_0072C9F0 = &enemy_ActionTracer_vtable;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x630) = &D_0072C9F0;
    M2C_FIELD(self, s32 *, 0x62C) = (s32)enemy_ActionMachine_initialState();
    M2C_FIELD(self, s32 *, 0x638) = (s32)current;
    M2C_FIELD(self, M2C_UNK **, 0x634) = &ShieldRobotTurn_vtable;
    M2C_FIELD(self, void **, 0x640) = NULL;
    if (D_0072C8A8 == 0) {
        D_0072C8A8 = 1;
        D_0072C9F0 = &enemy_ActionTracer_vtable;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x648) = &D_0072C9F0;
    cursor = self + 0x7B0;
    M2C_FIELD(self, s32 *, 0x644) = (s32)enemy_ActionMachine_initialState();

    M2C_FIELD(self, M2C_UNK **, 0x64C) = &enemy_ActionLogTracer_vtable;
    M2C_FIELD(self, s8 *, 0x664) = 1;
    M2C_FIELD(self, void **, 0x650) = (void *) (self + 8);
    M2C_FIELD(self, s8 *, 0x6C8) = 1;
    M2C_FIELD(self, M2C_UNK **, 0x67C) = &ShieldRobotPlayerSeen_vtable;
    M2C_FIELD(self, s32 *, 0x680) = (s32)current;
    M2C_FIELD(self, s32 *, 0x688) = (s32)current;
    M2C_FIELD(self, f32 *, 0x654) = zero;
    M2C_FIELD(self, f32 *, 0x658) = zero;
    M2C_FIELD(self, M2C_UNK **, 0x684) = &ShieldRobotPlayerInReach_vtable;
    remaining = 0;
    M2C_FIELD(self, f32 *, 0x65C) = zero;
    M2C_FIELD(self, f32 *, 0x668) = zero;
    M2C_FIELD(self, f32 *, 0x66C) = zero;
    M2C_FIELD(self, s8 *, 0x670) = 0;
    M2C_FIELD(self, s8 *, 0x671) = 0;
    M2C_FIELD(self, s32 *, 0x674) = 0;
    M2C_FIELD(self, s8 *, 0x678) = 0;
    M2C_FIELD(self, s32 *, 0x68C) = 0;
    M2C_FIELD(self, s32 *, 0x6B0) = 0;

    Matrix_construct(self + 0x6F0);
    Matrix_construct(self + 0x730);
    Matrix_construct(self + 0x770);
    /* matching device: keep the loop cursor in its assigned register. */
    __asm__("" : "+r"(cursor));
    do {
        remaining -= 1;
        Zenmai_construct(cursor);
        cursor += 0xD0;
    } while (remaining != -1);

    member8E0 = self + 0x8E0;
    ClutAnimation_construct(self + 0x880);
    M2C_FIELD(self, s32 *, 0x8E0) = 0;
    shield_Machine_setTracer(member8E0, NULL);
    M2C_FIELD(self, s32 *, 0x8E4) = (s32)shield_Machine_initialState();
    enemy_Shield_construct(self + 0x8F0, member8E0);
    M2C_FIELD(self, void **, 0xCC4) = (void *) (self + 0x8F8);
    M2C_FIELD(self, M2C_UNK **, 0xCC0) = &shield_LogTracer_vtable;
    shield_Machine_setTracer(member8E0, (M2C_UNK **)(self + 0xCC0));
    M2C_FIELD(self, s32 *, 0xCD0) = 0;
    M2C_FIELD(self, s32 *, 0xCD4) = 0;

    /* Select the member entries and connect the links. */
    member450 = self + 0x450;
    if (D_0072C8C0 == 0) {
        D_0072CA40 = &enemy_ActionListener_vtable;
        D_0072C8C0 = 1;
    }
    entry410 = member450;
    if (member450 == NULL) {
        entry410 = &D_0072CA40;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x410) = entry410;
    member45C = self + 0x45C;
    if (D_0072C830 == 0) {
        D_0072C998 = &enemy_MoveGuide_vtable;
        D_0072C830 = 1;
    }
    entry414 = member45C;
    if (member45C == NULL) {
        entry414 = &D_0072C998;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x414) = entry414;
    void *link464 = self + 0x464;
    member64C = self + 0x64C;
    if (D_0072C8A8 == 0) {
        D_0072C9F0 = &enemy_ActionTracer_vtable;
        D_0072C8A8 = 1;
    }
    entry46C = member64C;
    if (member64C == NULL) {
        entry46C = &D_0072C9F0;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x46C) = entry46C;
    M2C_FIELD(self, void **, 0x464) = member3E0;
    M2C_FIELD(M2C_FIELD(self, void **, 0x3E0), M2C_UNK (**)(void *, void *), 0x34)(member3E0, link464);

    member4E0 = self + 0x4E0;
    if (D_0072C8C0 == 0) {
        D_0072CA40 = &enemy_ActionListener_vtable;
        D_0072C8C0 = 1;
    }
    entry4A0 = member4E0;
    if (member4E0 == NULL) {
        entry4A0 = &D_0072CA40;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x4A0) = entry4A0;
    member4EC = self + 0x4EC;
    if (D_0072C830 == 0) {
        D_0072C998 = &enemy_MoveGuide_vtable;
        D_0072C830 = 1;
    }
    entry4A4 = member4EC;
    if (member4EC == NULL) {
        entry4A4 = &D_0072C998;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x4A4) = entry4A4;
    void *link4F4 = self + 0x4F4;
    if (D_0072C8A8 == 0) {
        D_0072C9F0 = &enemy_ActionTracer_vtable;
        D_0072C8A8 = 1;
    }
    entry4FC = member64C;
    if (member64C == NULL) {
        entry4FC = &D_0072C9F0;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x4FC) = entry4FC;
    M2C_FIELD(self, void **, 0x4F4) = member470;
    M2C_FIELD(M2C_FIELD(self, void **, 0x470), M2C_UNK (**)(void *, void *), 0x34)(member470, link4F4);

    member52C = self + 0x52C;
    if (D_0072C840 == 0) {
        D_0072CAF8 = &enemy_ActionListener_vtable;
        D_0072C840 = 1;
    }
    entry514 = member52C;
    if (member52C == NULL) {
        entry514 = &D_0072CAF8;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x514) = entry514;
    member538 = self + 0x538;
    if (D_0072C8E0 == 0) {
        D_0072CB10 = &enemy_SignalHandler_vtable;
        D_0072C8E0 = 1;
    }
    entry518 = member538;
    if (member538 == NULL) {
        entry518 = &D_0072CB10;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x518) = entry518;
    void *link540 = self + 0x540;
    if (D_0072C8A8 == 0) {
        D_0072C9F0 = &enemy_ActionTracer_vtable;
        D_0072C8A8 = 1;
    }
    entry548 = member64C;
    if (member64C == NULL) {
        entry548 = &D_0072C9F0;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x548) = entry548;
    M2C_FIELD(self, void **, 0x540) = member500;
    M2C_FIELD(M2C_FIELD(self, void **, 0x500), M2C_UNK (**)(void *, void *), 0x34)(member500, link540);

    s32 active = 1;
    M2C_FIELD(self, s8 *, 0x529) = active;
    member564 = self + 0x564;
    if (D_0072C850 == 0) {
        D_0072CC60 = &enemy_ActionListener_vtable;
        D_0072C850 = 1;
    }
    entry554 = member564;
    if (member564 == NULL) {
        entry554 = &D_0072CC60;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x554) = entry554;
    void *link570 = self + 0x570;
    if (D_0072C8A8 == 0) {
        D_0072C9F0 = &enemy_ActionTracer_vtable;
        D_0072C8A8 = 1;
    }
    entry578 = member64C;
    if (member64C == NULL) {
        entry578 = &D_0072C9F0;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x578) = entry578;
    M2C_FIELD(self, void **, 0x570) = member54C;
    M2C_FIELD(M2C_FIELD(self, void **, 0x54C), M2C_UNK (**)(void *, void *), 0x34)(member54C, link570);

    member5D0 = self + 0x5D0;
    if (D_0072C878 == 0) {
        D_0072CBE0 = &enemy_ActionListener_vtable;
        D_0072C878 = 1;
    }
    entry588 = member5D0;
    if (member5D0 == NULL) {
        entry588 = &D_0072CBE0;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x588) = entry588;
    void *link5DC = self + 0x5DC;
    if (D_0072C8A8 == 0) {
        D_0072C9F0 = &enemy_ActionTracer_vtable;
        D_0072C8A8 = 1;
    }
    entry5E4 = member64C;
    if (member64C == NULL) {
        entry5E4 = &D_0072C9F0;
    }
    M2C_FIELD(self, void **, 0x5DC) = member580;
    M2C_FIELD(self, M2C_UNK ***, 0x5E4) = entry5E4;
    M2C_FIELD(M2C_FIELD(self, void **, 0x580), M2C_UNK (**)(void *, void *), 0x34)(member580, link5DC);

    member5FC = self + 0x5FC;
    if (D_0072C900 == 0) {
        D_0072CC68 = &enemy_ActionListener_vtable;
        D_0072C900 = 1;
    }
    entry5EC = member5FC;
    if (member5FC == NULL) {
        entry5EC = &D_0072CC68;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x5EC) = entry5EC;
    if (D_0072C8A8 == 0) {
        D_0072C9F0 = &enemy_ActionTracer_vtable;
        D_0072C8A8 = 1;
    }
    entry610 = member64C;
    if (member64C == NULL) {
        entry610 = &D_0072C9F0;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x610) = entry610;
    M2C_FIELD(self, void **, 0x608) = member5E8;
    M2C_FIELD(M2C_FIELD(self, void **, 0x5E8), M2C_UNK (**)(void *, void *), 0x34)(member5E8, link608);

    void *link628 = self + 0x628;
    if (D_0072C8A8 == 0) {
        D_0072C9F0 = &enemy_ActionTracer_vtable;
        D_0072C8A8 = 1;
    }
    entry630 = member64C;
    if (member64C == NULL) {
        entry630 = &D_0072C9F0;
    }
    member614 = self + 0x614;
    M2C_FIELD(self, void **, 0x628) = member614;
    M2C_FIELD(self, M2C_UNK ***, 0x630) = entry630;
    M2C_FIELD(M2C_FIELD(self, M2C_UNK **, 0x614), M2C_UNK (**)(void *, void *), 0x34)(member614, link628);

    void *link640 = self + 0x640;
    if (D_0072C8A8 == 0) {
        D_0072C9F0 = &enemy_ActionTracer_vtable;
        D_0072C8A8 = 1;
    }
    entry648 = member64C;
    if (member64C == NULL) {
        entry648 = &D_0072C9F0;
    }
    member634 = self + 0x634;
    M2C_FIELD(self, M2C_UNK ***, 0x648) = entry648;
    M2C_FIELD(self, void **, 0x640) = member634;
    M2C_FIELD(M2C_FIELD(self, M2C_UNK **, 0x634), M2C_UNK (**)(void *, void *), 0x34)(member634, link640);
}
