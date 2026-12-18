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
Iterator func_004C8F68(Map *, const u32 &);
u32 func_004C8FD4(Map *, const u32 &);
}

extern "C" void func_001E2194(char *p)
{
    const u32 &k = (u32)p;
    if (func_004C8F68(&D_0073A050, k) != D_0073A050.end()) {
        func_004C8FD4(&D_0073A050, k);
        D_0063F908++;
        if (p != 0) {
            _ZdaPv(p);
        }
    }
}
