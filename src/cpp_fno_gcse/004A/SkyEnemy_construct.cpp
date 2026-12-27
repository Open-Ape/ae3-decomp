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
void Matrix_construct(void *);
void boss_HitHistory_construct(void *);
M2C_UNK **enemy_ActionMachine_initialState(void);
void Zenmai_construct(void *);
void NavFlyer_construct(void *);
extern s64 D_006A2F28;
extern M2C_UNK SkyEnemy_vtable;
extern M2C_UNK D_006A6388;
extern M2C_UNK SkyPlayerInReach_vtable;
extern M2C_UNK SkyPlayerSeen_vtable;
extern M2C_UNK SkyKnockbackEnd_vtable;
extern M2C_UNK SkyVibrationEnd_vtable;
extern M2C_UNK SkyFlashEnd_vtable;
extern M2C_UNK D_006A6400;
extern M2C_UNK SkyAnimEnd_vtable;
extern M2C_UNK SkySpinEnd_vtable;
extern M2C_UNK SkyJumpEnd_vtable;
extern M2C_UNK SkyMoveGuide_vtable;
extern M2C_UNK SkyMoveEnd_vtable;
extern M2C_UNK SkyTimerEnd_vtable;
extern M2C_UNK SkyEnemyPart_vtable;
extern M2C_UNK enemy_SignalHandler_vtable;
extern M2C_UNK enemy_MoveGuide_vtable;
extern M2C_UNK enemy_ActionListener_vtable;
extern M2C_UNK enemy_ActionLogTracer_vtable;
extern M2C_UNK enemy_ActionTracer_vtable;
extern M2C_UNK SkyHangerPart_vtable;
extern s8 D_0072C830;
extern s8 D_0072C840;
extern s8 D_0072C850;
extern s8 D_0072C868;
extern s8 D_0072C878;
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
extern M2C_UNK *D_0072CB10;
extern M2C_UNK *D_0072CB18;
extern M2C_UNK *D_0072CB88;
extern M2C_UNK *D_0072CBE0;
extern M2C_UNK *D_0072CC60;
extern M2C_UNK *D_0072CC68;

}

struct Place {};
inline void *operator new(unsigned int, void *p, Place) { return p; }

/* matching device: the owner is a const member set by its constructor, so the
 * compiler keeps its store behind the register saves. */
struct Owner {
    const s32 current;
    Owner(s32 value) : current(value) {}
};

extern "C" void SkyEnemy_construct(char *arg0, s32 arg1) {
    f32 zero = 0.0f;
    void *sp0;
    void *sp4;
    void *sp8;
    void *spC;
    void *sp10;
    M2C_UNK **temp_s1;
    M2C_UNK **temp_t5;
    M2C_UNK **temp_t5_10;
    M2C_UNK **temp_t5_2;
    M2C_UNK **temp_t5_3;
    M2C_UNK **temp_t5_4;
    M2C_UNK **temp_t5_5;
    M2C_UNK **temp_t5_6;
    M2C_UNK **temp_t5_7;
    M2C_UNK **temp_t5_8;
    M2C_UNK **temp_t5_9;
    M2C_UNK **var_t6_10;
    M2C_UNK **var_t6_11;
    M2C_UNK **var_t6_4;
    M2C_UNK **var_t6_5;
    M2C_UNK **var_t6_6;
    M2C_UNK **var_t6_7;
    M2C_UNK **var_t6_8;
    M2C_UNK **var_t6_9;
    M2C_UNK **var_t7_10;
    M2C_UNK **var_t7_11;
    M2C_UNK **var_t7_2;
    M2C_UNK **var_t7_3;
    M2C_UNK **var_t7_4;
    M2C_UNK **var_t7_5;
    M2C_UNK **var_t7_6;
    M2C_UNK **var_t7_7;
    M2C_UNK **var_t7_8;
    M2C_UNK **var_t7_9;
    s128 temp_t4;
    s32 var_t5_3;
    s32 *var_s1_2;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_t5;
    s32 var_t5_2;
    s64 temp_t6;
    char *temp_fp;
    char *temp_s5;
    char *temp_s6;
    char *temp_s7;
    char *var_s1;
    char *var_t6;
    char *var_t6_2;
    char *var_t6_3;
    char *var_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &SkyEnemy_vtable;
    temp_s7 = arg0 + 0x4C0;
    M2C_FIELD(arg0, M2C_UNK **, 8) = &SkyEnemyPart_vtable;
    new (arg0 + 0xC, Place()) Owner(arg1);
    M2C_FIELD(arg0, s32 *, 4) = 0;
    EnemyDebris_construct(arg0 + 0x10);
    M2C_FIELD(arg0, s32 *, 0x1C) = arg1;
    M2C_FIELD(arg0, s32 *, 0x20) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0x18) = &SkyHangerPart_vtable;
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    M2C_FIELD(arg0, s32 *, 0x28) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
    Matrix_construct(arg0 + 0x40);
    M2C_FIELD(arg0, s32 *, 0x90) = 0;
    M2C_FIELD(arg0, s32 *, 0x94) = 0;
    M2C_FIELD(arg0, s32 *, 0x14C) = 0;
    M2C_FIELD(arg0, s32 *, 0x150) = 0;
    M2C_FIELD(arg0, s32 *, 0x154) = 0;
    M2C_FIELD(arg0, s32 *, 0x158) = 0;
    M2C_FIELD(arg0, s32 *, 0x15C) = 0;
    boss_HitHistory_construct(arg0 + 0x160);
    temp_t6 = D_006A2F28++;
    M2C_FIELD(arg0, f32 *, 0x410) = zero;
    temp_t4 = ((s128)0);
    M2C_FIELD(arg0, s128 *, 0x3F0) = temp_t4;
    M2C_FIELD(arg0, s128 *, 0x400) = temp_t4;
    M2C_FIELD(arg0, s128 *, 0x420) = temp_t4;
    M2C_FIELD(arg0, s64 *, 0x430) = temp_t6;
    NavFlyer_construct(arg0 + 0x440);
    M2C_FIELD(arg0, s32 *, 0x4B4) = arg1;
    M2C_FIELD(arg0, M2C_UNK **, 0x4B0) = &D_006A6388;
    enemy_Move_construct(temp_s7);
    M2C_FIELD(arg0, s32 *, 0x534) = arg1;
    M2C_FIELD(arg0, s32 *, 0x538) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0x530) = &SkyMoveEnd_vtable;
    M2C_FIELD(arg0, s32 *, 0x540) = arg1;
    M2C_FIELD(arg0, void **, 0x544) = NULL;
    M2C_FIELD(arg0, M2C_UNK **, 0x53C) = &SkyMoveGuide_vtable;
    if (D_0072C8A8 == 0) {
        D_0072C9F0 = &enemy_ActionTracer_vtable;
        D_0072C8A8 = 1;
    }
    temp_s5 = arg0 + 0x550;
    M2C_FIELD(arg0, M2C_UNK ***, 0x54C) = &D_0072C9F0;
    M2C_FIELD(arg0, s32 *, 0x548) = (s32)enemy_ActionMachine_initialState();
    enemy_Jump_construct(temp_s5);
    M2C_FIELD(arg0, s32 *, 0x57C) = arg1;
    M2C_FIELD(arg0, s32 *, 0x580) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0x578) = &SkyJumpEnd_vtable;
    M2C_FIELD(arg0, void **, 0x584) = NULL;
    if (D_0072C8A8 == 0) {
        D_0072C8A8 = 1;
        D_0072C9F0 = &enemy_ActionTracer_vtable;
    }
    M2C_FIELD(arg0, M2C_UNK ***, 0x58C) = &D_0072C9F0;
    temp_s6 = arg0 + 0x590;
    M2C_FIELD(arg0, s32 *, 0x588) = (s32)enemy_ActionMachine_initialState();
    enemy_Spin_construct(temp_s6);
    M2C_FIELD(arg0, s32 *, 0x624) = arg1;
    M2C_FIELD(arg0, s32 *, 0x628) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0x620) = &SkySpinEnd_vtable;
    M2C_FIELD(arg0, void **, 0x62C) = NULL;
    if (D_0072C8A8 == 0) {
        D_0072C8A8 = 1;
        D_0072C9F0 = &enemy_ActionTracer_vtable;
    }
    M2C_FIELD(arg0, M2C_UNK ***, 0x634) = &D_0072C9F0;
    temp_fp = arg0 + 0x638;
    M2C_FIELD(arg0, s32 *, 0x630) = (s32)enemy_ActionMachine_initialState();
    enemy_Anim_construct(temp_fp);
    M2C_FIELD(arg0, s32 *, 0x668) = arg1;
    M2C_FIELD(arg0, s32 *, 0x66C) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0x664) = &SkyAnimEnd_vtable;
    M2C_FIELD(arg0, s32 *, 0x674) = arg1;
    M2C_FIELD(arg0, void **, 0x678) = NULL;
    M2C_FIELD(arg0, M2C_UNK **, 0x670) = &D_006A6400;
    if (D_0072C8A8 == 0) {
        D_0072C8A8 = 1;
        D_0072C9F0 = &enemy_ActionTracer_vtable;
    }
    M2C_FIELD(arg0, M2C_UNK ***, 0x680) = &D_0072C9F0;
    sp0 = arg0 + 0x684;
    M2C_FIELD(arg0, s32 *, 0x67C) = (s32)enemy_ActionMachine_initialState();
    enemy_Flash_construct(sp0);
    M2C_FIELD(arg0, s32 *, 0x6A0) = arg1;
    M2C_FIELD(arg0, s32 *, 0x6A4) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0x69C) = &SkyFlashEnd_vtable;
    M2C_FIELD(arg0, void **, 0x6A8) = NULL;
    if (D_0072C8A8 == 0) {
        D_0072C8A8 = 1;
        D_0072C9F0 = &enemy_ActionTracer_vtable;
    }
    var_t7 = arg0 + 0x6C0;
    M2C_FIELD(arg0, M2C_UNK ***, 0x6B0) = &D_0072C9F0;
    sp4 = var_t7;
    sp8 = arg0 + 0x6FC;
    M2C_FIELD(arg0, s32 *, 0x6AC) = (s32)enemy_ActionMachine_initialState();
    enemy_Vibration_construct(sp4);
    M2C_FIELD(arg0, s32 *, 0x6F4) = arg1;
    M2C_FIELD(arg0, s32 *, 0x6F8) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0x6F0) = &SkyVibrationEnd_vtable;
    M2C_FIELD(arg0, void **, 0x6FC) = NULL;
    if (D_0072C8A8 == 0) {
        D_0072C8A8 = 1;
        D_0072C9F0 = &enemy_ActionTracer_vtable;
    }
    spC = arg0 + 0x710;
    M2C_FIELD(sp8, M2C_UNK ***, 8) = &D_0072C9F0;
    M2C_FIELD(sp8, s32 *, 4) = (s32)enemy_ActionMachine_initialState();
    enemy_Knockback_construct(spC);
    M2C_FIELD(arg0, s32 *, 0x764) = arg1;
    M2C_FIELD(arg0, s32 *, 0x768) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0x760) = &SkyKnockbackEnd_vtable;
    M2C_FIELD(arg0, void **, 0x76C) = NULL;
    if (D_0072C8A8 == 0) {
        D_0072C8A8 = 1;
        D_0072C9F0 = &enemy_ActionTracer_vtable;
    }
    M2C_FIELD(arg0, M2C_UNK ***, 0x774) = &D_0072C9F0;
    sp10 = arg0 + 0x778;
    M2C_FIELD(arg0, s32 *, 0x770) = (s32)enemy_ActionMachine_initialState();
    enemy_Timer_construct(sp10);
    M2C_FIELD(arg0, s32 *, 0x790) = arg1;
    M2C_FIELD(arg0, s32 *, 0x794) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0x78C) = &SkyTimerEnd_vtable;
    M2C_FIELD(arg0, void **, 0x798) = NULL;
    if (D_0072C8A8 == 0) {
        D_0072C8A8 = 1;
        D_0072C9F0 = &enemy_ActionTracer_vtable;
    }
    M2C_FIELD(arg0, M2C_UNK ***, 0x7A0) = &D_0072C9F0;
    M2C_FIELD(arg0, s32 *, 0x79C) = (s32)enemy_ActionMachine_initialState();
    M2C_FIELD(arg0, f32 *, 0x7AC) = zero;
    M2C_FIELD(arg0, M2C_UNK **, 0x7A4) = &enemy_ActionLogTracer_vtable;
    M2C_FIELD(arg0, s8 *, 0x7BC) = 1;
    M2C_FIELD(arg0, void **, 0x7A8) = (void *) (arg0 + 0x2C);
    M2C_FIELD(arg0, s8 *, 0x828) = 1;
    M2C_FIELD(arg0, M2C_UNK **, 0x7D4) = &SkyPlayerSeen_vtable;
    M2C_FIELD(arg0, f32 *, 0x7B0) = zero;
    M2C_FIELD(arg0, f32 *, 0x7B4) = zero;
    M2C_FIELD(arg0, M2C_UNK **, 0x7DC) = &SkyPlayerInReach_vtable;
    M2C_FIELD(arg0, f32 *, 0x7C0) = zero;
    M2C_FIELD(arg0, f32 *, 0x7C4) = zero;
    M2C_FIELD(arg0, s8 *, 0x7C8) = 0;
    M2C_FIELD(arg0, s8 *, 0x7C9) = 0;
    M2C_FIELD(arg0, s32 *, 0x7CC) = 0;
    M2C_FIELD(arg0, s8 *, 0x7D0) = 0;
    M2C_FIELD(arg0, s32 *, 0x7D8) = arg1;
    M2C_FIELD(arg0, s32 *, 0x7E0) = arg1;
    M2C_FIELD(arg0, s32 *, 0x7E4) = 0;
    M2C_FIELD(arg0, s32 *, 0x7EC) = 0;
    Zenmai_construct(arg0 + 0x830);
    ClutAnimation_construct(arg0 + 0x900);
    ClutAnimation_construct(arg0 + 0x958);
    var_t6 = arg0 + 0x9B0;
    var_t5 = 1;
    do {
        M2C_FIELD(var_t6, s32 *, 0) = 0;
        var_t5 -= 1;
        M2C_FIELD(var_t6, s8 *, 9) = 0;
        var_t6 += 0x1C;
    } while (var_t5 != -1);
    var_t6_2 = arg0 + 0x9E8;
    var_t5_2 = 0;
    do {
        M2C_FIELD(var_t6_2, s32 *, 0) = 0;
        var_t5_2 -= 1;
        M2C_FIELD(var_t6_2, s8 *, 9) = 0;
        var_t6_2 += 0xC;
    } while (var_t5_2 != -1);
    var_s1 = arg0 + 0xA00;
    var_s2 = 0;
    do {
        M2C_FIELD(var_s1, s32 *, 0) = 0;
        var_s2 -= 1;
        Matrix_construct(var_s1 + 0x10);
        M2C_FIELD(var_s1, s32 *, 0x50) = 0;
        var_s1 += 0x60;
    } while (var_s2 != -1);
    var_s1_2 = (s32 *)(arg0 + 0xA60);
    var_s2_2 = 2;
    do {
        *var_s1_2 = 0;
        var_s2_2 -= 1;
        Matrix_construct(var_s1_2 + 4);
        var_s1_2 += 0x18;
    } while (var_s2_2 != -1);
    var_t6_3 = arg0 + 0xB80;
    var_t5_3 = 0;
    do {
        M2C_FIELD(var_t6_3, s32 *, 0) = 0;
        M2C_FIELD(var_t6_3, s16 *, 0x14) = -1;
        var_t5_3 -= 1;
        M2C_FIELD(var_t6_3, s16 *, 0x16) = -1;
        var_t6_3 += 0x18;
    } while (var_t5_3 != -1);
    M2C_FIELD(arg0, s16 *, 0xBC0) = var_t5_3;
    M2C_FIELD(arg0, s16 *, 0xBC2) = var_t5_3;
    /* matching device: finish both halfword stores before preparing the next guard. */
    asm("" : "+r"(arg0) : : "memory");
    temp_t5 = (M2C_UNK **)(arg0 + 0x530);

    if (D_0072C8C0 == 0) {
        D_0072CA40 = &enemy_ActionListener_vtable;
        D_0072C8C0 = 1;
    }
    var_t7_2 = temp_t5;
    if (temp_t5 == NULL) {
        var_t7_2 = &D_0072CA40;
    }
    M2C_FIELD(arg0, M2C_UNK ***, 0x4F0) = var_t7_2;
    temp_t5_2 = (M2C_UNK **)(arg0 + 0x53C);
    if (D_0072C830 == 0) {
        D_0072C998 = &enemy_MoveGuide_vtable;
        D_0072C830 = 1;
    }
    var_t7_3 = temp_t5_2;
    if (temp_t5_2 == NULL) {
        var_t7_3 = &D_0072C998;
    }
    M2C_FIELD(arg0, M2C_UNK ***, 0x4F4) = var_t7_3;
    void *link544 = arg0 + 0x544;
    temp_s1 = (M2C_UNK **)(arg0 + 0x7A4);
    if (D_0072C8A8 == 0) {
        D_0072C9F0 = &enemy_ActionTracer_vtable;
        D_0072C8A8 = 1;
    }
    var_t6_4 = temp_s1;
    if (temp_s1 == NULL) {
        var_t6_4 = &D_0072C9F0;
    }
    M2C_FIELD(arg0, M2C_UNK ***, 0x54C) = var_t6_4;
    M2C_FIELD(arg0, void **, 0x544) = temp_s7;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x4C0), M2C_UNK (**)(void *, void *), 0x34)(temp_s7, link544);
    temp_t5_3 = (M2C_UNK **)(arg0 + 0x578);
    if (D_0072C8E8 == 0) {
        D_0072CB88 = &enemy_ActionListener_vtable;
        D_0072C8E8 = 1;
    }
    var_t7_4 = temp_t5_3;
    if (temp_t5_3 == NULL) {
        var_t7_4 = &D_0072CB88;
    }
    M2C_FIELD(arg0, M2C_UNK ***, 0x558) = var_t7_4;
    void *link584 = arg0 + 0x584;
    if (D_0072C8A8 == 0) {
        D_0072C9F0 = &enemy_ActionTracer_vtable;
        D_0072C8A8 = 1;
    }
    var_t6_5 = temp_s1;
    if (temp_s1 == NULL) {
        var_t6_5 = &D_0072C9F0;
    }
    M2C_FIELD(arg0, M2C_UNK ***, 0x58C) = var_t6_5;
    M2C_FIELD(arg0, void **, 0x584) = temp_s5;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x550), M2C_UNK (**)(void *, void *), 0x34)(temp_s5, link584);
    temp_t5_4 = (M2C_UNK **)(arg0 + 0x620);
    if (D_0072C890 == 0) {
        D_0072C920 = &enemy_ActionListener_vtable;
        D_0072C890 = 1;
    }
    var_t7_5 = temp_t5_4;
    if (temp_t5_4 == NULL) {
        var_t7_5 = &D_0072C920;
    }
    M2C_FIELD(arg0, M2C_UNK ***, 0x598) = var_t7_5;
    void *link62C = arg0 + 0x62C;
    if (D_0072C8A8 == 0) {
        D_0072C9F0 = &enemy_ActionTracer_vtable;
        D_0072C8A8 = 1;
    }
    var_t6_6 = temp_s1;
    if (temp_s1 == NULL) {
        var_t6_6 = &D_0072C9F0;
    }
    M2C_FIELD(arg0, M2C_UNK ***, 0x634) = var_t6_6;
    M2C_FIELD(arg0, void **, 0x62C) = temp_s6;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x590), M2C_UNK (**)(void *, void *), 0x34)(temp_s6, link62C);
    temp_t5_5 = (M2C_UNK **)(arg0 + 0x664);
    if (D_0072C840 == 0) {
        D_0072CAF8 = &enemy_ActionListener_vtable;
        D_0072C840 = 1;
    }
    var_t7_6 = temp_t5_5;
    if (temp_t5_5 == NULL) {
        var_t7_6 = &D_0072CAF8;
    }
    M2C_FIELD(arg0, M2C_UNK ***, 0x64C) = var_t7_6;
    temp_t5_6 = (M2C_UNK **)(arg0 + 0x670);
    if (D_0072C8E0 == 0) {
        D_0072CB10 = &enemy_SignalHandler_vtable;
        D_0072C8E0 = 1;
    }
    var_t7_7 = temp_t5_6;
    if (temp_t5_6 == NULL) {
        var_t7_7 = &D_0072CB10;
    }
    M2C_FIELD(arg0, M2C_UNK ***, 0x650) = var_t7_7;
    void *link678 = arg0 + 0x678;
    if (D_0072C8A8 == 0) {
        D_0072C9F0 = &enemy_ActionTracer_vtable;
        D_0072C8A8 = 1;
    }
    var_t6_7 = temp_s1;
    if (temp_s1 == NULL) {
        var_t6_7 = &D_0072C9F0;
    }
    M2C_FIELD(arg0, M2C_UNK ***, 0x680) = var_t6_7;
    M2C_FIELD(arg0, void **, 0x678) = temp_fp;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x638), M2C_UNK (**)(void *, void *), 0x34)(temp_fp, link678);
    s32 active = 1;
    M2C_FIELD(arg0, s8 *, 0x661) = active;
    temp_t5_7 = (M2C_UNK **)(arg0 + 0x69C);
    if (D_0072C850 == 0) {
        D_0072CC60 = &enemy_ActionListener_vtable;
        D_0072C850 = 1;
    }
    var_t7_8 = temp_t5_7;
    if (temp_t5_7 == NULL) {
        var_t7_8 = &D_0072CC60;
    }
    M2C_FIELD(arg0, M2C_UNK ***, 0x68C) = var_t7_8;
    void *link6A8 = arg0 + 0x6A8;
    if (D_0072C8A8 == 0) {
        D_0072C9F0 = &enemy_ActionTracer_vtable;
        D_0072C8A8 = 1;
    }
    var_t6_8 = temp_s1;
    if (temp_s1 == NULL) {
        var_t6_8 = &D_0072C9F0;
    }
    M2C_FIELD(arg0, void **, 0x6A8) = sp0;
    M2C_FIELD(arg0, M2C_UNK ***, 0x6B0) = var_t6_8;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x684), M2C_UNK (**)(void *, void *), 0x34)(sp0, link6A8);
    temp_t5_8 = (M2C_UNK **)(arg0 + 0x6F0);
    if (D_0072C868 == 0) {
        D_0072CB18 = &enemy_ActionListener_vtable;
        D_0072C868 = 1;
    }
    var_t7_9 = temp_t5_8;
    if (temp_t5_8 == NULL) {
        var_t7_9 = &D_0072CB18;
    }
    M2C_FIELD(arg0, M2C_UNK ***, 0x6C8) = var_t7_9;
    if (D_0072C8A8 == 0) {
        D_0072C9F0 = &enemy_ActionTracer_vtable;
        D_0072C8A8 = 1;
    }
    var_t6_9 = temp_s1;
    if (temp_s1 == NULL) {
        var_t6_9 = &D_0072C9F0;
    }
    M2C_FIELD(arg0, M2C_UNK ***, 0x704) = var_t6_9;
    M2C_FIELD(arg0, void **, 0x6FC) = sp4;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x6C0), M2C_UNK (**)(void *, void *), 0x34)(sp4, sp8);
    temp_t5_9 = (M2C_UNK **)(arg0 + 0x760);
    if (D_0072C878 == 0) {
        D_0072CBE0 = &enemy_ActionListener_vtable;
        D_0072C878 = 1;
    }
    var_t7_10 = temp_t5_9;
    if (temp_t5_9 == NULL) {
        var_t7_10 = &D_0072CBE0;
    }
    M2C_FIELD(arg0, M2C_UNK ***, 0x718) = var_t7_10;
    void *link76C = arg0 + 0x76C;
    if (D_0072C8A8 == 0) {
        D_0072C9F0 = &enemy_ActionTracer_vtable;
        D_0072C8A8 = 1;
    }
    var_t6_10 = temp_s1;
    if (temp_s1 == NULL) {
        var_t6_10 = &D_0072C9F0;
    }
    M2C_FIELD(arg0, void **, 0x76C) = spC;
    M2C_FIELD(arg0, M2C_UNK ***, 0x774) = var_t6_10;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x710), M2C_UNK (**)(void *, void *), 0x34)(spC, link76C);
    temp_t5_10 = (M2C_UNK **)(arg0 + 0x78C);
    if (D_0072C900 == 0) {
        D_0072CC68 = &enemy_ActionListener_vtable;
        D_0072C900 = 1;
    }
    var_t7_11 = temp_t5_10;
    if (temp_t5_10 == NULL) {
        var_t7_11 = &D_0072CC68;
    }
    M2C_FIELD(arg0, M2C_UNK ***, 0x77C) = var_t7_11;
    void *link798 = arg0 + 0x798;
    if (D_0072C8A8 == 0) {
        D_0072C9F0 = &enemy_ActionTracer_vtable;
        D_0072C8A8 = 1;
    }
    var_t6_11 = temp_s1;
    if (temp_s1 == NULL) {
        var_t6_11 = &D_0072C9F0;
    }
    M2C_FIELD(arg0, M2C_UNK ***, 0x7A0) = var_t6_11;
    M2C_FIELD(arg0, void **, 0x798) = sp10;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x778), M2C_UNK (**)(void *, void *), 0x34)(sp10, link798);
}
