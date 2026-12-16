#include "common.h"

struct Query {
    u128 start;
    u128 end;
    f32 radius;
    void *ignore;
    u8 include, exclude;
};

struct Item {
    virtual bool prior0(void *) = 0;
    virtual bool prior1(void *) = 0;
    virtual bool prior2(void *) = 0;
    virtual int test(Query *) = 0;
    /* matching device: load both words before writing the result pointers. */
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

/* matching device: taking the lane address preserves the temporary stack slots. */
struct Ref { u128 *p; int i; };

extern "C" u128 func_0044BD80(u128, int, float);
extern "C" s32 func_00239ACC(void *, u128, u128, Item **, int, f32);
extern "C" void func_00240E7C(void *, void **, void **, int);

extern "C" bool func_00244CA8(u8 *self, u128 start, u128 end, f32 radius, u8 include, u8 exclude, void *ignore, void *out)
{
    Hits hits;
    if (!include || exclude == 255)
        return false;

    int n = func_00239ACC(self + 12, start, end, hits.items, 128, radius);
    Ref a = { &start, 3 };
    start = func_0044BD80(start, 3, 1.0f);
    Ref b = { &end, 3 };
    end = func_0044BD80(end, 3, 1.0f);
    Query q;
    q.start = start;
    q.end = end;
    q.radius = radius;
    q.ignore = ignore;
    q.include = include;
    q.exclude = exclude;
    int count = 0;
    for (int i = 0; i < n; ++i) {
        Item *item = hits.items[i];
        if (item->accepts(include, exclude) && item->visible(q.ignore) && (item->test(&q) & 255)) {
            hits.owners[count] = (void *)item->owner;
            hits.data[count] = (void *)item->data;
            ++count;
        }
    }
    if (out)
        func_00240E7C(out, hits.owners, hits.data, count);
    return count != 0;
}
