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
extern s64 D_006A2F28;
extern M2C_UNK enemy_SignalHandler_vtable;
extern M2C_UNK enemy_MoveGuide_vtable;
extern M2C_UNK enemy_ActionListener_vtable;
extern M2C_UNK enemy_ActionLogTracer_vtable;
extern M2C_UNK enemy_ActionTracer_vtable;
extern M2C_UNK GroundGenerator_vtable;
extern M2C_UNK GroundGeneratorLandingListener_vtable;
extern M2C_UNK GroundGeneratorSpawnListener_vtable;
extern M2C_UNK GroundGeneratorPlayerSeen_vtable;
extern M2C_UNK GroundGeneratorFlashEnd_vtable;
extern M2C_UNK GroundGeneratorCommands_vtable;
extern M2C_UNK GroundGeneratorAnimEnd_vtable;
extern M2C_UNK GroundGeneratorMoveGuide_vtable;
extern M2C_UNK GroundGeneratorMoveEnd_vtable;
extern M2C_UNK GroundGeneratorTimerEnd_vtable;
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
 * EnemyEntity_zak_gen_nrm_construct passes the address of the current object pointer. */
void GroundGenerator_construct(void *self, void **current)
{
    void *memberC;
    M2C_UNK **member4F8;
    M2C_UNK **member430;
    M2C_UNK **member43C;
    M2C_UNK **member47C;
    M2C_UNK **member488;
    M2C_UNK **member4B4;
    M2C_UNK **member4E0;
    M2C_UNK **entry44C;
    M2C_UNK **entry498;
    M2C_UNK **entry4C8;
    M2C_UNK **entry4F4;
    M2C_UNK **entry3F0;
    M2C_UNK **entry3F4;
    M2C_UNK **entry464;
    M2C_UNK **entry468;
    M2C_UNK **entry4A4;
    M2C_UNK **entry4D0;
    /* matching device: s3 counts down through the three members. */
    register s32 remaining asm("s3");
    s64 serial;
    void *member4CC;
    void *member3C0;
    void *member450;
    void *member49C;
    /* matching device: keep the member pointer in s1. */
    register void *cursor asm("s1");

    M2C_FIELD(self, s32 *, 4) = 0;
    M2C_FIELD(self, M2C_UNK **, 0) = &GroundGenerator_vtable;
    memberC = self + 0xC;
    member3C0 = self + 0x3C0;
    M2C_FIELD(self, s32 *, 0xC) = 0;
    M2C_FIELD(self, s32 *, 0x10) = 0;
    M2C_FIELD(self, s32 *, 0x14) = 0;
    Matrix_construct(self + 0x20);

    M2C_FIELD(self, s32 *, 0x60) = 0;
    M2C_FIELD(self, s32 *, 0x64) = 0;
    boss_HitHistory_construct(self + 0x70);

    serial = D_006A2F28++;
    M2C_FIELD(self, f32 *, 0x320) = 0.0f;
    M2C_FIELD(self, s128 *, 0x300) = 0;
    M2C_FIELD(self, s128 *, 0x310) = 0;
    M2C_FIELD(self, s128 *, 0x330) = 0;
    M2C_FIELD(self, s64 *, 0x340) = serial;
    NavMover_construct(self + 0x350);

    enemy_Move_construct(member3C0);
    M2C_FIELD(self, void ***, 0x434) = current;
    M2C_FIELD(self, s32 *, 0x438) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x430) = &GroundGeneratorMoveEnd_vtable;
    M2C_FIELD(self, void ***, 0x440) = current;
    M2C_FIELD(self, void **, 0x444) = NULL;
    M2C_FIELD(self, M2C_UNK **, 0x43C) = &GroundGeneratorMoveGuide_vtable;
    GUARD_LAST(D_0072C8A8, D_0072C9F0, &enemy_ActionTracer_vtable);
    member450 = self + 0x450;
    M2C_FIELD(self, M2C_UNK ***, 0x44C) = &D_0072C9F0;
    M2C_FIELD(self, M2C_UNK ***, 0x448) = enemy_ActionMachine_initialState();
    enemy_Anim_construct(member450);

    M2C_FIELD(self, void ***, 0x480) = current;
    M2C_FIELD(self, s32 *, 0x484) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x47C) = &GroundGeneratorAnimEnd_vtable;
    M2C_FIELD(self, void ***, 0x48C) = current;
    M2C_FIELD(self, void **, 0x490) = NULL;
    M2C_FIELD(self, M2C_UNK **, 0x488) = &GroundGeneratorCommands_vtable;
    GUARD_FIRST(D_0072C8A8, D_0072C9F0, &enemy_ActionTracer_vtable);
    M2C_FIELD(self, M2C_UNK ***, 0x498) = &D_0072C9F0;
    member49C = self + 0x49C;
    M2C_FIELD(self, M2C_UNK ***, 0x494) = enemy_ActionMachine_initialState();
    enemy_Flash_construct(member49C);

    M2C_FIELD(self, void ***, 0x4B8) = current;
    M2C_FIELD(self, s32 *, 0x4BC) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x4B4) = &GroundGeneratorFlashEnd_vtable;
    M2C_FIELD(self, void **, 0x4C0) = NULL;
    GUARD_FIRST(D_0072C8A8, D_0072C9F0, &enemy_ActionTracer_vtable);
    M2C_FIELD(self, M2C_UNK ***, 0x4C8) = &D_0072C9F0;
    member4CC = self + 0x4CC;
    M2C_FIELD(self, M2C_UNK ***, 0x4C4) = enemy_ActionMachine_initialState();
    enemy_Timer_construct(member4CC);

    M2C_FIELD(self, void ***, 0x4E4) = current;
    M2C_FIELD(self, s32 *, 0x4E8) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x4E0) = &GroundGeneratorTimerEnd_vtable;
    M2C_FIELD(self, void **, 0x4EC) = NULL;
    GUARD_FIRST(D_0072C8A8, D_0072C9F0, &enemy_ActionTracer_vtable);
    M2C_FIELD(self, M2C_UNK ***, 0x4F4) = &D_0072C9F0;
    cursor = self + 0x510;
    remaining = 2;
    M2C_FIELD(self, M2C_UNK ***, 0x4F0) = enemy_ActionMachine_initialState();
    M2C_FIELD(self, s32 *, 0x500) = 0;
    M2C_FIELD(self, void **, 0x4FC) = memberC;
    M2C_FIELD(self, M2C_UNK **, 0x4F8) = &enemy_ActionLogTracer_vtable;
    do {
        /* matching device: keep the advancing cursor in s1 across the call. */
        __asm__("" : "+r"(cursor));
        remaining -= 1;
        Zenmai_construct(cursor);
        cursor += 0xD0;
    } while (remaining != -1);
    /* matching device: keep the final count in s3 for the store at 0x874. */
    __asm__("" : : "r"(remaining));
    ClutAnimation_construct(self + 0x780);
    ClutAnimation_construct(self + 0x7D8);
    M2C_FIELD(self, s32 *, 0x874) = remaining;
    M2C_FIELD(self, M2C_UNK **, 0x858) = &GroundGeneratorPlayerSeen_vtable;
    M2C_FIELD(self, s32 *, 0x830) = 0;
    M2C_FIELD(self, s32 *, 0x834) = 0;
    M2C_FIELD(self, s32 *, 0x838) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x8BC) = &GroundGeneratorSpawnListener_vtable;
    M2C_FIELD(self, _Bool *, 0x840) = 1;
    M2C_FIELD(self, s32 *, 0x844) = 0;
    M2C_FIELD(self, s32 *, 0x848) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x8C4) = &GroundGeneratorLandingListener_vtable;
    M2C_FIELD(self, _Bool *, 0x84C) = 0;
    M2C_FIELD(self, _Bool *, 0x84D) = 0;
    M2C_FIELD(self, void **, 0x850) = NULL;
    M2C_FIELD(self, _Bool *, 0x854) = 0;
    M2C_FIELD(self, void ***, 0x85C) = current;
    M2C_FIELD(self, s32 *, 0x860) = 0;
    M2C_FIELD(self, void **, 0x864) = NULL;
    M2C_FIELD(self, s32 *, 0x868) = 0;
    M2C_FIELD(self, s32 *, 0x86C) = 0;
    M2C_FIELD(self, s32 *, 0x870) = 0;
    M2C_FIELD(self, _Bool *, 0x878) = 0;
    M2C_FIELD(self, _Bool *, 0x879) = 0;
    M2C_FIELD(self, void ***, 0x8C0) = current;
    M2C_FIELD(self, void ***, 0x8C8) = current;
    M2C_FIELD(self, s32 *, 0x8CC) = 0;
    M2C_FIELD(self, s32 *, 0x8D0) = 0;
    member430 = self + 0x430;
    GUARD_FIRST(D_0072C8C0, D_0072CA40, &enemy_ActionListener_vtable);
    entry3F0 = member430 ? member430 : &D_0072CA40;
    M2C_FIELD(self, M2C_UNK ***, 0x3F0) = entry3F0;
    member43C = self + 0x43C;
    GUARD_FIRST(D_0072C830, D_0072C998, &enemy_MoveGuide_vtable);
    entry3F4 = member43C ? member43C : &D_0072C998;
    M2C_FIELD(self, M2C_UNK ***, 0x3F4) = entry3F4;
    void *link444 = self + 0x444;
    member4F8 = self + 0x4F8;
    GUARD_FIRST(D_0072C8A8, D_0072C9F0, &enemy_ActionTracer_vtable);
    entry44C = member4F8 ? member4F8 : &D_0072C9F0;
    M2C_FIELD(self, M2C_UNK ***, 0x44C) = entry44C;
    M2C_FIELD(self, void **, 0x444) = member3C0;
    M2C_FIELD(M2C_FIELD(self, void **, 0x3C0), M2C_UNK (**)(void *, void *), 0x34)(member3C0, link444);

    member47C = self + 0x47C;
    GUARD_FIRST(D_0072C840, D_0072CAF8, &enemy_ActionListener_vtable);
    entry464 = member47C ? member47C : &D_0072CAF8;
    M2C_FIELD(self, M2C_UNK ***, 0x464) = entry464;
    member488 = self + 0x488;
    GUARD_FIRST(D_0072C8E0, D_0072CB10, &enemy_SignalHandler_vtable);
    entry468 = member488 ? member488 : &D_0072CB10;
    M2C_FIELD(self, M2C_UNK ***, 0x468) = entry468;
    void *link490 = self + 0x490;
    GUARD_LAST(D_0072C8A8, D_0072C9F0, &enemy_ActionTracer_vtable);
    entry498 = member4F8 ? member4F8 : &D_0072C9F0;
    M2C_FIELD(self, M2C_UNK ***, 0x498) = entry498;
    M2C_FIELD(self, void **, 0x490) = member450;
    M2C_FIELD(M2C_FIELD(self, void **, 0x450), M2C_UNK (**)(void *, void *), 0x34)(member450, link490);

    s32 one = 1;
    /* matching device: keep this byte store separate from the static guards. */
    __asm__("" : "+r"(one));
    M2C_FIELD(self, u8 *, 0x479) = one;
    member4B4 = self + 0x4B4;
    GUARD_LAST(D_0072C850, D_0072CC60, &enemy_ActionListener_vtable);
    entry4A4 = member4B4 ? member4B4 : &D_0072CC60;
    M2C_FIELD(self, M2C_UNK ***, 0x4A4) = entry4A4;
    void *link4C0 = self + 0x4C0;
    GUARD_LAST(D_0072C8A8, D_0072C9F0, &enemy_ActionTracer_vtable);
    entry4C8 = member4F8 ? member4F8 : &D_0072C9F0;
    M2C_FIELD(self, M2C_UNK ***, 0x4C8) = entry4C8;
    M2C_FIELD(self, void **, 0x4C0) = member49C;
    M2C_FIELD(M2C_FIELD(self, void **, 0x49C), M2C_UNK (**)(void *, void *), 0x34)(member49C, link4C0);

    member4E0 = self + 0x4E0;
    GUARD_LAST(D_0072C900, D_0072CC68, &enemy_ActionListener_vtable);
    entry4D0 = member4E0 ? member4E0 : &D_0072CC68;
    M2C_FIELD(self, M2C_UNK ***, 0x4D0) = entry4D0;
    void *link4EC = self + 0x4EC;
    GUARD_LAST(D_0072C8A8, D_0072C9F0, &enemy_ActionTracer_vtable);
    entry4F4 = member4F8 ? member4F8 : &D_0072C9F0;
    M2C_FIELD(self, M2C_UNK ***, 0x4F4) = entry4F4;
    M2C_FIELD(self, void **, 0x4EC) = member4CC;
    M2C_FIELD(M2C_FIELD(self, void **, 0x4CC), M2C_UNK (**)(void *, void *), 0x34)(member4CC, link4EC);

    M2C_FIELD(self, void **, 0x850) = (void *) (self + 0x858);
    M2C_FIELD(self, void **, 0x864) = (void *) (self + 0x8BC);
}
