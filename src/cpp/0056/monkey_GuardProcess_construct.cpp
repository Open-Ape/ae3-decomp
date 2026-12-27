#include "common.h"
#include "name_compare.h"

/* Constructor of an action that owns one task. Class and field names are guesses from the stores and calls below. */
typedef int Words __attribute__((vector_size(16)));

struct Actor;

struct Task {
    virtual ~Task();
};

/* 1 when the four words of a and b are equal. */
static inline s32 equal(u128 a, u128 b)
{
    u64 same = nameDifference(a, b) == 0;
    s32 result;
    /* matching device: hide the flag's origin so the compare is not folded into the branch. */
    asm("" : "=r"(result) : "0"(same));
    return result;
}

/* A 32-byte name. */
struct Name {
    u128 half[2];

    /* The left side is read as vectors, which keeps its load behind the preceding word store. */
    u128 vectorHalf(s32 i) const { return (u128) * (const Words *)&half[i]; }
};

static inline bool operator==(const Name &a, const Name &b)
{
    return equal(a.vectorHalf(0), b.half[0]) && equal(a.vectorHalf(1), b.half[1]);
}

/* matching device: keep the byte test of the flag and leave t6 to the second half of the name. */
static inline s32 byteFlag(s32 flag)
{
    asm("" : "+r"(flag) : : "t6");
    return (u8)flag;
}

inline void *operator new(__SIZE_TYPE__, void *place) { return place; }

extern "C" {
extern Name D_00707310;
/* matching device: the result is stored as a word; the definition returns a pointer. */
s32 monkeyEvent_find(void *);
Task *monkeyProcess_createSpinGuard(Actor *, void *);
Task *monkeyProcess_createShield(Actor *, void *);
}

/* matching device: give the vtable its address name. The object stores the address of its first function slot. */
asm("_ZTV19monkey_GuardProcess = monkey_GuardProcess_vtable - 8");

struct monkey_GuardProcess {
    virtual void update();

    Actor *const actor;
    Task *task;
    s32 result;
    s32 handle;

    /* matching device: the constructor is expanded in the function that carries its address name. */
    monkey_GuardProcess(Actor *owner, const Name &name, u8 *target) __attribute__((always_inline));
};

inline monkey_GuardProcess::monkey_GuardProcess(Actor *owner, const Name &name, u8 *target) : actor(owner), task(0), result(0)
{
    handle = monkeyEvent_find(target + 0x60);
    Task *next = byteFlag(name == Name(D_00707310)) ? monkeyProcess_createSpinGuard(owner, target) : monkeyProcess_createShield(owner, target);
    delete task;
    task = next;
}

/* Prepares the defence of a monkey and looks up the attack with which it strikes back. */
extern "C" void monkey_GuardProcess_construct(monkey_GuardProcess *self, Actor *owner, const Name &name, u8 *target)
{
    new (self) monkey_GuardProcess(owner, name, target);
}
