/* matching device: -Os -G0 --param max-pending-list-length=5 for this instruction order. */
#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/GroundBehavior.h"

extern char enemy_SignalHandler_vtable;
extern char enemy_ActionListener_vtable;
extern s8 D_0072C828;
extern s8 D_0072C840;
extern s8 D_0072C868;
extern s8 D_0072C878;
extern s8 D_0072C890;
extern s8 D_0072C8C0;
extern s8 D_0072C8E0;
extern s8 D_0072C8E8;
extern void *D_0072C920;
extern void *D_0072C980;
extern void *D_0072CA40;
extern void *D_0072CAF8;
extern void *D_0072CB10;
extern void *D_0072CB18;
extern void *D_0072CB88;
extern void *D_0072CBE0;

/* The embedded entries and fallback tables are inferred from the repeated pointer assignments. */
#define BIND_ENTRY(offset, entry, guard, fallback) \
    do { \
        if (!(guard)) { \
            (fallback) = &enemy_ActionListener_vtable; \
            (guard) = 1; \
        } \
        void **selected = (entry); \
        if (!(entry)) \
            selected = &(fallback); \
        M2C_FIELD(self, void ***, offset) = selected; \
    } while (0)

/* Connects the action callbacks and the signal, sight and wall listeners to the ground enemy's state machine at startup. */
s32 GroundBehavior_start(GroundBehavior *self, s32 owner)
{
    self->unknown_3D4 = owner;
    self->unknown_424 = owner;
    void **a = &self->unknown_420;
    self->unknown_434 = owner;
    void **b = &self->unknown_430;
    self->unknown_444 = owner;
    void **c = &self->unknown_440;
    self->unknown_454 = owner;
    void **d = &self->unknown_450;
    self->unknown_464 = owner;
    self->unknown_474 = owner;
    self->unknown_484 = owner;
    void **e = &self->unknown_460;

    BIND_ENTRY(0x34, a, D_0072C840, D_0072CAF8);
    BIND_ENTRY(0x80, b, D_0072C8C0, D_0072CA40);
    BIND_ENTRY(0xC8, c, D_0072C8E8, D_0072CB88);
    BIND_ENTRY(0xF8, d, D_0072C890, D_0072C920);
    BIND_ENTRY(0x1A8, e, D_0072C868, D_0072CB18);
    void **f = &self->unknown_470;
    BIND_ENTRY(0x1D8, f, D_0072C828, D_0072C980);
    void **g = &self->unknown_480;
    BIND_ENTRY(0x218, g, D_0072C878, D_0072CBE0);

    self->unknown_2C8 = &self->unknown_490;
    self->part210_data = M2C_FIELD(*(void **)&self->actor, s32 *, 0x14);
    self->unknown_348 = &self->unknown_4A0;
    self->unknown_494 = owner;
    self->unknown_4A4 = owner;
    void **entry = &self->e3E0;
    if (!D_0072C8E0) {
        D_0072CB10 = &enemy_SignalHandler_vtable;
        D_0072C8E0 = 1;
    }
    void **selected = entry;
    if (!entry)
        selected = &D_0072CB10;

    /* matching device: reload the state after the guard test. */
    void *state = *(void *volatile *)&self->actor;
    /* matching device: form the two addresses in t4 and t5 and use t7 for the link. */
    register void *inner asm("t4") = &self->e5A8;
    register void *outer asm("t5") = &self->e5B4;
    register void *link asm("t7");
    s32 value;
    /* matching device: store the owner before loading the link. */
    asm volatile("sw %1,%0" : "=m"(self->unknown_648) : "r"(owner));
    link = M2C_FIELD(state, void **, 0x4C);
    /* matching device: keep the selection store adjacent to the state load. */
    asm("sw %2,%1\n\tlw %0,%3"
        : "=r"(value), "=m"(*(void ***)&self->unknown_38)
        : "r"(selected), "m"(M2C_FIELD(state, s32 *, 0x14)));
    M2C_FIELD(link, void **, 0x14C) = outer;
    *(void **)&self->z5A0 = inner;
    self->unknown_5C0 = value;
    self->unknown_5BC = owner;
    self->unknown_5B0 = owner;
    return 0;
}
