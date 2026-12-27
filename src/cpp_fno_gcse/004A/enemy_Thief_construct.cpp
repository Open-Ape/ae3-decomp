/* matching device: -fno-gcse keeps spilled link addresses in separate slots. */
/* Constructor of a larger object: header links, two matrices, then the named parts, their links and one loop element. */
#include "common.h"
#include "m2c_macros.h"

extern "C" {
void ClutAnimation_construct(void *);
void enemy_Timer_construct(void *);
void enemy_Move_construct(void *);
void enemy_Jump_construct(void *);
void enemy_Anim_construct(void *);
void enemy_Flash_construct(void *);
void enemy_Spin_construct(void *);
void enemy_Knockback_construct(void *);
void EnemyDebris_construct(void *);
void Matrix_construct(void *);
void boss_HitHistory_construct(void *);
M2C_UNK **enemy_ActionMachine_initialState(void);
void Zenmai_construct(void *);
void NavMover_construct(void *);
extern s64 D_006A2F28;
extern M2C_UNK enemy_SignalHandler_vtable;
extern M2C_UNK enemy_MoveGuide_vtable;
extern M2C_UNK enemy_ActionListener_vtable;
extern M2C_UNK enemy_ActionLogTracer_vtable;
extern M2C_UNK enemy_ActionTracer_vtable;
extern M2C_UNK enemy_Thief_vtable;
extern M2C_UNK ThiefWallListener_vtable;
extern M2C_UNK ThiefPlayerInReach_vtable;
extern M2C_UNK ThiefPlayerSeen_vtable;
extern M2C_UNK ThiefKnockbackEnd_vtable;
extern M2C_UNK ThiefFlashEnd_vtable;
extern M2C_UNK ThiefCommands_vtable;
extern M2C_UNK ThiefAnimEnd_vtable;
extern M2C_UNK ThiefSpinEnd_vtable;
extern M2C_UNK ThiefJumpEnd_vtable;
extern M2C_UNK ThiefMoveGuide_vtable;
extern M2C_UNK ThiefMoveEnd_vtable;
extern M2C_UNK ThiefTimerEnd_vtable;
extern M2C_UNK ThiefItemCatcher_vtable;
extern M2C_UNK ThiefEnemyPart_vtable;
/* Guards of the shared null links; each is tested and set through its first byte. */
extern s64 D_0072C830;
extern s64 D_0072C840;
extern s64 D_0072C850;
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
extern M2C_UNK *D_0072CB88;
extern M2C_UNK *D_0072CBE0;
extern M2C_UNK *D_0072CC60;
extern M2C_UNK *D_0072CC68;
}

typedef __SIZE_TYPE__ Size;
inline void *operator new(Size, void *p) { return p; }
/* The owner is a const member set by its constructor: such a store is ordered only against the register saves. */
struct Owner { const s32 value; Owner(s32 v) : value(v) {} };

extern "C" void enemy_Thief_construct(u8 *self, s32 current) {
    f32 zero = 0.0f;
    void *member5E4;
    void *member650b;
    void *member67C;
    void *member688;
    M2C_UNK **member6B4;
    M2C_UNK **member490;
    M2C_UNK **member49C;
    M2C_UNK **member4D8;
    M2C_UNK **member580;
    M2C_UNK **member5C4;
    M2C_UNK **member5D0;
    M2C_UNK **member5FC;
    M2C_UNK **member670;
    M2C_UNK **member69C;
    M2C_UNK **entry4AC;
    M2C_UNK **entry4EC;
    M2C_UNK **entry594;
    M2C_UNK **entry5E0;
    M2C_UNK **entry610;
    M2C_UNK **entry684;
    M2C_UNK **entry6B0;
    M2C_UNK **entry68C;
    M2C_UNK **entry450;
    M2C_UNK **entry454;
    M2C_UNK **entry4B8;
    M2C_UNK **entry4F8;
    M2C_UNK **entry5AC;
    M2C_UNK **entry5B0;
    M2C_UNK **entry5EC;
    M2C_UNK **entry628;
    s128 empty;
    s64 serial;
    void *member598;
    void *member4B0;
    void *member4F0;
    void *member420;
    void *member620;

    M2C_FIELD(self, M2C_UNK **, 0) = &enemy_Thief_vtable;
    member420 = self + 0x420;
    M2C_FIELD(self, M2C_UNK **, 8) = &ThiefEnemyPart_vtable;
    M2C_FIELD(self, M2C_UNK **, 0x14) = &ThiefItemCatcher_vtable;
    new (self + 0xC) Owner(current);
    new (self + 0x18) Owner(current);
    M2C_FIELD(self, s32 *, 4) = 0;
    M2C_FIELD(self, s32 *, 0x10) = 0;
    EnemyDebris_construct(self + 0x1C);
    M2C_FIELD(self, s32 *, 0x24) = 0;
    M2C_FIELD(self, s32 *, 0x28) = 0;
    M2C_FIELD(self, s32 *, 0x2C) = 0;
    Matrix_construct(self + 0x40);
    M2C_FIELD(self, s32 *, 0xA0) = 0;
    M2C_FIELD(self, s32 *, 0xA4) = 0;
    boss_HitHistory_construct(self + 0xB0);
    serial = D_006A2F28++;
    M2C_FIELD(self, f32 *, 0x360) = zero;
    empty = ((s128)0);
    M2C_FIELD(self, s128 *, 0x340) = empty;
    M2C_FIELD(self, s128 *, 0x350) = empty;
    M2C_FIELD(self, s128 *, 0x370) = empty;
    M2C_FIELD(self, s32 *, 0x390) = 0;
    M2C_FIELD(self, s64 *, 0x380) = serial;
    NavMover_construct(self + 0x3A0);
    M2C_FIELD(self, s32 *, 0x414) = current;
    M2C_FIELD(self, M2C_UNK **, 0x410) = &ThiefWallListener_vtable;
    enemy_Move_construct(member420);
    M2C_FIELD(self, s32 *, 0x494) = current;
    M2C_FIELD(self, s32 *, 0x498) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x490) = &ThiefMoveEnd_vtable;
    M2C_FIELD(self, s32 *, 0x4A0) = current;
    M2C_FIELD(self, void **, 0x4A4) = NULL;
    M2C_FIELD(self, M2C_UNK **, 0x49C) = &ThiefMoveGuide_vtable;
    if (*(char *)&D_0072C8A8 == 0) {
        D_0072C9F0 = &enemy_ActionTracer_vtable;
        *(char *)&D_0072C8A8 = 1;
    }
    member4B0 = self + 0x4B0;
    M2C_FIELD(self, M2C_UNK ***, 0x4AC) = &D_0072C9F0;
    M2C_FIELD(self, s32 *, 0x4A8) = (s32)enemy_ActionMachine_initialState();
    enemy_Jump_construct(member4B0);
    M2C_FIELD(self, s32 *, 0x4DC) = current;
    M2C_FIELD(self, s32 *, 0x4E0) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x4D8) = &ThiefJumpEnd_vtable;
    M2C_FIELD(self, void **, 0x4E4) = NULL;
    if (*(char *)&D_0072C8A8 == 0) {
        *(char *)&D_0072C8A8 = 1;
        D_0072C9F0 = &enemy_ActionTracer_vtable;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x4EC) = &D_0072C9F0;
    member4F0 = self + 0x4F0;
    M2C_FIELD(self, s32 *, 0x4E8) = (s32)enemy_ActionMachine_initialState();
    enemy_Spin_construct(member4F0);
    M2C_FIELD(self, s32 *, 0x584) = current;
    M2C_FIELD(self, s32 *, 0x588) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x580) = &ThiefSpinEnd_vtable;
    M2C_FIELD(self, void **, 0x58C) = NULL;
    if (*(char *)&D_0072C8A8 == 0) {
        *(char *)&D_0072C8A8 = 1;
        D_0072C9F0 = &enemy_ActionTracer_vtable;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x594) = &D_0072C9F0;
    member598 = self + 0x598;
    M2C_FIELD(self, s32 *, 0x590) = (s32)enemy_ActionMachine_initialState();
    enemy_Anim_construct(member598);
    M2C_FIELD(self, s32 *, 0x5C8) = current;
    M2C_FIELD(self, s32 *, 0x5CC) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x5C4) = &ThiefAnimEnd_vtable;
    M2C_FIELD(self, s32 *, 0x5D4) = current;
    M2C_FIELD(self, void **, 0x5D8) = NULL;
    M2C_FIELD(self, M2C_UNK **, 0x5D0) = &ThiefCommands_vtable;
    if (*(char *)&D_0072C8A8 == 0) {
        *(char *)&D_0072C8A8 = 1;
        D_0072C9F0 = &enemy_ActionTracer_vtable;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x5E0) = &D_0072C9F0;
    member5E4 = self + 0x5E4;
    M2C_FIELD(self, s32 *, 0x5DC) = (s32)enemy_ActionMachine_initialState();
    enemy_Flash_construct(member5E4);
    M2C_FIELD(self, s32 *, 0x600) = current;
    M2C_FIELD(self, s32 *, 0x604) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x5FC) = &ThiefFlashEnd_vtable;
    M2C_FIELD(self, void **, 0x608) = NULL;
    if (*(char *)&D_0072C8A8 == 0) {
        *(char *)&D_0072C8A8 = 1;
        D_0072C9F0 = &enemy_ActionTracer_vtable;
    }
    member620 = self + 0x620;
    M2C_FIELD(self, M2C_UNK ***, 0x610) = &D_0072C9F0;
    member650b = member620;
    member67C = self + 0x67C;
    M2C_FIELD(self, s32 *, 0x60C) = (s32)enemy_ActionMachine_initialState();
    enemy_Knockback_construct(member650b);
    M2C_FIELD(self, s32 *, 0x674) = current;
    M2C_FIELD(self, s32 *, 0x678) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x670) = &ThiefKnockbackEnd_vtable;
    M2C_FIELD(self, void **, 0x67C) = NULL;
    if (*(char *)&D_0072C8A8 == 0) {
        *(char *)&D_0072C8A8 = 1;
        D_0072C9F0 = &enemy_ActionTracer_vtable;
    }
    member688 = self + 0x688;
    M2C_FIELD(member67C, M2C_UNK ***, 8) = &D_0072C9F0;
    M2C_FIELD(member67C, s32 *, 4) = (s32)enemy_ActionMachine_initialState();
    enemy_Timer_construct(member688);
    M2C_FIELD(self, s32 *, 0x6A0) = current;
    M2C_FIELD(self, s32 *, 0x6A4) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x69C) = &ThiefTimerEnd_vtable;
    M2C_FIELD(self, void **, 0x6A8) = NULL;
    if (*(char *)&D_0072C8A8 == 0) {
        *(char *)&D_0072C8A8 = 1;
        D_0072C9F0 = &enemy_ActionTracer_vtable;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x6B0) = &D_0072C9F0;
    u8 *cursor = self + 0x760;
    s32 handler = (s32)enemy_ActionMachine_initialState();
    s32 initial = 0;
    new (self + 0x6E8) Owner(current);
    new (self + 0x6F0) Owner(current);
    M2C_FIELD(self, M2C_UNK * *, 0x6B4) = &enemy_ActionLogTracer_vtable;
    M2C_FIELD(self, s32 *, 0x6AC) = handler;
    M2C_FIELD(self, void * *, 0x6B8) = (void *)(self + 0x24);
    M2C_FIELD(self, f32 *, 0x6BC) = zero;
    M2C_FIELD(self, f32 *, 0x6C0) = zero;
    M2C_FIELD(self, f32 *, 0x6C4) = zero;
    M2C_FIELD(self, bool *, 0x6CC) = 1;
    M2C_FIELD(self, f32 *, 0x6D0) = zero;
    M2C_FIELD(self, f32 *, 0x6D4) = zero;
    M2C_FIELD(self, bool *, 0x6D8) = 0;
    M2C_FIELD(self, bool *, 0x6D9) = 0;
    M2C_FIELD(self, s32 *, 0x6DC) = 0;
    M2C_FIELD(self, bool *, 0x6E0) = 0;
    M2C_FIELD(self, M2C_UNK * *, 0x6E4) = &ThiefPlayerSeen_vtable;
    M2C_FIELD(self, M2C_UNK * *, 0x6EC) = &ThiefPlayerInReach_vtable;
    M2C_FIELD(self, s32 *, 0x6F4) = 0;
    M2C_FIELD(self, s32 *, 0x730) = 0;
    M2C_FIELD(self, bool *, 0x73C) = 0;
    M2C_FIELD(self, bool *, 0x750) = 1;
    /* matching device: keep the element count apart from its initial value, after the owner stores. */
    asm("" : "+r"(initial) : "m"(M2C_FIELD(self, s32 *, 0x6E8)), "m"(M2C_FIELD(self, s32 *, 0x6F0)));
    s32 count = initial;
    do {
        count -= 1;
        Zenmai_construct(cursor);
        cursor += 0xD0;
    } while (count != -1);
    ClutAnimation_construct(self + 0x830);
    ClutAnimation_construct(self + 0x888);
    M2C_FIELD(self, s32 *, 0x900) = 0;
    M2C_FIELD(self, s16 *, 0x904) = count;
    M2C_FIELD(self, s16 *, 0x906) = count;
    member490 = (M2C_UNK **)(self + 0x490);
    if (*(char *)&D_0072C8C0 == 0) {
        D_0072CA40 = &enemy_ActionListener_vtable;
        *(char *)&D_0072C8C0 = 1;
    }
    entry450 = member490;
    if (member490 == NULL) {
        entry450 = &D_0072CA40;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x450) = entry450;
    member49C = (M2C_UNK **)(self + 0x49C);
    if (*(char *)&D_0072C830 == 0) {
        D_0072C998 = &enemy_MoveGuide_vtable;
        *(char *)&D_0072C830 = 1;
    }
    entry454 = member49C;
    if (member49C == NULL) {
        entry454 = &D_0072C998;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x454) = entry454;
    void *link4A4 = self + 0x4A4;
    member6B4 = (M2C_UNK **)(self + 0x6B4);
    if (*(char *)&D_0072C8A8 == 0) {
        D_0072C9F0 = &enemy_ActionTracer_vtable;
        *(char *)&D_0072C8A8 = 1;
    }
    entry4AC = member6B4;
    if (member6B4 == NULL) {
        entry4AC = &D_0072C9F0;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x4AC) = entry4AC;
    M2C_FIELD(self, void **, 0x4A4) = member420;
    M2C_FIELD(M2C_FIELD(self, void **, 0x420), M2C_UNK (**)(void *, void *), 0x34)(member420, link4A4);
    member4D8 = (M2C_UNK **)(self + 0x4D8);
    if (*(char *)&D_0072C8E8 == 0) {
        D_0072CB88 = &enemy_ActionListener_vtable;
        *(char *)&D_0072C8E8 = 1;
    }
    entry4B8 = member4D8;
    if (member4D8 == NULL) {
        entry4B8 = &D_0072CB88;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x4B8) = entry4B8;
    void *link4E4 = self + 0x4E4;
    if (*(char *)&D_0072C8A8 == 0) {
        D_0072C9F0 = &enemy_ActionTracer_vtable;
        *(char *)&D_0072C8A8 = 1;
    }
    entry4EC = member6B4;
    if (member6B4 == NULL) {
        entry4EC = &D_0072C9F0;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x4EC) = entry4EC;
    M2C_FIELD(self, void **, 0x4E4) = member4B0;
    M2C_FIELD(M2C_FIELD(self, void **, 0x4B0), M2C_UNK (**)(void *, void *), 0x34)(member4B0, link4E4);
    member580 = (M2C_UNK **)(self + 0x580);
    if (*(char *)&D_0072C890 == 0) {
        D_0072C920 = &enemy_ActionListener_vtable;
        *(char *)&D_0072C890 = 1;
    }
    entry4F8 = member580;
    if (member580 == NULL) {
        entry4F8 = &D_0072C920;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x4F8) = entry4F8;
    void *link58C = self + 0x58C;
    if (*(char *)&D_0072C8A8 == 0) {
        D_0072C9F0 = &enemy_ActionTracer_vtable;
        *(char *)&D_0072C8A8 = 1;
    }
    entry594 = member6B4;
    if (member6B4 == NULL) {
        entry594 = &D_0072C9F0;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x594) = entry594;
    M2C_FIELD(self, void **, 0x58C) = member4F0;
    M2C_FIELD(M2C_FIELD(self, void **, 0x4F0), M2C_UNK (**)(void *, void *), 0x34)(member4F0, link58C);
    member5C4 = (M2C_UNK **)(self + 0x5C4);
    if (*(char *)&D_0072C840 == 0) {
        D_0072CAF8 = &enemy_ActionListener_vtable;
        *(char *)&D_0072C840 = 1;
    }
    entry5AC = member5C4;
    if (member5C4 == NULL) {
        entry5AC = &D_0072CAF8;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x5AC) = entry5AC;
    member5D0 = (M2C_UNK **)(self + 0x5D0);
    if (*(char *)&D_0072C8E0 == 0) {
        D_0072CB10 = &enemy_SignalHandler_vtable;
        *(char *)&D_0072C8E0 = 1;
    }
    entry5B0 = member5D0;
    if (member5D0 == NULL) {
        entry5B0 = &D_0072CB10;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x5B0) = entry5B0;
    void *link5D8 = self + 0x5D8;
    if (*(char *)&D_0072C8A8 == 0) {
        D_0072C9F0 = &enemy_ActionTracer_vtable;
        *(char *)&D_0072C8A8 = 1;
    }
    entry5E0 = member6B4;
    if (member6B4 == NULL) {
        entry5E0 = &D_0072C9F0;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x5E0) = entry5E0;
    M2C_FIELD(self, void **, 0x5D8) = member598;
    M2C_FIELD(M2C_FIELD(self, void **, 0x598), M2C_UNK (**)(void *, void *), 0x34)(member598, link5D8);
    s32 active = 1;
    M2C_FIELD(self, s8 *, 0x5C1) = active;
    member5FC = (M2C_UNK **)(self + 0x5FC);
    if (*(char *)&D_0072C850 == 0) {
        D_0072CC60 = &enemy_ActionListener_vtable;
        *(char *)&D_0072C850 = 1;
    }
    entry5EC = member5FC;
    if (member5FC == NULL) {
        entry5EC = &D_0072CC60;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x5EC) = entry5EC;
    void *link608 = self + 0x608;
    if (*(char *)&D_0072C8A8 == 0) {
        D_0072C9F0 = &enemy_ActionTracer_vtable;
        *(char *)&D_0072C8A8 = 1;
    }
    entry610 = member6B4;
    if (member6B4 == NULL) {
        entry610 = &D_0072C9F0;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x610) = entry610;
    M2C_FIELD(self, void **, 0x608) = member5E4;
    M2C_FIELD(M2C_FIELD(self, void **, 0x5E4), M2C_UNK (**)(void *, void *), 0x34)(member5E4, link608);
    member670 = (M2C_UNK **)(self + 0x670);
    if (*(char *)&D_0072C878 == 0) {
        D_0072CBE0 = &enemy_ActionListener_vtable;
        *(char *)&D_0072C878 = 1;
    }
    entry628 = member670;
    if (member670 == NULL) {
        entry628 = &D_0072CBE0;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x628) = entry628;
    if (*(char *)&D_0072C8A8 == 0) {
        D_0072C9F0 = &enemy_ActionTracer_vtable;
        *(char *)&D_0072C8A8 = 1;
    }
    entry684 = member6B4;
    if (member6B4 == NULL) {
        entry684 = &D_0072C9F0;
    }
    M2C_FIELD(self, void **, 0x67C) = member650b;
    M2C_FIELD(self, M2C_UNK ***, 0x684) = entry684;
    M2C_FIELD(M2C_FIELD(self, void **, 0x620), M2C_UNK (**)(void *, void *), 0x34)(member650b, member67C);
    member69C = (M2C_UNK **)(self + 0x69C);
    if (*(char *)&D_0072C900 == 0) {
        D_0072CC68 = &enemy_ActionListener_vtable;
        *(char *)&D_0072C900 = 1;
    }
    entry68C = member69C;
    if (member69C == NULL) {
        entry68C = &D_0072CC68;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x68C) = entry68C;
    void *link6A8 = self + 0x6A8;
    if (*(char *)&D_0072C8A8 == 0) {
        D_0072C9F0 = &enemy_ActionTracer_vtable;
        *(char *)&D_0072C8A8 = 1;
    }
    entry6B0 = member6B4;
    if (member6B4 == NULL) {
        entry6B0 = &D_0072C9F0;
    }
    M2C_FIELD(self, M2C_UNK ***, 0x6B0) = entry6B0;
    M2C_FIELD(self, void **, 0x6A8) = member688;
    M2C_FIELD(M2C_FIELD(self, void **, 0x688), M2C_UNK (**)(void *, void *), 0x34)(member688, link6A8);
}
