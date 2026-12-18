#include "common.h"

/* The ranges and callback offsets are inferred from the seven traversal loops. */
struct Range {
    u8 **begin, **end, **capacity;
    /* matching device: inline the size calculation into each range test. */
    __attribute__((always_inline)) u32 size() const { return end - begin; }

    /* matching device: form the byte offset separately to retain the base register. */
    __attribute__((always_inline)) u8 *operator[](u32 i) const
    {
        u32 offset = i * sizeof(*begin);
        return *(u8 **)((u8 *)begin + offset);
    }
};

struct Iterator {
    u8 **p;
    Iterator(u8 **ptr) : p(ptr) {}
    u8 *operator*() const { return *p; }
    Iterator &operator++() { ++p; return *this; }
    bool operator!=(const Iterator &o) const { return p != o.p; }
};

struct Collection {
    u8 pad[0x20];
    Range first;
    u8 pad2C[0x14];
    Range second;
    u8 pad4C[0x1C];
    Range third, fourth, fifth, sixth, seventh;
    u8 *tail;
};

struct Item {
    virtual void slot0();
    virtual void slot1();
    virtual void update(f32);
};

extern "C" {
void func_0025FE58(void *, f32);
void func_00260084(void *, f32);
void func_0026024C(void *, f32);
void func_002604AC(void *, f32);
void func_00263178(void *, f32);
void func_00514060(void *, f32);
}

/* matching device: enter at the count test to share a single bounds check
 * across iterations. Callbacks may change the range. */
#define WALK(p, group, item, body)    \
    do {                              \
        u32 i = 0;                    \
        goto test_##group;            \
    loop_##group: {                   \
        u8 *item = p->group[i];       \
        body                          \
        ++i;                          \
    }                                 \
    test_##group:                     \
        if (i < p->group.size())      \
            goto loop_##group;        \
    } while (0)

extern "C" void func_005133F8(Collection *p, f32 time)
{
    for (Iterator it(p->first.begin); it != Iterator(p->first.end); ++it)
        func_00263178(*it, time);

    WALK(p, second, item, {
        func_00514060(item, time);
    });
    WALK(p, third, item, {
        func_00260084(item + 0x80, time);
        func_0025FE58(item + 0x50, time);
    });
    WALK(p, fourth, item, {
        func_00260084(item + 0x80, time);
    });
    WALK(p, fifth, item, {
        func_0025FE58(item + 0x30, time);
        func_0026024C(item + 0x60, time);
        func_00260084(item + 0x64, time);
        func_002604AC(item + 0x68, time);
    });
    WALK(p, sixth, item, {
        ((Item *)item)->update(time);
    });
    WALK(p, seventh, item, {
        func_0025FE58(item + 0x20, time);
        func_0026024C(item + 0x50, time);
        func_00260084(item + 0x54, time);
    });

    u8 *tail = p->tail;
    if (tail) {
        func_0026024C(tail, time);
        func_002604AC(tail + 4, time);
    }
}

#undef WALK
