/* Collects the best scored actors near a point and starts an item for each new one. */
/* matching device: the folder's -fno-exceptions omits the cleanup of the hit list. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

struct Actor {
    u8 pad[0x48];
    s32 state;
};

struct Hit {
    Actor *actor;
    s32 part;
};

struct HitList;
extern "C" void func_0044BE94(HitList *) throw();

struct HitList {
    Hit *data;
    s32 count;
    bool active;
    ~HitList() { func_0044BE94(this); }
};

/* What the search looks for. */
struct Query {
    s128 center, direction;
    s32 mask;
    f32 radius, nearRange, farRange;
};

/* The outcome of testing one actor. */
struct Info {
    s128 point, normal;
    f32 score;
    s32 pad24[3];
};

struct Candidate {
    Info info;
    Actor *actor;
    Candidate() {}
};

struct Item {
    virtual void v0();
    virtual void Destroy() throw();
    u8 pad4[0x1C];
    s128 position;
};

struct Group {
    virtual void v0();
    virtual void v1();
    virtual bool Test(Actor *, Query *, Info *) throw();
    virtual Item *Create(Actor *, Query *, Info *) throw();
    Item **items;
    s32 count, limit;

    bool Check(Actor *actor, Query *query, Info *info)
    {
        bool passed;
        if (actor)
            passed = Test(actor, query, info);
        else
            passed = false;
        return passed;
    }
};

extern "C" {
void func_00352CA4(Group *) throw();
void func_0035368C(Group *, Query *) throw();
/* matching device: the radius comes second here, which orders the two argument loads; other callers declare it last. The registers are the same. */
HitList func_0028552C(s128, f32, void *, s32) throw();
/* matching device: the argument is declared as a pointer; the definition takes it as s32. */
s32 func_00221668(Actor *) throw();
s32 func_002216C0(Actor *) throw();
s32 func_00352D2C(Group *, Actor *) throw();
void func_00352BFC(Group *, s32) throw();
s32 func_00352AF8(Group *, Item *) throw();
/* matching device: the caller tests the whole word, so the result is s32; the definition returns u8. */
s32 func_00346D54(s32) throw();
/* matching device: the fourth argument is declared as s32; the definition takes it as u8. */
void func_003475C0(s32, s128, s128, s32, f32, f32, f32) throw();
/* matching device: the flag is an s32 ahead of the radius; the definition takes it last, as u8. The registers are the same. */
void func_00347580(s32, s128, s32, f32) throw();
}

static inline s32 lesser(s32 a, s32 b)
{
    Words low;
    s32 result;
    /* matching device: the packed minimum of two words. */
    asm("pminw %0,%1,%2" : "=r"(low) : "r"(a), "r"(b));
    /* matching device: take the low word of the packed result. */
    asm("sll %0,%1,0" : "=r"(result) : "r"(low));
    return result;
}

static inline s32 contains(Candidate *list, s32 count, Actor *actor)
{
    s32 found = 0;
    for (s32 i = 0; i < count; ++i)
        if (list[i].actor == actor)
            found = 1;
    return found;
}

static inline s32 lowest(Candidate *list, s32 count)
{
    s32 index = 0;
    f32 score = 99999.0f;
    for (s32 i = 0; i < count; ++i) {
        f32 value = list[i].info.score;
        if (value < score) {
            score = value;
            index = i;
        }
    }
    return index;
}

/* Returns how many items were added; a negative wanted count asks for as many as fit. */
extern "C" s32 func_003531A4(Group *self, Query *query, s32 wanted, u8 clear)
{
    if (wanted == 0)
        return 0;
    s32 most = wanted;
    if (most < 0)
        most = self->limit;
    else
        most = lesser(most, self->limit);
    if (clear)
        func_00352CA4(self);
    func_0035368C(self, query);

    s32 added = 0;
    HitList hits = func_0028552C(query->center, query->radius, 0, query->mask);
    if (hits.count > 0) {
        Candidate *list = new Candidate[most];
        for (s32 i = 0; i < most; ++i) {
            list[i].actor = 0;
            list[i].info.score = -1.0f;
        }
        for (s32 i = 0; i < hits.count; ++i) {
            Actor *actor = hits.data[i].actor;
            if (actor->state == 2 || func_00221668(actor) || func_002216C0(actor))
                continue;
            if (contains(list, most, actor))
                continue;
            Info info;
            if (self->Check(actor, query, &info)) {
                s32 index = lowest(list, most);
                if (list[index].info.score < info.score) {
                    list[index].info = info;
                    list[index].actor = actor;
                }
            }
        }
        for (s32 i = 0; i < most; ++i) {
            if (list[i].info.score >= 0.0f && func_00352D2C(self, list[i].actor) < 0) {
                Item *item = self->Create(list[i].actor, query, &list[i].info);
                if (item) {
                    if (self->limit <= self->count)
                        func_00352BFC(self, self->limit - 1);
                    if (!func_00352AF8(self, item)) {
                        item->Destroy();
                        break;
                    }
                    ++added;
                }
            }
        }
        delete[] list;
    }

    if (func_00346D54(1)) {
        func_003475C0(1, query->center, query->direction, 0, query->radius, query->nearRange, query->farRange);
        for (s32 i = 0; i < self->count; ++i)
            func_00347580(1, self->items[i]->position, 0, 5.0f);
    }
    return added;
}
