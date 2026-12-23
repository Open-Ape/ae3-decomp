#include "common.h"
#include "mmi.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));
typedef long v2di __attribute__((mode(V2DI)));

/* A 32-byte name, handled as two quadwords.
 * matching device: the array view makes the second load wait for the first
 * store when the name is copied; the field view lets them pass each other. */
struct Name {
    union {
        v2di q[2];
        struct {
            v2di lo, hi;
        };
    };
    Name() {}
    Name(const Name &other) { lo = other.lo; hi = other.hi; }
};

struct Target {
    u8 pad0[0x68];
    Name *name;
};

struct Task {
    u8 pad0[0x124];
    s32 result;
};

extern "C" {
extern const Name D_006B9C60;
extern const Name D_006B9C80;
extern const Name D_006B9CA0;
extern const Name D_006B9CC0;

Name *func_00207F78(void);
/* matching device: the result is passed on as an integer; the definition returns a pointer. */
s32 func_002716BC(void);
/* matching device: the returned pointer is ignored, and the second argument is an integer here. */
void func_003714A0(Name *out, s32 id, Name *prefix);
/* matching device: the argument is a name; the definition declares it s32. */
Target *func_00290F68(Name *name);
/* matching device: the two quadwords are vector types; the definition uses s128. */
s32 func_0044BDD8(v2di subject, v2di pattern);
void boss_Antenna_construct(void *task);
}

void *operator new(unsigned int size);

/* 1 if every non-zero byte of the pattern is equal in the subject. */
static inline bool matchesHalf(v2di subject, v2di pattern)
{
    v2di value = subject;
    u128 mask;
    /* matching device: byte masks and compares as single MMI instructions. */
    asm("pceqb %0,%1,$0" : "=r"(mask) : "r"(pattern));
    asm("pceqb %0,%1,$0" : "=r"(mask) : "r"(mask));
    asm("pand %0,%0,%1" : "+r"(value) : "r"(mask));
    asm("pceqw %0,%1,%2" : "=r"(value) : "r"(value), "r"(pattern));
    v8hi packed = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)value);
    /* matching device: reduce the packed equality result to a scalar flag. */
    s32 differing;
    asm("not %0,%1" : "=r"(differing) : "r"(packed));
    s32 same;
    asm("sltiu %0,%1,1" : "=r"(same) : "r"(differing));
    return same;
}

static inline bool matches(Name &name, Name pattern)
{
    bool result = false;
    if (matchesHalf(name.lo, pattern.lo))
        result = func_0044BDD8(name.hi, pattern.hi) != 0;
    return result;
}

static inline bool equal(const Name &a, const Name &b)
{
    return EQ128((u128)a.lo, (u128)b.lo) && EQ128((u128)a.hi, (u128)b.hi);
}

static inline bool differ(const Name &a, const Name &b)
{
    return !equal(a, b);
}

extern "C" s32 func_0010BD24(void)
{
    Name *source = func_00207F78();
    Name name;
    name.q[0] = source->q[0];
    name.q[1] = source->q[1];

    if (!matches(name, D_006B9C60))
        return 0;
    if (matches(name, D_006B9C80))
        return 0;
    if (matches(name, D_006B9CA0))
        return 0;

    Name full;
    s32 id = func_002716BC();
    Name prefix(D_006B9CC0);
    func_003714A0(&full, id, &prefix);
    if (differ(*func_00290F68(&name)->name, full))
        return 0;

    Task *task = (Task *)operator new(0x1760);
    boss_Antenna_construct(task);
    return task->result;
}
