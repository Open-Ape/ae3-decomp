#include "common.h"

/* Layout inferred from the allocation sizes and two subobject constructors. */
struct Settings {
    void *first;
    s32 firstCount;
    void *second;
    s32 secondCount;
    u8 partA[4], partB[4];
};
struct AllocationOutput { s32 pad[2]; void *first, *second; };

extern "C" {
extern Settings D_00772748;
extern s8 D_0072D4B8;
extern char D_006EF6F8[], D_006EF738[], D_006EF748[], D_006EF758[], D_006EF768[];
void func_00291148(void);
s32 func_00523008(void *);
s32 func_0052301C(void *);
s32 atexit(void (*)());
s32 strcmp(const char *, const char *);
s32 atoi(const char *);
void *func_0036EDAC(s32, const char *, const char *);
}

static inline Settings *settings()
{
    if (!D_0072D4B8) {
        D_00772748.second = 0;
        D_00772748.first = 0;
        func_00523008(D_00772748.partA);
        func_0052301C(D_00772748.partB);
        /* matching device: publish the guard before registering cleanup. */
        *(volatile s8 *)&D_0072D4B8 = 1;
        atexit(func_00291148);
    }
    return &D_00772748;
}

extern "C" void func_00523248(AllocationOutput *out, const char **fields)
{
    Settings *s = settings();
    for (; *fields; fields += 2) {
        if (strcmp(fields[0], D_006EF738) == 0) {
            s->firstCount = atoi(fields[1]);
            out->first = s->first = func_0036EDAC(s->firstCount * 64, D_006EF758, D_006EF6F8);
        } else if (strcmp(fields[0], D_006EF748) == 0) {
            s->secondCount = atoi(fields[1]);
            out->second = s->second = func_0036EDAC(s->secondCount * 112, D_006EF768, D_006EF6F8);
        }
    }
}
