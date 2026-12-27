#include "common.h"
#include "name_compare.h"

/* matching device: keep the first half comparison separate from the flag clear. */
static inline bool firstHalf(u128 a, u128 b)
{
    u64 lo = equalWords(a, b);
    s32 r;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(lo));
    /* matching device: release the comparison register before clearing the result. */
    __asm__ volatile ("" : "+r"(r));
    return r;
}

struct Name {
    u128 a, b;
    Name(const Name &o) { __builtin_memcpy(this, &o, sizeof(Name)); }
    bool matches(Name o) const
    {
        /* matching device: keep the byte test at the short-circuit join. */
        s32 same;
        bool first = firstHalf(a, o.a);
        same = 0;
        if (first) same = sameName(b, o.b) != 0;
        __asm__("" : "+r"(same));
        return (u8)same;
    }
    bool operator==(Name o) const { return sameName(a, o.a) && sameName(b, o.b); }
};

struct State;
extern "C" {
extern Name D_00705CB0, D_00705CD0, D_00705CF0, D_00705D10, D_00705D30, D_00705D50;
extern Name D_00705D70, D_00705D90, D_00705DB0, D_00705DD0, D_00705DF0, D_00705E10;
extern Name D_00705E30, D_00705E50, D_00705E70, D_00705E90, D_00705EB0, D_00705ED0;
extern Name D_00705EF0, D_00705F10, D_00705F30, D_00705F50, D_00705F70, D_00705F90;
extern Name D_00705FB0, D_00705FD0;
void *monkeyWeapon_find(const Name *);
void *monkeyAttack_find(const Name *);
void *monkeyJump_find(const Name *);
void *monkeyGuard_find(const Name *);
void *monkeyProcess_createBanana(void *, void *);
void *monkeyProcess_createBerserk(void *, void *, u8);
s128 *monkeyProcess_createBlow(void *, void *);
s128 *monkeyProcess_createHover(void *, Name, const Name *);
void *monkeyProcess_createFlame(void *, void *);
void *monkeyProcess_createGrenade(void *, void *);
void *monkeyProcess_createLeap(void *, void *);
s128 *monkeyProcess_createMelee(void *, void *, u8);
void *monkeyProcess_createMachineGun(void *, void *);
State *monkeyProcess_createMissile(void *, void *);
s128 *monkeyProcess_createNet(void *, void *);
void *monkeyProcess_createParalyzer(void *, void *);
void *monkeyProcess_createGuard(void *, const Name &, void *);
void *monkeyProcess_createShoot(void *, void *);
void *monkeyProcess_createSlip(void *);
s128 *monkeyProcess_createStumble(void *, Name);
s128 *monkeyProcess_createSpinAttack(void *, void *);
void *monkeyProcess_createStone(void *, void *);
void *monkeyProcess_createMotion(void *, Name, f32, f32);
}

extern "C" void *monkeyProcess_createAction(void *owner, const Name &key, const Name *source)
{
    if (key.matches(D_00705CB0)) {
        return monkeyProcess_createBanana(owner, monkeyWeapon_find(source));
    }
    if (key == D_00705CD0) {
        return monkeyProcess_createBerserk(owner, monkeyAttack_find(source), 0);
    }
    if (key == D_00705CF0) {
        return monkeyProcess_createBlow(owner, monkeyAttack_find(source));
    }
    if (key == D_00705D10) {
        return monkeyProcess_createHover(owner, D_00705D30, source);
    }
    if (key == D_00705D50) {
        return monkeyProcess_createFlame(owner, monkeyWeapon_find(source));
    }
    if (key == D_00705D70) {
        return monkeyProcess_createGrenade(owner, monkeyWeapon_find(source));
    }
    if (key == D_00705D90) {
        return monkeyProcess_createLeap(owner, monkeyJump_find(source));
    }
    if (key == D_00705DB0) {
        return monkeyProcess_createMelee(owner, monkeyAttack_find(source), 0);
    }
    if (key == D_00705DD0) {
        return monkeyProcess_createMachineGun(owner, monkeyWeapon_find(source));
    }
    if (key == D_00705DF0) {
        return monkeyProcess_createMissile(owner, monkeyWeapon_find(source));
    }
    if (key == D_00705E10) {
        return monkeyProcess_createNet(owner, monkeyAttack_find(source));
    }
    if (key == D_00705E30) {
        return monkeyProcess_createParalyzer(owner, monkeyWeapon_find(source));
    }
    if (key == D_00705E50) {
        return monkeyProcess_createHover(owner, D_00705E70, source);
    }
    if (key == D_00705E90 || key == D_00705EB0) {
        return monkeyProcess_createGuard(owner, key, monkeyGuard_find(source));
    }
    if (key.matches(D_00705ED0)) {
        return monkeyProcess_createShoot(owner, monkeyWeapon_find(source));
    }
    if (key == D_00705EF0) {
        return monkeyProcess_createSlip(owner);
    }
    if (key == D_00705F10) {
        return monkeyProcess_createStumble(owner, D_00705F30);
    }
    if (key == D_00705F50) {
        return monkeyProcess_createSpinAttack(owner, monkeyAttack_find(source));
    }
    if (key == D_00705F70) {
        return monkeyProcess_createStone(owner, monkeyWeapon_find(source));
    }
    if (key == D_00705F90) {
        return monkeyProcess_createHover(owner, D_00705FB0, source);
    }
    return monkeyProcess_createMotion(owner, D_00705FD0, 1.0f, 0.0f);
}
