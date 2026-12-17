#include "common.h"

struct Query {
    u128 start;
    void *ignore;
    u8 include, exclude;
};

struct Item {
    virtual int test(Query *) = 0;
    u32 owner;
    u32 data;
    u32 pad;
    u8 include, exclude;

    bool accepts(u8 a, u8 b) const
    {
        return (a & include) && !(b & exclude);
    }

    bool visible(void *other) const
    {
        return !other || other != (void *)owner;
    }
};

struct Hits {
    Item *items[128];
    void *owners[128];
    void *data[128];
};

struct Ref { u128 *p; int i; };

extern "C" u128 func_0044BD80(u128, int, float);
extern "C" int func_002399E8(void *, u128, Item **, int);
extern "C" void func_00240E7C(void *, void **, void **, int);

extern "C" bool func_002447A0(u8 *self, u128 start, u8 include, u8 exclude, void *ignore, void *out)
{
    Hits hits;
    if (!include || exclude == 255)
        return false;

    Ref a;
    a.p = &start;
    a.i = 3;
    /* matching device: materialize the lane reference before updating the packed point. */
    asm("" : "+m"(a));
    start = func_0044BD80(start, 3, 1.0f);
    int n = func_002399E8(self + 12, start, hits.items, 128);
    Query q;
    q.start = start;
    q.ignore = ignore;
    q.include = include;
    q.exclude = exclude;
    int count = 0;
    for (int i = 0; i < n; ++i) {
        Item *item = hits.items[i];
        if (item->accepts(q.include, q.exclude) && item->visible(q.ignore) && (item->test(&q) & 255)) {
            hits.owners[count] = (void *)item->owner;
            hits.data[count] = (void *)item->data;
            ++count;
        }
    }
    if (out)
        func_00240E7C(out, hits.owners, hits.data, count);
    return count != 0;
}
