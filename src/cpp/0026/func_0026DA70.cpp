#include "common.h"

struct Name { u128 a, b; };

struct Entry { s32 file, name, data, size; };
struct Item { char *file; char *name; char *data; s32 size; };
struct Self { s32 data; s32 _4; char *names; s32 count; Entry *entries; };

extern "C" {
extern char D_006ECF50[];
extern char D_006ECF58[];
extern char D_006ECF60[];
extern char D_006ECF68[];
extern char D_006ECF78[];
extern char D_006ED020[];
extern char D_006ED028[];
extern char D_006ED030[];
extern char D_006ED040[];
extern char D_006ED048[];
int strncmp(const char *, const char *, unsigned int) throw();
int strcmp(const char *, const char *) throw();
Name Octaword_fromText(const char *s) throw();
s32 func_0026DDF4(Item *it, const char *key) throw();
void *func_0028A31C(void) throw();
s32 func_0028A820(void *, char *, char *) throw();
void *func_00253074(void) throw();
s32 func_00253324(void *, Name, char *) throw();
void *func_0025F0CC(void) throw();
s32 func_0025F1A4(void *, Name, char *) throw();
void *func_0023F4A0(void) throw();
s32 func_0023F684(void *, Name) throw();
void *func_002410F8(void) throw();
s32 func_002411E4(void *, Name) throw();
}

extern "C" void func_0026DA70(Self *self)
{
    s32 i;
    Entry *e = self->entries;

    for (i = 0; i < self->count; i++, e++) {
        Item it;
        char *name;
        it.file = self->names + e->file;
        it.name = name = self->names + e->name;
        it.data = (char *)(self->data + e->data);
        it.size = e->size;
        if (strncmp(name, D_006ECF50, 3) == 0 || strncmp(name, D_006ECF58, 3) == 0) {
            func_0028A820(func_0028A31C(), it.file, it.data);
        } else if (strncmp(name, D_006ECF58, 3) == 0) {
            void *o = func_0028A31C();
            if (func_0026DDF4(&it, D_006ECF68))
                func_0028A820(o, it.file, it.data);
        } else if (strncmp(name, D_006ECF60, 3) == 0) {
            void *o = func_00253074();
            func_00253324(o, Octaword_fromText(it.file), it.data);
        } else if (strcmp(name, D_006ECF78) == 0) {
            void *o = func_0025F0CC();
            func_0025F1A4(o, Octaword_fromText(it.file), it.data);
        } else if (strcmp(name, D_006ED020) == 0 || strcmp(name, D_006ED028) == 0) {
            void *o = func_0023F4A0();
            func_0023F684(o, Octaword_fromText(it.file));
        } else if (strncmp(name, D_006ED030, 3) == 0) {
            if (!func_0026DDF4(&it, D_006ED040) || func_0026DDF4(&it, D_006ED048)) {
                void *o = func_002410F8();
                func_002411E4(o, Octaword_fromText(it.file));
            }
        }
    }
}
