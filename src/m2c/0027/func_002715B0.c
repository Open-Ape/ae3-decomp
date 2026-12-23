/* Register the object's debug label, then add it to the lazily initialised global registry. */
#include "common.h"

typedef struct Name {
    u128 a, b;
} Name;

typedef struct Registry {
    s32 slots[16];
    s32 count;
} Registry;

extern char D_006ED508[];
extern s8 D_0072D478;
extern Registry D_00772670;

s32 sprintf(char *dst, const char *fmt, ...);
void *func_002716BC(void);
void Octaword_fromText(Name *dst, const char *str);
void func_00371424(void *table, Name *name, s32 on);
void func_00517E14(s32 *first, s32 *last, const s32 *value);
void func_00518344(Registry *r, void *obj);

void func_002715B0(void *obj)
{
    char buf[0x20];
    Name name;
    s32 init;
    void *table;

    sprintf(buf, D_006ED508, obj);
    table = func_002716BC();
    Octaword_fromText(&name, buf);
    func_00371424(table, &name, 1);
    if (!D_0072D478) {
        D_00772670.count = 0;
        init = 0;
        func_00517E14(D_00772670.slots, D_00772670.slots + 16, &init);
        D_0072D478 = 1;
    }
    func_00518344(&D_00772670, obj);
}
