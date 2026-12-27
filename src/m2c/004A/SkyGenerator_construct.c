#include "common.h"
#include "m2c_macros.h"

void ClutAnimation_construct(void *);
void enemy_Timer_construct(void *);
void enemy_Move_construct(void *);
void enemy_Anim_construct(void *);
void enemy_Flash_construct(void *);
void Matrix_construct(void *);
void boss_HitHistory_construct(void *);
M2C_UNK **enemy_ActionMachine_initialState(void);
void Zenmai_construct(void *);
void NavMover_construct(void *);
void SoftBall_construct(void *);
void CurvePath_construct(void *);
void SkyGeneratorPathSource_construct(void *, s32);
extern s64 D_006A2F28;
extern M2C_UNK enemy_SignalHandler_vtable;
extern M2C_UNK enemy_MoveGuide_vtable;
extern M2C_UNK enemy_ActionListener_vtable;
extern M2C_UNK enemy_ActionLogTracer_vtable;
extern M2C_UNK enemy_ActionTracer_vtable;
extern M2C_UNK SkyGenerator_vtable;
extern M2C_UNK SkyGeneratorLandingListener_vtable;
extern M2C_UNK SkyGeneratorSpawnListener_vtable;
extern M2C_UNK SkyGeneratorPlayerSeen_vtable;
extern M2C_UNK SkyGeneratorFlashEnd_vtable;
extern M2C_UNK SkyGeneratorCommands_vtable;
extern M2C_UNK SkyGeneratorAnimEnd_vtable;
extern M2C_UNK SkyGeneratorMoveGuide_vtable;
extern M2C_UNK SkyGeneratorMoveEnd_vtable;
extern M2C_UNK SkyGeneratorTimerEnd_vtable;
extern s8 D_0072C830;
extern s8 D_0072C840;
extern s8 D_0072C850;
extern s8 D_0072C8A8;
extern s8 D_0072C8C0;
extern s8 D_0072C8E0;
extern s8 D_0072C900;
extern M2C_UNK *D_0072C998;
extern M2C_UNK *D_0072C9F0;
extern M2C_UNK *D_0072CA40;
extern M2C_UNK *D_0072CAF8;
extern M2C_UNK *D_0072CB10;
extern M2C_UNK *D_0072CC60;
extern M2C_UNK *D_0072CC68;

/* matching device: preserve the two store orders used to initialize shared entries. */
#define GUARD_FIRST(guard, entry, value)  \
    do {                                  \
        if (!(guard)) {                   \
            (guard) = 1;                  \
            (entry) = (value);            \
        }                                 \
    } while (0)

#define GUARD_LAST(guard, entry, value)   \
    do {                                  \
        if (!(guard)) {                   \
            (entry) = (value);            \
            (guard) = 1;                  \
        }                                 \
    } while (0)

/* Member offsets are inferred from the constructors and virtual calls.
 * EnemyEntity_zak_gen_sky_construct passes the address of the current object pointer. */
void SkyGenerator_construct(void *self, void **current)
{
    void *memberC;
    void *member8F0;
    M2C_UNK **member4A8;
    M2C_UNK **member3E0;
    M2C_UNK **member3EC;
    M2C_UNK **member42C;
    M2C_UNK **member438;
    M2C_UNK **member464;
    M2C_UNK **member490;
    M2C_UNK **entry3FC;
    M2C_UNK **entry448;
    M2C_UNK **entry478;
    M2C_UNK **entry4A4;
    M2C_UNK **entry3A0;
    M2C_UNK **entry3A4;
    M2C_UNK **entry414;
    M2C_UNK **entry418;
    M2C_UNK **entry454;
    M2C_UNK **entry480;
    s128 empty;
    s32 itemCount;
    /* matching device: s3 counts down through the two members. */
    register s32 remaining asm("s3");
    s32 first;
    s32 second;
    s64 serial;
    void *member47C;
    void *member370;
    void *member400;
    void *member44C;
    /* matching device: keep the member pointer in s1. */
    register void *cursor asm("s1");
    /* matching device: reuse s1 for the second member array. */
    register void *item asm("s1");

    M2C_FIELD(self, s32 *, 4) = 0;
    M2C_FIELD(self, M2C_UNK **, 0) = &SkyGenerator_vtable;
    memberC = self + 0xC;
    member370 = self + 0x370;
    M2C_FIELD(self, s32 *, 0xC) = 0;
    M2C_FIELD(self, s32 *, 0x10) = 0;
    M2C_FIELD(self, s32 *, 0x14) = 0;
    M2C_FIELD(self, s32 *, 0x18) = 0;
    M2C_FIELD(self, s32 *, 0x1C) = 0;
    boss_HitHistory_construct(self + 0x20);

    serial = D_006A2F28++;
    M2C_FIELD(self, f32 *, 0x2D0) = 0.0f;
    M2C_FIELD(self, s128 *, 0x2B0) = (s128) 0;
    empty = 0;
    M2C_FIELD(self, s128 *, 0x2C0) = empty;
    M2C_FIELD(self, s128 *, 0x2E0) = empty;
    M2C_FIELD(self, s64 *, 0x2F0) = serial;
    NavMover_construct(self + 0x300);

    enemy_Move_construct(member370);
    M2C_FIELD(self, void ***, 0x3E4) = current;
    M2C_FIELD(self, s32 *, 0x3E8) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x3E0) = &SkyGeneratorMoveEnd_vtable;
    M2C_FIELD(self, void ***, 0x3F0) = current;
    M2C_FIELD(self, void **, 0x3F4) = NULL;
    M2C_FIELD(self, M2C_UNK **, 0x3EC) = &SkyGeneratorMoveGuide_vtable;
    GUARD_LAST(D_0072C8A8, D_0072C9F0, &enemy_ActionTracer_vtable);
    member400 = self + 0x400;
    M2C_FIELD(self, M2C_UNK ***, 0x3FC) = &D_0072C9F0;
    M2C_FIELD(self, M2C_UNK ***, 0x3F8) = enemy_ActionMachine_initialState();
    enemy_Anim_construct(member400);

    M2C_FIELD(self, void ***, 0x430) = current;
    M2C_FIELD(self, s32 *, 0x434) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x42C) = &SkyGeneratorAnimEnd_vtable;
    M2C_FIELD(self, void ***, 0x43C) = current;
    M2C_FIELD(self, void **, 0x440) = NULL;
    M2C_FIELD(self, M2C_UNK **, 0x438) = &SkyGeneratorCommands_vtable;
    GUARD_FIRST(D_0072C8A8, D_0072C9F0, &enemy_ActionTracer_vtable);
    M2C_FIELD(self, M2C_UNK ***, 0x448) = &D_0072C9F0;
    member44C = self + 0x44C;
    M2C_FIELD(self, M2C_UNK ***, 0x444) = enemy_ActionMachine_initialState();
    enemy_Flash_construct(member44C);

    M2C_FIELD(self, void ***, 0x468) = current;
    M2C_FIELD(self, s32 *, 0x46C) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x464) = &SkyGeneratorFlashEnd_vtable;
    M2C_FIELD(self, void **, 0x470) = NULL;
    GUARD_FIRST(D_0072C8A8, D_0072C9F0, &enemy_ActionTracer_vtable);
    M2C_FIELD(self, M2C_UNK ***, 0x478) = &D_0072C9F0;
    member47C = self + 0x47C;
    M2C_FIELD(self, M2C_UNK ***, 0x474) = enemy_ActionMachine_initialState();
    enemy_Timer_construct(member47C);

    M2C_FIELD(self, void ***, 0x494) = current;
    M2C_FIELD(self, s32 *, 0x498) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x490) = &SkyGeneratorTimerEnd_vtable;
    M2C_FIELD(self, void **, 0x49C) = NULL;
    GUARD_FIRST(D_0072C8A8, D_0072C9F0, &enemy_ActionTracer_vtable);
    M2C_FIELD(self, M2C_UNK ***, 0x4A4) = &D_0072C9F0;
    cursor = self + 0x4E0;
    remaining = 1;
    M2C_FIELD(self, M2C_UNK ***, 0x4A0) = enemy_ActionMachine_initialState();
    M2C_FIELD(self, s32 *, 0x4B0) = 0;
    M2C_FIELD(self, void **, 0x4AC) = memberC;
    M2C_FIELD(self, M2C_UNK **, 0x4A8) = &enemy_ActionLogTracer_vtable;
    do {
        /* matching device: keep the advancing cursor in s1 across the call. */
        __asm__("" : "+r"(cursor));
        remaining -= 1;
        Zenmai_construct(cursor);
        cursor += 0xD0;
    } while (remaining != -1);
    /* matching device: keep the final count in s3 for the store at 0x7CC. */
    __asm__("" : : "r"(remaining));
    member8F0 = self + 0x8F0;
    ClutAnimation_construct(self + 0x680);
    ClutAnimation_construct(self + 0x6D8);
    ClutAnimation_construct(self + 0x730);
    M2C_FIELD(self, s32 *, 0x7CC) = remaining;
    M2C_FIELD(self, s32 *, 0x788) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x7B0) = &SkyGeneratorPlayerSeen_vtable;
    M2C_FIELD(self, s32 *, 0x78C) = 0;
    M2C_FIELD(self, s32 *, 0x790) = 0;
    M2C_FIELD(self, s8 *, 0x798) = 1;
    M2C_FIELD(self, s32 *, 0x79C) = 0;
    M2C_FIELD(self, s32 *, 0x7A0) = 0;
    M2C_FIELD(self, s8 *, 0x7A4) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x814) = &SkyGeneratorSpawnListener_vtable;
    M2C_FIELD(self, s8 *, 0x7A5) = 0;
    M2C_FIELD(self, void **, 0x7A8) = NULL;
    M2C_FIELD(self, s8 *, 0x7AC) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x81C) = &SkyGeneratorLandingListener_vtable;
    M2C_FIELD(self, void ***, 0x7B4) = current;
    M2C_FIELD(self, s32 *, 0x7B8) = 0;
    M2C_FIELD(self, void **, 0x7BC) = NULL;
    M2C_FIELD(self, s32 *, 0x7C0) = 0;
    M2C_FIELD(self, s32 *, 0x7C4) = 0;
    M2C_FIELD(self, s32 *, 0x7C8) = 0;
    M2C_FIELD(self, s8 *, 0x7D0) = 0;
    M2C_FIELD(self, s8 *, 0x7D1) = 0;
    M2C_FIELD(self, void ***, 0x818) = current;
    M2C_FIELD(self, void ***, 0x820) = current;
    M2C_FIELD(self, s32 *, 0x824) = 0;
    M2C_FIELD(self, s32 *, 0x828) = 0;
    M2C_FIELD(self, s32 *, 0x870) = 0;
    CurvePath_construct(self + 0x880);
    SkyGeneratorPathSource_construct(member8F0, (s32)current);

    /* matching device: keep both empty member construction loops. */
    first = 5;
    do {
        first -= 1;
    } while (first != -1);
    /* matching device: keep the loop for the second group of two elements. */
    second = 1;
    do {
        second -= 1;
    } while (second != -1);
    item = self + 0xC20;
    Matrix_construct(self + 0x9D0);

    itemCount = 0x12;
    M2C_FIELD(self, s32 *, 0xA18) = 0;
    M2C_FIELD(self, s32 *, 0xA1C) = 0;
    M2C_FIELD(self, s8 *, 0xA20) = 0;
    SoftBall_construct(self + 0xA40);
    M2C_FIELD(self, s32 *, 0xC14) = 0;
    do {
        itemCount -= 1;
        SoftBall_construct(item);
        M2C_FIELD(item, s32 *, 0x1D0) = 0;
        M2C_FIELD(item, s32 *, 0x1D4) = -1;
        M2C_FIELD(item, s32 *, 0x1D8) = 0;
        M2C_FIELD(item, s8 *, 0x1DC) = 0;
        /* matching device: update s1 in the branch delay slot. */
        __asm__("" : : "r"(item));
        item += 0x1E0;
    } while (itemCount != -1);

    /* matching device: prepare the flag in s3 before clearing the three words. */
    register s32 enabled asm("s3") = 1;
    /* matching device: keep the first two clears together before loading the guard address. */
    __asm__ volatile("sw $0,%0\n\tsw $0,%1"
                     : "=m"(M2C_FIELD(self, s32 *, 0x2FC0)),
                       "=m"(M2C_FIELD(self, s32 *, 0x2FC4))
                     : "r"(enabled));
    M2C_FIELD(self, s32 *, 0x2FC8) = 0;
    M2C_FIELD(self, _Bool *, 0x2FCC) = enabled;
    member3E0 = self + 0x3E0;
    GUARD_FIRST(D_0072C8C0, D_0072CA40, &enemy_ActionListener_vtable);
    entry3A0 = member3E0 ? member3E0 : &D_0072CA40;
    M2C_FIELD(self, M2C_UNK ***, 0x3A0) = entry3A0;
    member3EC = self + 0x3EC;
    GUARD_FIRST(D_0072C830, D_0072C998, &enemy_MoveGuide_vtable);
    entry3A4 = member3EC ? member3EC : &D_0072C998;
    M2C_FIELD(self, M2C_UNK ***, 0x3A4) = entry3A4;
    void *link3F4 = self + 0x3F4;
    member4A8 = self + 0x4A8;
    GUARD_FIRST(D_0072C8A8, D_0072C9F0, &enemy_ActionTracer_vtable);
    entry3FC = member4A8 ? member4A8 : &D_0072C9F0;
    M2C_FIELD(self, M2C_UNK ***, 0x3FC) = entry3FC;
    M2C_FIELD(self, void **, 0x3F4) = member370;
    M2C_FIELD(M2C_FIELD(self, void **, 0x370), M2C_UNK (**)(void *, void *), 0x34)(member370, link3F4);

    member42C = self + 0x42C;
    GUARD_FIRST(D_0072C840, D_0072CAF8, &enemy_ActionListener_vtable);
    entry414 = member42C ? member42C : &D_0072CAF8;
    M2C_FIELD(self, M2C_UNK ***, 0x414) = entry414;
    member438 = self + 0x438;
    GUARD_FIRST(D_0072C8E0, D_0072CB10, &enemy_SignalHandler_vtable);
    entry418 = member438 ? member438 : &D_0072CB10;
    M2C_FIELD(self, M2C_UNK ***, 0x418) = entry418;
    void *link440 = self + 0x440;
    GUARD_LAST(D_0072C8A8, D_0072C9F0, &enemy_ActionTracer_vtable);
    entry448 = member4A8 ? member4A8 : &D_0072C9F0;
    M2C_FIELD(self, M2C_UNK ***, 0x448) = entry448;
    M2C_FIELD(self, void **, 0x440) = member400;
    M2C_FIELD(M2C_FIELD(self, void **, 0x400), M2C_UNK (**)(void *, void *), 0x34)(member400, link440);

    s32 one = 1;
    /* matching device: keep this byte store separate from the static guards. */
    __asm__("" : "+r"(one));
    M2C_FIELD(self, s8 *, 0x429) = one;
    member464 = self + 0x464;
    GUARD_LAST(D_0072C850, D_0072CC60, &enemy_ActionListener_vtable);
    entry454 = member464 ? member464 : &D_0072CC60;
    M2C_FIELD(self, M2C_UNK ***, 0x454) = entry454;
    void *link470 = self + 0x470;
    GUARD_LAST(D_0072C8A8, D_0072C9F0, &enemy_ActionTracer_vtable);
    entry478 = member4A8 ? member4A8 : &D_0072C9F0;
    M2C_FIELD(self, M2C_UNK ***, 0x478) = entry478;
    M2C_FIELD(self, void **, 0x470) = member44C;
    M2C_FIELD(M2C_FIELD(self, void **, 0x44C), M2C_UNK (**)(void *, void *), 0x34)(member44C, link470);

    member490 = self + 0x490;
    GUARD_LAST(D_0072C900, D_0072CC68, &enemy_ActionListener_vtable);
    entry480 = member490 ? member490 : &D_0072CC68;
    M2C_FIELD(self, M2C_UNK ***, 0x480) = entry480;
    void *link49C = self + 0x49C;
    GUARD_LAST(D_0072C8A8, D_0072C9F0, &enemy_ActionTracer_vtable);
    entry4A4 = member4A8 ? member4A8 : &D_0072C9F0;
    M2C_FIELD(self, M2C_UNK ***, 0x4A4) = entry4A4;
    M2C_FIELD(self, void **, 0x49C) = member47C;
    M2C_FIELD(M2C_FIELD(self, void **, 0x47C), M2C_UNK (**)(void *, void *), 0x34)(member47C, link49C);

    M2C_FIELD(self, void **, 0x7A8) = (void *) (self + 0x7B0);
    M2C_FIELD(self, void **, 0x7BC) = (void *) (self + 0x814);
    M2C_FIELD(self, void **, 0x8E8) = member8F0;
}
