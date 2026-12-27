#include "m2c_ee_packed.h"
#include "name_compare.h"
#include "game/entity/parts.h"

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
        return sameName(command.a, n.a) && sameName(command.b, n.b);
    }

    bool hasDefaultKey() const { return emptyName(key.a) && emptyName(key.b); }
};

extern "C" {
extern const u128 D_00717770, D_00717780;
extern const char D_00717790[], D_00717798[], D_007177A0[], D_007177B0[];
extern const char D_007177B8[], D_007177C8[], D_007177D0[], D_007177E0[];
Entity *entities_findByName(Name *);
Name Octaword_fromText(const char *);
void ValueInterface_reqImm(ValuePart *, s128);
void ValueInterface_reqDst(ValuePart *, s128, f32);
void ValueInterface_reqVelocity(ValuePart *, s128);
void ValueInterface_reqLim(ValuePart *, s128, s128);
void SpringParam_construct(Record *);
Entity *getTrapSingle();
s32 SpringHolder_find(SpringHolderPart *, const Name &, Record *);
void *_Znwj(u32);
void ValueSpring_construct(void *, const Record *);
void ValueInterface_addSpring(ValuePart *, void *);
void ValueInterface_reqLoop(ValuePart *, s128);
void ValueInterface_addEvent(ValuePart *, const Name &, const Name &, const Name &, bool, f32);
void ValueInterface_watchRoller(ValuePart *, Name);
}

static inline void attach(ValuePart *target, const Record &data)
{
    void *item = _Znwj(0xA0);
    ValueSpring_construct(item, &data);
    ValueInterface_addSpring(target, item);
}

static inline f32 getX(s128 v)
{
    /* matching device: reuse the input register for the low lane. */
    register f32 x asm("t7");
    /* matching device: extract the low word before the transfer to the FPU. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

/* Gives the named command to the moving value of an object, for example a target, a speed, a limit, a spring or an
 * event, and ends at once. */
extern "C" bool OrderValue_run(Action *p)
{
    Entity *owner = entities_findByName(&p->owner);
    if (owner) {
        ValuePart *target = (ValuePart *)owner->query(D_00717770);
        if (p->matches(Octaword_fromText(D_00717790))) {
            ValueInterface_reqImm(target, p->position);
        } else if (p->matches(Octaword_fromText(D_00717798))) {
            ValueInterface_reqDst(target, p->position, getX(p->direction));
        } else if (p->matches(Octaword_fromText(D_007177A0))) {
            ValueInterface_reqVelocity(target, p->position);
        } else if (p->matches(Octaword_fromText(D_007177B0))) {
            ValueInterface_reqLim(target, p->position, p->direction);
        } else if (p->matches(Octaword_fromText(D_007177B8))) {
            if (p->hasDefaultKey()) {
                Record data;
                SpringParam_construct(&data);
                data.flag = false;
                data.b = m2c_ee_vec4_bits(1.5f, 0, 0, 0);
                attach(target, data);
            } else {
                Record data;
                SpringParam_construct(&data);
                SpringHolderPart *springs = (SpringHolderPart *)getTrapSingle()->query(D_00717780);
                Name key;
                key = p->key;
                if (!SpringHolder_find(springs, key, &data))
                    return true;
                attach(target, data);
            }
        } else if (p->matches(Octaword_fromText(D_007177C8))) {
            ValueInterface_reqLoop(target, p->position);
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
            ValueInterface_addEvent(target, first, second, third, flag, duration);
        } else if (p->matches(Octaword_fromText(D_007177E0))) {
            ValueInterface_watchRoller(target, p->last);
        }
    }
    return true;
}
