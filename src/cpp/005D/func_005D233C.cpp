#include "m2c_ee_packed.h"
#include "mmi.h"

static inline s32 equal(s128 a, s128 b)
{
    s128 mask = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 flag;
    /* matching device: reduce a packed comparison to a scalar flag. */
    asm("sltiu %0,%1,1" : "=r"(flag) : "r"(~(u64)mask));
    return flag;
}

struct Name {
    s128 a, b;
    Name() {}
    Name(const Name &n) : a(n.a), b(n.b) {}
};

struct Record {
    Name name;
    f32 first, second;
    s128 a, b;
    bool flag;
};
struct Target;
struct Finder {
    virtual void slot0();
    virtual void slot1();
    virtual Target *find(u128);
};
struct Action {
    u8 pad0[0x50];
    Name owner, command, key;
    s128 position, direction;
    Name first;
    f32 duration;
    u8 padF4[12];
    Name second, third, last;
    bool flag;

    bool matches(const Name &n) const
    {
        return equal(command.a, n.a) && equal(command.b, n.b);
    }

    bool hasDefaultKey() const { return EQ128_ZERO(key.a) && EQ128_ZERO(key.b); }
};

extern "C" {
extern const u128 D_00717770, D_00717780;
extern const char D_00717790[], D_00717798[], D_007177A0[], D_007177B0[];
extern const char D_007177B8[], D_007177C8[], D_007177D0[], D_007177E0[];
Finder *entities_find_0020B150(Name *);
Name Octaword_fromText(const char *);
void func_0038A5D0(Target *, s128);
void func_0038A5E8(Target *, s128, f32);
void func_0038A548(Target *, s128);
void func_0038A43C(Target *, s128, s128);
void func_0037AE24(Record *);
Finder *func_0037D348();
s32 func_0037D0A8(Target *, const Name &, Record *);
void *_Znwj(u32);
void func_0037AFCC(void *, const Record *);
void func_0038A6B0(Target *, void *);
void func_0038A450(Target *, s128);
void func_0038A6D8(Target *, const Name &, const Name &, const Name &, bool, f32);
void func_0038A6B8(Target *, Name);
}

static inline void attach(Target *target, const Record &data)
{
    void *item = _Znwj(0xA0);
    func_0037AFCC(item, &data);
    func_0038A6B0(target, item);
}

static inline f32 getX(s128 v)
{
    /* matching device: reuse the input register for the low lane. */
    register f32 x asm("t7");
    /* matching device: extract the low word before the transfer to the FPU. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

extern "C" bool func_005D233C(Action *p)
{
    Finder *owner = entities_find_0020B150(&p->owner);
    if (owner) {
        Target *target = owner->find(D_00717770);
        if (p->matches(Octaword_fromText(D_00717790))) {
            func_0038A5D0(target, p->position);
        } else if (p->matches(Octaword_fromText(D_00717798))) {
            func_0038A5E8(target, p->position, getX(p->direction));
        } else if (p->matches(Octaword_fromText(D_007177A0))) {
            func_0038A548(target, p->position);
        } else if (p->matches(Octaword_fromText(D_007177B0))) {
            func_0038A43C(target, p->position, p->direction);
        } else if (p->matches(Octaword_fromText(D_007177B8))) {
            if (p->hasDefaultKey()) {
                Record data;
                func_0037AE24(&data);
                data.flag = false;
                data.b = m2c_ee_vec4_bits(1.5f, 0, 0, 0);
                attach(target, data);
            } else {
                Record data;
                func_0037AE24(&data);
                Target *table = func_0037D348()->find(D_00717780);
                Name key;
                key = p->key;
                if (!func_0037D0A8(table, key, &data))
                    return true;
                attach(target, data);
            }
        } else if (p->matches(Octaword_fromText(D_007177C8))) {
            func_0038A450(target, p->position);
        } else if (p->matches(Octaword_fromText(D_007177D0))) {
            /* Capture all six halves before writing the three outgoing copies. */
            Name third, second, first;
            s128 firstLo = p->first.a;
            s128 firstHi = p->first.b;
            s128 secondLo = p->second.a;
            s128 secondHi = p->second.b;
            s128 thirdLo = p->third.a;
            s128 thirdHi = p->third.b;
            f32 duration = p->duration;
            bool flag = p->flag;
            /* matching device: finish reading the scalar arguments before the outgoing name stores. */
            asm("" : "+f"(duration) : "r"(flag));
            first.a = firstLo;
            first.b = firstHi;
            second.a = secondLo;
            second.b = secondHi;
            third.a = thirdLo;
            third.b = thirdHi;
            func_0038A6D8(target, first, second, third, flag, duration);
        } else if (p->matches(Octaword_fromText(D_007177E0))) {
            func_0038A6B8(target, p->last);
        }
    }
    return true;
}
