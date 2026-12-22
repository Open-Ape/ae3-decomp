// Clears the saved offset of the options menu and plays its sound when the entry in state 5 is confirmed.
#include "common.h"

typedef long v2di __attribute__((mode(V2DI)));

struct Vec4;
/* A reference to one lane of a vector. */
struct Lane {
    Vec4 *const vector;
    const s32 index;
    Lane(Vec4 *v, s32 i) : vector(v), index(i) {}
    void insert(f32 value) const;
    void operator=(f32 value) const;
};
struct Vec4 {
    u128 q;
    Lane operator[](s32 i) { return Lane(this, i); }
};

/* Table keys and table values are both copied as two quadwords. */
struct Name { u128 a, b; };

/* The list handlers use adjacent state and index fields at 0x188 and 0x18c. */
struct State {
    u8 pad0[0x188];
    u32 state;
    s32 index;
};

extern "C" {
extern Name D_006F4EB0, D_006F4ED0;
void *func_002716BC(void);
void func_003714F4(void *, const Name &, const Name &);
u128 func_0044BD80(u128, s32, f32);
void func_00362178(const Name &);
}

inline void Lane::insert(f32 value) const
{
    v2di old = (v2di)vector->q;
    v2di mask, word;
    s32 shift = 16 - index * 4;
    mask = (v2di)(u128)0xFFFFFFFF;
    /* matching device: the float is masked as a raw register, without a move to an integer variable. */
    asm("pand %0,%1,%2" : "=r"(word) : "r"(value), "r"(mask));
    /* matching device: one shift amount rotates the value and its mask into the lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1" : "+r"(word), "+r"(mask) : "r"(shift));
    mask = __builtin_mips5900_pnor(mask, (v2di)(u128)0);
    vector->q = (u128)__builtin_mips5900_por(__builtin_mips5900_pand((v2di)old, mask), word);
}

inline void Lane::operator=(f32 value) const { vector->q = func_0044BD80(vector->q, index, value); }

static inline void SetVector(void *table, Name key, const Vec4 &vector)
{
    Name value;
    value.a = vector.q;
    value.b = 0;
    func_003714F4(table, key, value);
}

extern "C" s32 func_002A3B4C(State *p)
{
    if (p->state == 5) {
        Vec4 offset;
        offset[0].insert(0.0f);
        offset[1] = 0.0f;
        SetVector(func_002716BC(), D_006F4EB0, offset);
        func_00362178(Name(D_006F4ED0));
    }
    return 1;
}
