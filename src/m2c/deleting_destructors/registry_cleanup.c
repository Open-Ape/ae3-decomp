/* matching device: -fno-optimize-sibling-calls */
#include "common.h"

extern void _ZdlPv(void *);

extern void **D_00698220[];
extern void **func_005B9C10(void **, void **, void **, int);
extern void func_005B9E88(void *);
extern void *memmove(void *, const void *, unsigned int);

void func_0036D520(void **owner) {
    void *obj = *owner;
    if (obj) {
        void *key = obj;
        void **at = func_005B9C10(D_00698220[0], D_00698220[1], &key, 0);
        void **next = at + 1;
        if (next != D_00698220[1])
            memmove(at, next, (char *)D_00698220[1] - (char *)next);
        --D_00698220[1];
        func_005B9E88((char *)obj + 0x200);
        _ZdlPv(obj);
    }
}

extern void func_00401058(int);
extern void func_001DDB60(void *);
extern void func_001F2580(void *);

void func_005B62E0(void **owner) {
    if (owner[5]) {
        int handle = (int)owner[3];
        void *obj;
        if (handle != -1) func_00401058(handle);
        obj = owner[5];
        if (obj) {
            func_001DDB60(obj);
            _ZdlPv(obj);
        }
        owner[5] = 0;
    }
    func_001F2580(owner+1);
}
