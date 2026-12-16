#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_00159C20(void);
typedef struct { u8 *text; } String;
String *func_004E1DA0(String *, void *, String *);
void func_00626C68();
void func_00626C70();
void func_00626D48();
void func_00627128();
void lua_pushstring(s32, void *);
extern u8 D_0072BFB4;

s32 func_004E1B08(void *self, s32 vm) {
    u8 sp[0x30] __attribute__((aligned(16)));

    String *result = (String *)(sp + 0x20);
    func_00627128(sp, func_00159C20(), (sp + 0x10));
    /* matching device: keep the terminator reference before the lookup for argument scheduling. */
    u8 *terminator = &D_0072BFB4;
    func_004E1DA0(result, self, (String *)sp);
    u8 *text = result->text;
    s32 length = M2C_FIELD(text, s32 *, -0xC);
    text[length] = *terminator;
    lua_pushstring(vm, result->text);
    func_00626D48(result->text - 0xC, (sp + 0x10));
    func_00626C70((sp + 0x10));
    func_00626C68(result);
    func_00626D48(((String *)sp)->text - 0xC, (sp + 0x10));
    func_00626C70((sp + 0x10));
    func_00626C68(sp);
    return 1;
}
