#include "common.h"

/* Inferred from three table pointers and the two 32-byte name copies. */
struct Name { u128 lo, hi; };
struct Object {
    void *table;
    u8 pad04[0x5C];
    void *subTable;
    u8 pad64[0x1C];
    Name name;
    void *fieldA0;
    u8 padA4[12];
    Name copy;
    bool fieldD0;
    void *lastTable;
    u8 fieldD8;
    /* Inferred from the initial value shared by DC and E0. */
    enum Mode { Default = 9 } fieldDC;
    s32 fieldE0, fieldE4;
    bool fieldE8;
};

extern "C" {
extern s32 D_00649910;
extern u8 D_006AE5F0[], D_006AE640[], D_006AE628[];
extern const char D_006E6D38[], D_006E6D48[], D_006E6D50[], D_006E6D58[], D_006E6D60[];
void func_0020AE70(Object *, const char *, s32, const char *, s32);
char *strcpy(char *, const char *);
unsigned int strlen(const char *);
s32 strncmp(const char *, const char *, unsigned int);
char *strcat(char *, const char *);
Name func_0035AB88(const char *);
}

extern "C" void func_0022CE44(Object *self, const char *text)
{
    char buffer[32];
    func_0020AE70(self, D_006E6D38, 0xF0, text, 1);
    bool useFirst = D_00649910 == 0;
    self->fieldD8 = 0;
    self->fieldDC = Object::Default;
    self->fieldE0 = 9;
    self->fieldA0 = 0;
    self->fieldE4 = 0;
    self->fieldE8 = false;
    self->table = D_006AE5F0;
    self->subTable = D_006AE640;
    self->lastTable = D_006AE628;

    /* The caller must supply at least two characters and leave room for the suffix. */
    strcpy(buffer, text);
    s32 len = strlen(buffer);
    if (strncmp(buffer, D_006E6D48, 2) && strncmp(buffer + len - 2, D_006E6D50, 2)) {
        if (useFirst)
            strcat(buffer, D_006E6D60);
        else
            strcat(buffer, D_006E6D58);
    }

    Name name = func_0035AB88(buffer);
    self->copy = name;
    self->name = name;
    self->fieldD0 = false;
}
