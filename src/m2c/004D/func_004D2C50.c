#include "common.h"

/* The layout and entry size follow the constructor stores and the 0x180 stride. */
typedef struct { s128 lo, hi; } Name;
typedef struct {
    u8 pad[0x20];
    u8 active;
    s32 id;
    u8 pad28[0x14];
    u8 data[0x144];
} Entry;
typedef struct {
    const void *vt;
    u8 pad[0x54];
    s32 fields[6];
    s32 id;
    Entry *entries;
    void *extra;
    s32 field7C;
    u8 part80[0x30];
    u8 partB0[0x4D0];
} Object;

s32 func_0020AE70(Object *, const char *, s32, const Name *, s32);
void func_00237D48(void *);
void func_002799B8(void *, s32);
void ***func_00281870(void);
s32 func_0028197C(void ***, const Name *);
Name func_0035AB88(const char *);
s32 func_0036EDAC(s32, const char *, const char *);
void func_004D3180(void *);
extern s8 D_006478CC;
extern Object *D_006478D0;
extern const u8 D_006AD920[];
extern Name D_006DE910;
extern const char D_006DE8D0[], D_006DE930[], D_006DE940[], D_006DE950[];

void func_004D2C50(Object *obj)
{
    Name name;
    /* matching device: save the receiver before completing the name address. */
    register Object *self asm("s1") = obj;
    asm("" : "+r"(self) : "r"(obj));
    /* matching device: order the return address save relative to the name. */
    asm("" : : "r"(D_006DE930) : "ra");
    /* matching device: keep the loop index live during name construction. */
    s32 i = 0;
    asm("" : "+r"(i));
    name = func_0035AB88(D_006DE930);
    /* matching device: keep the initial index in the call delay slot. */
    asm volatile("" : "+r"(i));
    func_0020AE70(self, D_006DE930, 0x580, &name, 8);
    const char *label = D_006DE8D0;
    self->fields[0] = 0;
    self->fields[1] = 0;
    self->vt = D_006AD920;
    self->fields[2] = 0;
    self->fields[3] = 0;
    self->fields[4] = 0;
    self->fields[5] = 0;
    self->field7C = 0;
    func_00237D48(self->part80);
    func_004D3180(self->partB0);
    D_006478D0 = self;
    const Name *second = &D_006DE910;
    name = *second;
    self->id = func_0028197C(func_00281870(), &name);
    self->entries = (Entry *)func_0036EDAC(0x6000, D_006DE940, label);
    self->extra = (void *)func_0036EDAC(0x80, D_006DE950, label);
    do {
        s32 id = self->id;
        Entry *entry = &self->entries[i];
        ++i;
        entry->active = 0;
        entry->id = id;
        func_002799B8(entry->data, id);
    } while (i < 64);
    D_006478CC = 1;
}
