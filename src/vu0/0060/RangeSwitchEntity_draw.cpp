#include "game/entity/RangeSwitchEntity.h"
#include "name_compare.h"

typedef int Words __attribute__((vector_size(16)));

/* matching device: reduce the four equality masks to one scalar flag. */
static inline s32 Eq128(const s128 &a, s128 b)
{
    return sameNameAsm2(a, b);
}

struct Name;
extern "C" Name Octaword_fromText(const char *);

/* A 32-byte name string. */
struct Name {
    s128 half[2];
    Name() { half[0] = 0; half[1] = 0; }
    const char *text() const { return (const char *)half; }
};

static inline bool operator==(const Name &a, const Name &b)
{
    return Eq128(a.half[0], b.half[0]) && Eq128(a.half[1], b.half[1]);
}

static inline bool operator!=(const Name &a, const Name &b) { return !(a == b); }

/* An empty name for the animation test, cleared while the test runs. */
struct EmptyName {
    mutable Words half[2];
    EmptyName() {}
};

/* matching device: the memory operands and the empty barrier fix the order of the two
 * stores of the empty name and of the cleared flag inside the first half of the test. */
static inline bool IsNamed(const Name &name, const EmptyName &none)
{
    Words zero = (Words)(s128)0;
    Words mask = __builtin_mips5900_pceqw((Words)name.half[0], (Words)(s128)0);
    u64 first;
    asm("ppach %0,$0,%1" : "=r"(first) : "r"(mask), "m"(none.half[0]));
    none.half[0] = zero;
    asm("nor %0,$0,%0" : "+r"(first) : "m"(none.half[0]), "m"(none.half[1]));
    none.half[1] = zero;
    asm("sltiu %0,%0,1" : "+r"(first) : "m"(none.half[1]));
    asm volatile("");
    bool same = false;
    if (first) {
        same = Eq128(name.half[1], 0);
        /* matching device: empty; keeps the zero live so the flag takes the lower register. */
        asm("" : : "r"(zero));
    }
    return !same;
}

struct Body;
struct Owner { u8 gap0[0xFC]; Body *body; };

extern "C" {
extern const char D_0071B198[], D_0071B1C0[], D_0071B1E8[], D_0071B590[], D_0071B5A0[], D_0071B5B0[];
extern const char D_0071B5C8[], D_0071B5D8[], D_0071B5E8[], D_0071B5F8[], D_0071B608[], D_0071B618[];
extern const char D_0071B6C0[], D_0071B708[], D_0071B758[], D_0071B778[], D_0071B800[];
f32 Animator_getTime(Body *, s32);
f32 Animator_getLength(Body *, s32);
Name EntityStateMachine_getNestedStateName(void *, s32);
void EntityStateMachine_draw(void *);
void drawDebugTextAt(s128, const char *, ...);
s32 isDebugDisplayOn();

/* Prints the state of an actor as debug text. */
void RangeSwitchEntity_draw(RangeSwitchEntity *p)
{
    EntityStateMachine_draw(p->states);
    if (!isDebugDisplayOn())
        return;
    if (!(Owner *)p->model) {
        const char *state = ((const Name &)p->settings.state).text();
        if (((const Name &)p->settings.state) == Octaword_fromText(D_0071B1E8))
            drawDebugTextAt(p->transform.position, D_0071B6C0, ((const Name &)p->settings.name).text(), ((const Name &)p->settings.next[0]).text(), ((const Name &)p->settings.next[1]).text(), ((const Name &)p->settings.next[2]).text(), ((const Name &)p->settings.next[3]).text());
        else
            drawDebugTextAt(p->transform.position, D_0071B800, ((const Name &)p->settings.name).text(), state);
    }
    if ((Owner *)p->model) {
        Body *body = ((Owner *)p->model)->body;
        const char *animation = ((const Name &)p->settings.animation).text();
        if (IsNamed(((const Name &)p->settings.animation), EmptyName())) if (body) {
            const char *state = ((const Name &)p->settings.state).text();
            if (((const Name &)p->settings.state) == Octaword_fromText(D_0071B198)) {
                Name n0 = EntityStateMachine_getNestedStateName(p->states, 0);
                Name n1 = EntityStateMachine_getNestedStateName(p->states, 1);
                Name n2 = EntityStateMachine_getNestedStateName(p->states, 2);
                Name n3 = EntityStateMachine_getNestedStateName(p->states, 3);
                Name n4 = EntityStateMachine_getNestedStateName(p->states, 4);
                Name n5 = EntityStateMachine_getNestedStateName(p->states, 5);
                drawDebugTextAt(p->transform.position, D_0071B708, n5.text(), n4.text(), n3.text(), n2.text(), n1.text(),
                              n0.text());
            } else if (((const Name &)p->settings.state) == Octaword_fromText(D_0071B1C0)) {
                s32 count = p->trigger.on;
                drawDebugTextAt(p->transform.position, D_0071B758, ((const Name &)p->settings.name).text(), count);
            } else {
                const char *name = ((const Name &)p->settings.name).text();
                const char *request = ((const Name &)p->settings.model).text();
                const char *mode = ((const Name &)p->settings.touchMeaning).text();
                double start = Animator_getTime(body, 0);
                double end = Animator_getLength(body, 0);
                /* The branches only selected a label that is no longer printed. */
                if (((const Name &)p->settings.touchMeaning) == Name()) {
                } else if (((const Name &)p->settings.touchMeaning) == Octaword_fromText(D_0071B5A0)) {
#ifndef VERSION_SCPS_15096
                } else if (((const Name &)p->settings.touchMeaning) == Octaword_fromText(D_0071B5B0)) {
#endif
                } else if (((const Name &)p->settings.touchMeaning) == Octaword_fromText(D_0071B5C8)) {
                } else if (((const Name &)p->settings.touchMeaning) == Octaword_fromText(D_0071B5D8)) {
                } else if (((const Name &)p->settings.touchMeaning) == Octaword_fromText(D_0071B5E8)) {
                } else if (((const Name &)p->settings.touchMeaning) == Octaword_fromText(D_0071B5F8)) {
                } else if (((const Name &)p->settings.touchMeaning) == Octaword_fromText(D_0071B590)) {
                } else if (((const Name &)p->settings.touchMeaning) == Octaword_fromText(D_0071B608)) {
                } else if (((const Name &)p->settings.touchMeaning) == Octaword_fromText(D_0071B618)) {
                }
                drawDebugTextAt(p->transform.position, D_0071B778, name, state, request, animation,
                              start, end, (double)p->settings.animationSpeed, mode);
            }
        }
    }
}
}
