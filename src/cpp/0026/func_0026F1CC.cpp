// func_0026F1CC and func_0026F298: constructor (base-object and complete-object copies) that keeps its source and
// takes a copy of the source's two 0x70-byte entries. (placeholder class names; see tools/cpp_dtors.py)
#include "common.h"

struct Vec4 {
    u128 v;
    Vec4() {}
    Vec4 &operator=(const Vec4 &o)
    {
        v = o.v;
        return *this;
    }
};

struct Entry {
    Vec4 f00, f10, f20, f30, f40, f50, f60;
    Entry() {}
};

struct Source;

extern "C" Entry func_00517DA8(Source *, s32);

struct B_0026F1CC {
    Source *source;
    Entry entries[2];
    B_0026F1CC(Source *s);
};

B_0026F1CC::B_0026F1CC(Source *s) : source(s)
{
    for (s32 i = 0; i < 2; i++) {
        // written as integer address arithmetic: the offset is added before the object address (addu s0,s0,s2)
        *(Entry *)(i * sizeof(Entry) + (u32)this + 0x10) = func_00517DA8(s, i);
    }
}
