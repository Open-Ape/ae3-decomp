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

#ifdef VERSION_SCPS_15096
String *func_00627248(String *, const char *, u32);
u32 strlen(const char *);
extern s32 D_006354CC;

static inline void Assign(String *string, const char *text)
{
    func_00627248(string, text, strlen(text));
}

/* An older form: pushes a region name chosen by the mode instead of a looked-up text. */
s32 script_LocaleInfo_getID(void *self, s32 vm) {
    struct {
        String name;
        u8 pad[0xC];
        u8 allocator[0x10];
    } sp __attribute__((aligned(16)));

    func_00627128(&sp.name, "JP", sp.allocator);
    switch (D_006354CC) {
    case 0:
        Assign(&sp.name, "JP");
        break;
    case 1:
        Assign(&sp.name, "JP2");
        break;
    case 2:
        Assign(&sp.name, "US");
        break;
    }
    u8 *text = sp.name.text;
    s32 length = M2C_FIELD(text, s32 *, -0xC);
    text[length] = D_0072BFB4;
    lua_pushstring(vm, sp.name.text);
    func_00626D48(sp.name.text - 0xC, sp.allocator);
    func_00626C70(sp.allocator);
    func_00626C68(&sp.name);
    return 1;
}
#else
s32 script_LocaleInfo_getID(void *self, s32 vm) {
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
#endif
