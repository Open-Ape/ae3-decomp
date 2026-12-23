/* Build a character model from its profile record: place it, set its display flags and attach the parts that have
   a name. */
#include "common.h"

typedef int Words __attribute__((vector_size(16)));

static inline bool emptyHalf(Words value)
{
    Words mask = __builtin_mips5900_pceqw(value, (Words)(s128)0);
    s32 result;
    /* matching device: reduce the packed masks to one flag. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(mask));
    return result;
}

/* The same test for the first half of the last part name. */
static inline bool emptyLastHalf(Words value)
{
    Words mask = __builtin_mips5900_pceqw(value, (Words)(s128)0);
    s32 result;
    /* matching device: reduce the packed masks and keep the final comparison out of v0 and t0. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(mask) : "v0", "t0");
    return result;
}

struct Name { Words lo, hi; };
struct Profile { u8 pad[0x200]; Name body, part[8]; };
struct Model {
    u8 pad[0x80];
    s128 position;
    u8 pad90[0x11];
    bool flagA1;
    u8 padA2[0xA];
    bool flagAC;
    u8 padAD[0xF];
    bool flagBC;
    u8 padBD[0x60];
    bool flag11D;
};

extern "C" {
extern const char D_006EF970[];
s32 func_001CEC08();
/* matching device: the definition returns the object address as an integer. */
void *func_00246F88(const char *, s32);
/* matching device: the definition takes the name by value, which the caller passes by address. */
Profile *func_001CEBC4(void *, const Name *);
Model *_Znwj(u32);
void Octaword_fromText(Name *, const char *);
/* matching device: the definition takes the two names as plain words. */
void func_00275460(Model *, void *, s128, s128, const Name *, const Name *);
s32 func_00276780(Model *, const Name *);
}

static inline bool empty(const Words *lo, const Words *hi)
{
    return emptyHalf(*lo) && emptyHalf(*hi);
}

static inline bool emptyLast(const Words *lo, const Words *hi)
{
    return emptyLastHalf(*lo) && emptyHalf(*hi);
}

static inline void addPart(Model *model, const Name &key)
{
    if (!empty(&key.lo, &key.hi))
        func_00276780(model, &key);
}

extern "C" Model *func_00291F2C(const Name *key, const s128 *a, const s128 *b, const s128 *position)
{
    Name name;
    void *db = func_00246F88(D_006EF970, func_001CEC08());
    name = *key;
    Profile *profile = func_001CEBC4(db, &name);
    Model *model = _Znwj(0x180);
    Octaword_fromText(&name, 0);
    func_00275460(model, 0, *a, *b, &profile->body, &name);
    model->position = *position;
    model->flagAC = true;
    model->flag11D = false;
    model->flagBC = false;
    model->flagA1 = false;

    addPart(model, profile->part[0]);
    addPart(model, profile->part[1]);
    addPart(model, profile->part[2]);
    addPart(model, profile->part[3]);
    addPart(model, profile->part[4]);
    addPart(model, profile->part[5]);
    addPart(model, profile->part[7]);
    const Name &last = profile->part[6];
    if (!emptyLast(&last.lo, &last.hi))
        func_00276780(model, &last);
    return model;
}
