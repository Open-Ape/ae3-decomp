#include "common.h"

struct Iterator {
    void *n;
    Iterator() {}
    Iterator(void *x) : n(x) {}
    Iterator(const Iterator &o) : n(o.n) {}
    bool operator!=(const Iterator &o) const { return n != o.n; }
};
struct Map {
    void *hdr;
    Iterator end() { return Iterator(hdr); }
};
extern "C" {
extern Map D_0073A050;
extern s32 D_0063F908;
void _ZdaPv(void *);
Iterator TextMemoryMap_find(Map *, const u32 &);
u32 TextMemoryMap_erase(Map *, const u32 &);
}

/* Frees memory of a text; an address that was not entered, or was freed already, is left alone. */
extern "C" void textMemory_free(char *p)
{
    const u32 &k = (u32)p;
    if (TextMemoryMap_find(&D_0073A050, k) != D_0073A050.end()) {
        TextMemoryMap_erase(&D_0073A050, k);
        D_0063F908++;
        if (p != 0) {
            _ZdaPv(p);
        }
    }
}
