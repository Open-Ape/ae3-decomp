#include "common.h"

typedef struct { u128 a, b; } Name;
typedef struct {
    Name name;
    char pad[0xF4 - 0x20];
    s32 owner;
} Obj_001680E8;

extern char D_006CDD08[];
extern char D_006CDD10[];
extern s32 D_0063D56C;
extern s32 func_0042BF08(const char *, const char *, ...);
extern Obj_001680E8 *func_0015FAF4(s32, char *, s32, s32);
extern Name Octaword_fromText(const char *);

void func_001680E8(s32 owner, char *data)
{
    char name[0x80];
    Name n;
    s32 size;
    Obj_001680E8 *o;
    char *p = data + 2;

    for (;;) {
        if (*p == 0)
            break;
        func_0042BF08(p, D_006CDD08, &size);
        while (*(u8 *)p++)
            ;
        name[0] = 0;
        func_0042BF08(p, D_006CDD10, name);
        while (*(u8 *)p++)
            ;
        o = func_0015FAF4(D_0063D56C, p, size, 0);
        if (o) {
            o->owner = owner;
            n = Octaword_fromText(name);
            o->name = n;
        }
        p++;
        p += size;
    }
}
