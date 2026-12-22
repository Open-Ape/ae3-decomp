#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* matching device: pack the four word comparisons into one doubleword. */
static inline u64 packedEqual(Words a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw(a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    return full;
}

static inline s32 equalHalf(Words a, u128 b)
{
    u64 bits = packedEqual(a, b);
    s32 result;
    /* matching device: test the inverted low doubleword. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~bits));
    return result;
}

struct Halves128 { u128 lo, hi; };
union Name {
    char text[32];
    struct { u128 lo, hi; };
};
struct Color { s32 r, g, b, a; };
struct Request {
    u8 enabled;
    s32 mode;
    u8 first, second;
    s32 count;
    Request() { s32 one = 1; enabled = one; mode = 2; count = one; first = 0; second = 0; }
};
struct Sprite;
struct Texture;
extern "C" {
extern const Name D_006E3530, D_006E3550, D_006E3570, D_006E3590, D_006E35B0, D_006E35D0;
extern const Name D_006E35F0, D_006E3610, D_006E3630, D_006E3650, D_006E3670, D_006E3690;
extern const char D_006E36B0[], D_006E36D0[], D_006E36E0[];
extern bool D_006354FD;
void *func_002716BC();
s32 func_003713F8(void *, const Name &);
void *func_00252E1C();
s32 func_00252C18(void *);
Texture *func_00252B3C(void *, const char *, s32, s32);
void func_0026DD4C(Sprite *, void *) throw();
void func_0026DF50(Sprite *) throw();
void func_0026DDC8(Sprite *) throw();
void func_00288498(s32, s32, s32);
void func_002B43A0(void *, const char *, const char *, s32);
void *func_0028A31C();
s32 func_0028A53C(void *, const Name &);
const Color *func_00284224();
void func_00284230(const Request *);
}
struct Sprite {
    s32 words[4];
    Sprite(void *p) { func_0026DD4C(this, p); }
    ~Sprite() { func_0026DDC8(this); }
};

/* The assignment operator takes the flag's address before the value is computed. */
struct Flag {
    bool value;
    void operator=(bool v) { value = v; }
    operator bool() const { return value; }
};

/* Partial layout: the flag bytes follow the name tested here. */
struct Screen {
    u8 pad0[0x10];
    Name key;
    u8 pad30[2];
    Flag isTitle, isGroup, isPair;
    u8 pad35[3];
    u8 label[0x20];
    s32 visible;
    u8 pad5C[0x2C];
    u64 flags;
    u8 pad90[0x60];
    s32 handle, unkF4, unkF8;
#ifdef VERSION_SCPS_15096
    u8 padFC[0x18];
#else
    u8 padFC[0x19];
#endif
    Flag unk115, unk116, unk117;
#ifdef VERSION_SCPS_15096
    u8 pad117[0xD];
#else
    u8 pad118[0xC];
#endif
    Color color;

#ifdef VERSION_SCES_53642
    /* matching device: the memory inputs keep each half's store behind the operation that reads the slot, so the
     * upper half is stored in the branch delay slot. */
    bool matchesHeld(Words left, Halves128 &slot, const Halves128 &b) const
    {
        bool same = false;
        u128 lo = b.lo;
        u128 hi = b.hi;
        Words mask = __builtin_mips5900_pceqw(left, (Words)lo);
        s128 packed;
        asm("ppach %0,$0,%1" : "=r"(packed) : "r"(mask), "m"(slot.lo));
        slot.lo = lo;
        u64 inverted;
        asm("nor %0,$0,%1" : "=r"(inverted) : "r"((u64)packed), "m"(slot.lo));
        s32 low;
        asm("sltiu %0,%1,1" : "=r"(low) : "r"(inverted), "m"(slot.hi));
        slot.hi = hi;
        if (low)
            same = equalHalf((Words)key.hi, hi) != 0;
        return same;
    }
#endif
    /* matching device: the memory inputs keep each half's store behind the operation that reads the slot. The flag is
     * cleared after the comparison and the mask stays in the register of the loaded half. */
    bool matchesCopied(Words left, Halves128 &slot, const Halves128 &b) const
    {
        u128 lo = b.lo;
        u128 hi = b.hi;
        register Words mask asm("t6") = left;
        asm("pceqw %0,%1,%2" : "=r"(mask) : "r"(mask), "r"(lo), "m"(slot.lo));
        s128 packed = (s128)__builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
        slot.lo = lo;
        s32 same;
        asm("move %0,$0" : "=r"(same) : "r"(packed));
        u64 inverted;
        asm("nor %0,$0,%1" : "=r"(inverted) : "r"((u64)packed), "r"(same));
        s32 low;
        asm("sltiu %0,%1,1" : "=r"(low) : "r"(inverted), "m"(slot.hi));
        slot.hi = hi;
        if (low)
            same = equalHalf((Words)key.hi, hi) != 0;
        return (u8)same;
    }
    bool matches(Words lo, const Name &b) const
    {
        return equalHalf(lo, b.lo) && equalHalf((Words)key.hi, b.hi);
    }
    /* matching device: "same" is an extra input of the low test, so its clear stays in the delay slot. */
    bool matchesDelayed(Words left, const Name &b) const
    {
        u128 right = b.lo;
        Words mask = __builtin_mips5900_pceqw(left, (Words)right);
        s128 packed;
        s32 same;
        s32 low;
        packed = (s128)__builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
        u64 inv;
        asm("nor %0,$0,%2" : "=r"(inv), "=r"(same) : "r"((u64)packed));
        asm("sltiu %0,%1,1" : "=r"(low) : "r"(inv), "r"(same));
        same = 0;
        if (low)
            same = equalHalf((Words)key.hi, b.hi) != 0;
        return (u8)same;
    }
};

extern "C" void func_004E2148(Screen *self)
{
    /* matching device: reuse the seven name temporaries. */
    Name slots[7];
    self->unkF4 = 0;
    self->unkF8 = 0;
    void *bank = func_002716BC();
    self->unk115 = (u8)func_003713F8(bank, slots[0] = D_006E3530) || D_006354FD;
#ifdef VERSION_SCES_53642
    self->unk117 = true;
#endif
    self->unk116 = false;
    {
        Words lo = (Words)self->key.lo;
        self->isGroup =
#ifdef VERSION_SCES_53642
            self->matchesHeld(lo, *(Halves128 *)&slots[0], *(const Halves128 *)&D_006E3550)
#else
            self->matchesDelayed(lo, slots[0] = D_006E3550)
#endif
            || self->matches(lo, slots[1] = D_006E3570) || self->matches(lo, slots[2] = D_006E3590) ||
            self->matches(lo, slots[3] = D_006E35B0) || self->matches(lo, slots[4] = D_006E35D0) ||
            self->matches(lo, slots[5] = D_006E35F0) || self->matches(lo, slots[6] = D_006E3610);
    }
    {
        Words lo = (Words)self->key.lo;
        self->isTitle =
            self->matchesCopied(lo, *(Halves128 *)&slots[6], *(const Halves128 *)&D_006E3630) || self->isGroup;
    }
    {
        Words lo = (Words)self->key.lo;
        self->isPair = self->matchesDelayed(lo, slots[6] = D_006E3650) || self->matches(lo, slots[5] = D_006E3670);
    }
    if (self->isGroup) {
        void *textures = func_00252E1C();
        Texture *texture = func_00252B3C(textures, D_006E36B0, func_00252C18(textures), 0);
        {
            Sprite sprite(texture);
            func_0026DF50(&sprite);
        }
        func_00288498(0x1E, 0x40, 0x40);
        func_002B43A0(self->label, D_006E36D0, D_006E36E0, 0x1E);
        self->flags |= 8;
        self->visible = 1;
    }
    slots[6] = D_006E3690;
    self->handle = func_0028A53C(func_0028A31C(), slots[6]);
    self->color = *func_00284224();
    Request request;
    func_00284230(&request);
}
