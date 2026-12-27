#include "common.h"
#include "m2c_macros.h"

M2C_UNK *language_getCode(void);
typedef struct { u8 *text; } String;
String *script_LocaleInfo_getID_toUpper(String *, void *, String *);
void allocator_destruct_base_Char();
void allocator_destruct_Char();
void string_Rep_M_dispose();
void string_constructWithCString();
void lua_pushstring(s32, void *);
extern u8 D_0072BFB4;

#ifdef VERSION_SCPS_15096
String *string_assignCharsN(String *, const char *, u32);
u32 strlen(const char *);
extern s32 language_current;

static inline void Assign(String *string, const char *text)
{
    string_assignCharsN(string, text, strlen(text));
}

/* An older form: pushes a region name chosen by the mode instead of a looked-up text. */
s32 script_LocaleInfo_getID(void *self, s32 vm) {
    struct {
        String name;
        u8 pad[0xC];
        u8 allocator[0x10];
    } sp __attribute__((aligned(16)));

    string_constructWithCString(&sp.name, "JP", sp.allocator);
    switch (language_current) {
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
    string_Rep_M_dispose(sp.name.text - 0xC, sp.allocator);
    allocator_destruct_Char(sp.allocator);
    allocator_destruct_base_Char(&sp.name);
    return 1;
}
#else
s32 script_LocaleInfo_getID(void *self, s32 vm) {
    u8 sp[0x30] __attribute__((aligned(16)));

    String *result = (String *)(sp + 0x20);
    string_constructWithCString(sp, language_getCode(), (sp + 0x10));
    /* matching device: keep the terminator reference before the lookup for argument scheduling. */
    u8 *terminator = &D_0072BFB4;
    script_LocaleInfo_getID_toUpper(result, self, (String *)sp);
    u8 *text = result->text;
    s32 length = M2C_FIELD(text, s32 *, -0xC);
    text[length] = *terminator;
    lua_pushstring(vm, result->text);
    string_Rep_M_dispose(result->text - 0xC, (sp + 0x10));
    allocator_destruct_Char((sp + 0x10));
    allocator_destruct_base_Char(result);
    string_Rep_M_dispose(((String *)sp)->text - 0xC, (sp + 0x10));
    allocator_destruct_Char((sp + 0x10));
    allocator_destruct_base_Char(sp);
    return 1;
}
#endif
