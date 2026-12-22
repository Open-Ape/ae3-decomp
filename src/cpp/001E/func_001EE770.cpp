// Finds an object by its 32-byte name in the vector at 0x0063F980. Returns 0 when no object has that name.
#include "common.h"
#include "m2c_ee_packed.h"

static inline s32 Eq128(s128 a, s128 b)
{
    s128 t = m2c_ee_pceqw(a, b);
    s32 r;
    /* matching device: reduce the four comparison lanes to one flag. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

struct Name {
    s128 a, b;
    bool operator==(const Name &o) const { return Eq128(a, o.a) && Eq128(b, o.b); }
};

struct Item {
    u8 pad00[0x10];
    Name name;
    Name getName() const { return name; }
};

struct Iterator {
    Item **p;
    Iterator(Item **q) : p(q) {}
    bool operator!=(const Iterator &o) const { return p != o.p; }
    Iterator &operator++()
    {
        ++p;
        return *this;
    }
    Item *&operator*() const { return *p; }
};

struct ItemVector {
    Item **first, **last, **limit;
    Iterator begin() { return Iterator(first); }
    Iterator end() { return Iterator(last); }
};

extern "C" {
extern ItemVector D_0063F980;

Item *func_001EE770(Name name)
{
    for (Iterator it = D_0063F980.begin(); it != D_0063F980.end(); ++it) {
        Item *item = *it;
        if (item->getName() == name)
            return item;
    }
    return 0;
}
}
