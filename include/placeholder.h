#ifndef PLACEHOLDER_H
#define PLACEHOLDER_H

#include "common.h"

// A field of a struct whose layout isn't known yet, by byte offset. Replace with real
// members once the type is identified.
#define FIELD(base, type, offset) (*(type*)((u8*)(base) + (offset)))

// An entry of a vtable written out as data (tools/data_to_cpp.py).
typedef void (*UnkVtableEntry)();

// Stand-in for a polymorphic object whose class isn't known yet. A virtual call through
// vtable slot N (byte offset 4 * N from the vtable pointer) is written obj->vfuncN().
// Nothing defines these, so no vtable is emitted.
class UnkVirtual {
public:
    virtual void vfunc00();
    virtual void vfunc01();
    virtual void vfunc02();
    virtual void vfunc03();
    virtual void vfunc04();
    virtual void vfunc05();
    virtual void vfunc06();
    virtual void vfunc07();
    virtual void vfunc08();
    virtual void vfunc09();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void vfunc21();
    virtual void vfunc22();
    virtual void vfunc23();
    virtual void vfunc24();
    virtual void vfunc25();
    virtual void vfunc26();
    virtual void vfunc27();
    virtual void vfunc28();
    virtual void vfunc29();
    virtual void vfunc30();
    virtual void vfunc31();
    virtual void vfunc32();
    virtual void vfunc33();
    virtual void vfunc34();
    virtual void vfunc35();
    virtual void vfunc36();
    virtual void vfunc37();
    virtual void vfunc38();
    virtual void vfunc39();
    virtual void vfunc40();
    virtual void vfunc41();
    virtual void vfunc42();
    virtual void vfunc43();
    virtual void vfunc44();
    virtual void vfunc45();
    virtual void vfunc46();
    virtual void vfunc47();
    virtual void vfunc48();
    virtual void vfunc49();
    virtual void vfunc50();
    virtual void vfunc51();
    virtual void vfunc52();
    virtual void vfunc53();
    virtual void vfunc54();
    virtual void vfunc55();
    virtual void vfunc56();
    virtual void vfunc57();
    virtual void vfunc58();
    virtual void vfunc59();
    virtual void vfunc60();
    virtual void vfunc61();
    virtual void vfunc62();
    virtual void vfunc63();
};

// The same, for virtual functions whose result is used: returning a value changes how
// GCC allocates registers for the call.
class UnkVirtualRet {
public:
    virtual s32 vfunc00();
    virtual s32 vfunc01();
    virtual s32 vfunc02();
    virtual s32 vfunc03();
    virtual s32 vfunc04();
    virtual s32 vfunc05();
    virtual s32 vfunc06();
    virtual s32 vfunc07();
    virtual s32 vfunc08();
    virtual s32 vfunc09();
    virtual s32 vfunc10();
    virtual s32 vfunc11();
    virtual s32 vfunc12();
    virtual s32 vfunc13();
    virtual s32 vfunc14();
    virtual s32 vfunc15();
    virtual s32 vfunc16();
    virtual s32 vfunc17();
    virtual s32 vfunc18();
    virtual s32 vfunc19();
    virtual s32 vfunc20();
    virtual s32 vfunc21();
    virtual s32 vfunc22();
    virtual s32 vfunc23();
    virtual s32 vfunc24();
    virtual s32 vfunc25();
    virtual s32 vfunc26();
    virtual s32 vfunc27();
    virtual s32 vfunc28();
    virtual s32 vfunc29();
    virtual s32 vfunc30();
    virtual s32 vfunc31();
    virtual s32 vfunc32();
    virtual s32 vfunc33();
    virtual s32 vfunc34();
    virtual s32 vfunc35();
    virtual s32 vfunc36();
    virtual s32 vfunc37();
    virtual s32 vfunc38();
    virtual s32 vfunc39();
    virtual s32 vfunc40();
    virtual s32 vfunc41();
    virtual s32 vfunc42();
    virtual s32 vfunc43();
    virtual s32 vfunc44();
    virtual s32 vfunc45();
    virtual s32 vfunc46();
    virtual s32 vfunc47();
    virtual s32 vfunc48();
    virtual s32 vfunc49();
    virtual s32 vfunc50();
    virtual s32 vfunc51();
    virtual s32 vfunc52();
    virtual s32 vfunc53();
    virtual s32 vfunc54();
    virtual s32 vfunc55();
    virtual s32 vfunc56();
    virtual s32 vfunc57();
    virtual s32 vfunc58();
    virtual s32 vfunc59();
    virtual s32 vfunc60();
    virtual s32 vfunc61();
    virtual s32 vfunc62();
    virtual s32 vfunc63();
};

#endif /* PLACEHOLDER_H */
