/* Fades the picture in when a stage starts and chooses how the sound returns. */
#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));
typedef long DoubleWords __attribute__((mode(V2DI)));
typedef signed char Bytes __attribute__((vector_size(16)));

/* Tests a comparison mask for four equal words. */
static inline s32 reduced(Words mask)
{
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    s32 result;
    /* matching device: test the inverted 64-bit mask. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~bits));
    return result;
}

/* Each name is compared as two groups of four words. */
static inline s32 equalHalf(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    return reduced(mask);
}

/* Compares the bytes that the pattern sets. */
static inline s32 matchLow(u128 value, u128 pattern)
{
    Bytes mask;
    /* matching device: expand each nonzero byte of the pattern into a mask. */
    asm("pceqb %0,%1,$0" : "=r"(mask) : "r"(pattern));
    /* matching device: invert the zero-byte mask against the zero register. */
    asm("pceqb %0,%1,$0" : "=r"(mask) : "r"(mask));
    DoubleWords masked = __builtin_mips5900_pand((DoubleWords)value, (DoubleWords)mask);
    Words bits;
    /* matching device: let the high half store precede the masked comparison. */
    asm("pceqw %0,%1,%2" : "=r"(bits) : "r"(masked), "r"(pattern));
    s32 result;
    /* matching device: reduce the packed mask with the inverted low doubleword. */
    asm("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(bits));
    return result;
}

struct Name { u128 lo, hi; };

extern "C" {
extern const Name D_006DF590, D_006DF5B0, D_006DF5D0, D_006DF5F0, D_006DF610, D_006DF630;
u8 func_00207F84();
s32 func_002BD928(const Name *);
void func_0026CCF0(f32);
/* matching device: the definition returns the address as an integer. */
struct Camera *func_0020BA94();
/* matching device: the definition takes the address as an integer. */
s32 func_00202E94(const Name *);
void func_00202DE8(f32, f32);
void func_0026CEDC();
/* matching device: the definition returns a value that this caller ignores. */
void func_00362178(const Name *);
/* matching device: the definition takes signed quadwords. */
s32 func_0044BDD8(u128, u128);
}

struct Camera { u8 pad[0x84]; f32 angle; };

/* Offsets follow the name tests and the calls. */
struct Message {
    u8 pad00[0x10];
    Name key, stage;
    u8 pad50[0x40];
    s32 mode;
    u8 pad94[0xC];
    Name place;
    u8 padC0[4];
    f32 angle;

    bool is(const Name &n) const { return equalHalf(key.lo, n.lo) && equalHalf(key.hi, n.hi); }
    bool copyMatches(Name &copy, const Name &n) const
    {
        u128 lo = n.lo, hi = n.hi;
        copy.lo = lo;
        s32 match = equalHalf(key.lo, lo);
        /* matching device: keep the high store in the branch delay slot. */
        asm("" : "+r"(hi) : "r"(match));
        copy.hi = hi;
        return match && equalHalf(key.hi, hi);
    }
    bool lateCopyMatches(Name &copy, const Name &n) const
    {
        u128 lo = n.lo, hi = n.hi;
        u128 mine = key.lo;
        /* matching device: finish both loads before the comparison. */
        asm("" : "+r"(mine) : "r"(hi));
        Words mask = __builtin_mips5900_pceqw((Words)mine, (Words)lo);
        s128 packed = (s128)__builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
        /* matching device: keep the low store behind the packed comparison. */
        asm("" : "=m"(copy.lo), "+r"(hi) : "r"(packed));
        copy.lo = lo;
        u64 bits = packed;
        s32 match;
        /* matching device: test the inverted 64-bit mask. */
        asm("sltiu %0,%1,1" : "=r"(match) : "r"(~bits));
        /* matching device: keep the high store in the branch delay slot. */
        asm("" : "+r"(hi) : "r"(match));
        copy.hi = hi;
        return match && equalHalf(key.hi, hi);
    }
    bool differs(Name &copy, const Name &n) const { return !lateCopyMatches(copy, n); }
    bool repeats(const Name &n) const
    {
        bool result = false;
        if (is(n)) {
            /* matching device: the empty asm keeps the branch. */
            if (mode != 1)
                asm("");
            else
                result = true;
        }
        return result;
    }
    bool leaves(Name &stage, Name &gallery) const;
    bool isAt(const Name &n) const { return matchLow(place.lo, n.lo) && func_0044BDD8(place.hi, n.hi); }
};

inline bool Message::leaves(Name &stage, Name &gallery) const
{
    bool result = false;
    if (differs(stage, D_006DF610) || !isAt(gallery = D_006DF630))
        result = true;
    return result;
}

extern "C" void func_004D85D4(Message *self)
{
    Name start, silent, again, key, gallery;
    if (self->copyMatches(start, D_006DF590)) {
        if (func_00207F84()) {
            func_0026CCF0(func_002BD928(&self->stage) ? 1.0f : 0.2f);
            return;
        }
        f32 time = 0.2f;
        func_0026CCF0(time);
        self->angle = func_0020BA94()->angle;
        if (func_00202E94(&self->stage))
            func_00202DE8(0.0f, time);
        return;
    }
    if (func_00207F84())
        return;
    if (self->is(silent = D_006DF5B0))
        return;
    if (self->repeats(again = D_006DF5D0))
        return;
    func_0026CEDC();
    key = D_006DF5F0;
    func_00362178(&key);
    if (self->leaves(key, gallery))
        func_00202DE8(0.0f, 1.0f);
}
