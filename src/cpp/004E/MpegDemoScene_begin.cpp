#include "common.h"
#include "name_compare.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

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
extern bool preference_prefer_wide;
void *getGameValues();
s32 Variables_getNumber(void *, const Name &);
void *fileReader();
s32 FileReader_getDefaultAllocator(void *);
Texture *FileReader_load(void *, const char *, s32, s32);
void PackageReader_construct(Sprite *, void *) throw();
void PackageReader_addResources(Sprite *) throw();
void PackageReader_destruct(Sprite *) throw();
void spriteLayers_create(s32, s32, s32);
void NamedLayout_load(void *, const char *, const char *, s32);
void *getTexDb();
s32 TexDb_find(void *, const Name &);
const Color *screen_getOptions();
void screen_setOptions(const Request *);
}
struct Sprite {
    s32 words[4];
    Sprite(void *p) { PackageReader_construct(this, p); }
    ~Sprite() { PackageReader_destruct(this); }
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
            same = sameName(key.hi, hi);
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
            same = sameName(key.hi, hi) != 0;
        return (u8)same;
    }
    bool matches(Words lo, const Name &b) const
    {
        return sameName((u128)lo, b.lo) && sameName(key.hi, b.hi);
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
            same = sameName(key.hi, b.hi) != 0;
        return (u8)same;
    }
};

/* Finds out what kind of film it is, loads the title picture for the play demos and sets the output mode for films. */
extern "C" void MpegDemoScene_begin(Screen *self)
{
    /* matching device: reuse the seven name temporaries. */
    Name slots[7];
    self->unkF4 = 0;
    self->unkF8 = 0;
    void *bank = getGameValues();
    self->unk115 = (u8)Variables_getNumber(bank, slots[0] = D_006E3530) || preference_prefer_wide;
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
        void *textures = fileReader();
        Texture *texture = FileReader_load(textures, D_006E36B0, FileReader_getDefaultAllocator(textures), 0);
        {
            Sprite sprite(texture);
            PackageReader_addResources(&sprite);
        }
        spriteLayers_create(0x1E, 0x40, 0x40);
        NamedLayout_load(self->label, D_006E36D0, D_006E36E0, 0x1E);
        self->flags |= 8;
        self->visible = 1;
    }
    slots[6] = D_006E3690;
    self->handle = TexDb_find(getTexDb(), slots[6]);
    self->color = *screen_getOptions();
    Request request;
    screen_setOptions(&request);
}
