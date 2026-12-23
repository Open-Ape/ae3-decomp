#include "m2c_ee_packed.h"

namespace EffectTags {


/* matching device: compare four packed words and pack the comparison mask into the low 64 bits. */
static inline s64 equalLow(s128 a, s128 b)
{
    u64 bits = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    u64 n;
    /* matching device: keep the inversion separate so the branch can pair with a store. */
    asm("nor %0,$0,%1" : "=r"(n) : "r"(bits));
    s64 result = 0;
    if (n == 0) {
        result = 1;
        bits = 0; /* matching device: defer the zero-test conversion until after combine. */
    }
    return result;
}

static inline s32 equalHigh(s128 a, s128 b)
{
    u64 bits = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    u64 n = ~bits;
    /* matching device: reduce the packed comparison to a single flag. */
    __asm__("sltiu %0,%1,1" : "=r"(result) : "r"(n));
    return result;
}

struct Name {
    s128 lo, hi;
    s32 operator==(const Name &n) const
    {
        return equalLow(lo, n.lo) && equalHigh(hi, n.hi);
    }
};

static inline s32 matches(s128 lo, s128 hi, const Name &n)
{
    return equalLow(lo, n.lo) && equalHigh(hi, n.hi);
}

/* The tag names and argument positions identify the effect and emitter fields. */
struct Effect {
    Name name;
    u8 pad[0xF0 - sizeof(Name)];
    s32 id;
};

struct Handler {
    u8 pad[8];
    Effect *effect;
    void *emitter;
    Name tag;
    u8 pad30[4];
    u8 common, devInfo;
};

extern "C" {
extern Name D_006CD660, D_006CD680, D_006CD6A0, D_006CD6C0;
extern Name D_006CD6E0, D_006CD700, D_006CD720, D_006CD740;
void Octaword_fromText(Name *, const char *);
s32 func_0015FE90(const char *);
void SpriteEmitter_construct(void *, const Name &);
void PolylineEmitter_construct(void *, const Name &);
void CylinderEmitter_construct(void *, const Name &);
}

extern "C" void func_0015FF18(Handler *self, const char *tag, const char **args)
{
    /* matching device: reuse the same stack slots for tag, argument and constant copies. */
    Name tmp[10];
    Octaword_fromText(&tmp[0], tag);
    self->tag = tmp[0];
    s128 high = tmp[0].hi;
    tmp[1] = D_006CD660; /* Element */
    tmp[0] = tmp[1];
    if (matches(self->tag.lo, self->tag.hi, tmp[0])) {
        Octaword_fromText(&tmp[2], args[3]);
        tmp[4] = D_006CD680; /* SpriteEmitter */
        tmp[3] = tmp[4];
        if (tmp[2] == tmp[3]) {
            void *p = ::operator new(0x390);
            Octaword_fromText(&tmp[5], args[1]);
            SpriteEmitter_construct(p, tmp[5]);
            self->emitter = p;
        }
        Octaword_fromText(&tmp[5], args[3]);
        tmp[3] = D_006CD6A0; /* PolylineEmitter */
        tmp[4] = tmp[3];
        if (tmp[5] == tmp[4]) {
            void *p = ::operator new(0x400);
            Octaword_fromText(&tmp[2], args[1]);
            PolylineEmitter_construct(p, tmp[2]);
            self->emitter = p;
        } else {
            Octaword_fromText(&tmp[2], args[3]);
            tmp[7] = D_006CD6C0; /* CylinderEmitter */
            tmp[6] = tmp[7];
            if (tmp[2] == tmp[6]) {
                void *p = ::operator new(0x440);
                Octaword_fromText(&tmp[8], args[1]);
                CylinderEmitter_construct(p, tmp[8]);
                self->emitter = p;
            }
        }
        return;
    }

    tmp[7] = D_006CD6E0; /* EffObject */
    tmp[8] = tmp[7];
    if (matches(self->tag.lo, high, tmp[8])) {
        Effect *effect = self->effect;
        Octaword_fromText(&tmp[6], args[1]);
        effect->name = tmp[6];
        self->emitter = 0;
        return;
    }

    tmp[5] = D_006CD700; /* Efx */
    tmp[6] = tmp[5];
    if (matches(self->tag.lo, high, tmp[6])) {
        Effect *effect = self->effect;
        effect->id = func_0015FE90(args[1]);
        return;
    }

    s128 low = self->tag.lo;
    tmp[3] = D_006CD720; /* Common */
    tmp[4] = tmp[3];
    if (matches(low, high, tmp[4])) {
        self->common = 1;
    } else {
        tmp[9] = D_006CD740; /* DevInfo */
        tmp[2] = tmp[9];
        if (matches(low, high, tmp[2]))
            self->devInfo = 1;
    }
}

} // namespace EffectTags
