#include "common.h"

/* Query and result fields inferred from the virtual call at offset 0x1C. */
struct Query {
    u128 start;
    u128 end;
    void *ignore;
    u8 include, exclude;
};

/* Earlier virtual slots are placeholders. The query call selects the slot by offset. */
struct Item {
    virtual bool prior0(void *) = 0;
    virtual bool prior1(void *) = 0;
    virtual int prior2(Query *) = 0;
    virtual int prior3(Query *) = 0;
    virtual void prior4() = 0;
    virtual void prior5() = 0;
    virtual void prior6() = 0;
    virtual void test(Query *, f32 *, u128 *, u128 *, void *, void *, void *) = 0;
    void *owner;

    bool visible(void *other) const
    {
        return !other || other != owner;
    }
};

struct Hits { Item *items[128]; };

/* matching device: taking the lane address preserves the temporary stack slots. */
struct Ref { u128 *p; int i; };

extern "C" u128 func_0044BD80(u128, int, float);
extern "C" s32 func_00239A80(void *, u128, u128, Item **, int);
extern "C" u8 D_006490D0;

struct Array { u128 *start, *end, *limit; };
extern "C" {
void func_00462EF0(Array *, u128 *);
void func_00240F30(void *, u128 *, u128 *, void **, s32);
void func_0046327C(u128 *, u128 *, s32);
void func_004632AC(u128 *, s32);
}

static inline void release(Array &v)
{
    func_0046327C(v.start, v.end, 0);
    func_004632AC(v.start, v.limit - v.start);
}

extern "C" void func_002455AC(u8 *self, u128 start, u128 end, void *out, u8 exclude, void *ignore, u8 mode)
{
    Hits hits;
    int n = func_00239A80(self + 12, start, end, hits.items, 128);
    f32 fraction = 2.0f;
    u128 first, second, third, normal;
    void *owner;
    Ref a = { &start, 3 };
    start = func_0044BD80(start, 3, 1.0f);
    Ref b = { &end, 3 };
    end = func_0044BD80(end, 3, 1.0f);
    Query q;
    q.end = end;
    q.start = start;
    q.ignore = ignore;
    q.include = 0;
    q.exclude = exclude;
    D_006490D0 = mode;
    owner = 0;
    for (int i = 0; i < n; ++i) {
        Item *item = hits.items[i];
        if (item->visible(q.ignore))
            item->test(&q, &fraction, &first, &second, &third, &normal, &owner);
    }
    if (fraction <= 1.0f) {
        /* matching device: keep the two array headers 32 bytes apart. */
        struct { Array positions; u8 pad[20]; Array normals; } scratch;
        Array &positions = scratch.positions;
        Array &normals = scratch.normals;
        positions.start = 0;
        positions.end = 0;
        positions.limit = 0;
        normals.start = 0;
        normals.end = 0;
        normals.limit = 0;
        func_00462EF0(&positions, &first);
        func_00462EF0(&positions, &second);
        func_00462EF0(&positions, &third);
        func_00462EF0(&normals, &normal);
        func_00240F30(out, positions.start, normals.start, &owner, 1);
        release(normals);
        release(positions);
    }
}
