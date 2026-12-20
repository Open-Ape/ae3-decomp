#include "common.h"

/* Layout inferred from the allocation sizes and two subobject constructors. */
struct Settings {
    void *first;
    s32 firstCount;
    void *second;
    s32 secondCount;
    u8 partA[4], partB[4];
};
struct Name { u128 a, b; };
struct Second;
struct First {
    Name name;
    Second *begin;
    s32 count;
    s32 values[2];
    s32 percent[3];
    char *text;
};
struct Second {
    Name names[3];
    bool enabled;
    char *text;
    First *owner;
};
struct Output { s32 pad[2]; First *first; Second *second; };

extern "C" {
extern Settings D_00772748;
extern s8 D_0072D4B8;
extern char D_006EF7D8[], D_006EF7E0[], D_006EF7E8[];
extern char D_006EF778[], D_006EF7C8[];
void func_00291148(void);
s32 func_00523008(void *);
s32 func_0052301C(void *);
s32 atexit(void (*)());
s32 strcmp(const char *, const char *);
u32 strlen(const char *);
char *strcpy(char *, const char *);
Name func_0035AB88(const char *);
void func_0036D610(void *, void *, void *);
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

extern "C" void func_005235B8(Output *out, const char **fields)
{
    Settings *s = settings();
    for (; *fields; fields += 2) {
        if (strcmp(fields[0], D_006EF778) == 0) {
            out->second->names[0] = func_0035AB88(fields[1]);
        } else if (strcmp(fields[0], D_006EF7D8) == 0) {
            out->second->names[1] = func_0035AB88(fields[1]);
        } else if (strcmp(fields[0], D_006EF7E0) == 0) {
            out->second->names[2] = func_0035AB88(fields[1]);
        } else if (strcmp(fields[0], D_006EF7E8) == 0) {
            out->second->enabled = fields[1][0] == 't';
        } else if (strcmp(fields[0], D_006EF7C8) == 0) {
            out->second->text = new char[strlen(fields[1]) + 1];
            strcpy(out->second->text, fields[1]);
        }
    }
    Second *entry = out->second;
    entry->owner = out->first;
    out->first->count++;
    func_0036D610(s->partB, entry, entry);
}
