#include "common.h"

struct Name {
    u128 a, b;
    Name() : a(0), b(0) {}
};

struct Obj10 {
    unsigned char raw[0x10];
};

extern "C" {
extern char D_006E0AB8[];
extern char D_006E34A8[];
extern char D_006E34B0[];
void LuaTable_construct(void *, s32) throw();
void LuaTable_destruct(Obj10 *) throw();
Name LuaTable_getName(Obj10 *, const char *, Name) throw();
f32 LuaTable_getNumber(Obj10 *, const char *, f32) throw();
void LuaTable_getInteger(Obj10 *, const char *, s32) throw();
}

extern "C" s32 script_BindTester(s32 arg0, s32 arg1)
{
    Obj10 o;
    LuaTable_construct(&o, arg1);
    LuaTable_getName(&o, D_006E0AB8, Name());
    LuaTable_getNumber(&o, D_006E34A8, 0.0f);
    LuaTable_getInteger(&o, D_006E34B0, 0);
    LuaTable_destruct(&o);
    return 0;
}
