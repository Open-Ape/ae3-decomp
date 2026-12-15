#include "common.h"

struct Alloc { char pad; } __attribute__((aligned(16)));
struct Rep { u32 len, cap, ref; };
struct String { char *p; } __attribute__((aligned(16)));
struct Data {
    s32 handle;
    s32 pad[2];
    s32 value;
    s32 unk;
    s32 *file;
};
struct Self {
    u8 pad[0x14];
    Data *data;
};

extern "C" {
extern char D_00713D88[];
extern void *D_006B3EB0, *D_00697F10;
void func_00627128(String *, const char *, Alloc *);
void func_00626D48(Rep *, Alloc *);
void func_00626C70(Alloc *);
void func_00626C68(String *);
u32 func_00627C68(String *, const char *, u32, u32);
void *_Znwj(unsigned int);
void func_00361AD4(char **);
void func_0035FE34(void *);
s32 func_00360554(void *, s32, s32, s32);
void **func_001DD6B0();
void func_001DD930(s32 *, const char *, void **, s32);
s32 func_003704E8(s32);
int func_0036BBE0(char *);
s32 func_00400E80(s32, s32, s32);
void func_001EF708(Self *, const char *);
void func_0035CFCC(Self *);
}

static inline void dispose(String *s, Alloc *a) {
    func_00626D48((Rep *)s->p - 1, a);
    func_00626C70(a);
    func_00626C68(s);
}

extern "C" void func_0035D2DC(Self *self, const char *name, s32 a, s32 b) {
    String str;
    Alloc alloc;
    String suffix;
    Alloc tmp;
    func_00627128(&str, name, &alloc);
    func_00627128(&suffix, D_00713D88, &alloc);
    s32 match = func_00627C68(&str, suffix.p, 0, ((Rep *)suffix.p - 1)->len) == ((Rep *)str.p - 1)->len - 4;
    /* matching device: narrow the suffix comparison to a byte */
    asm("" : "+r"(match));
    match &= 0xFF;
    dispose(&suffix, &tmp);
    if (match) {
        Data *data = self->data;
        if (!D_006B3EB0) {
            void *p = _Znwj(0x34);
            func_00361AD4((char **)p);
            D_006B3EB0 = p;
        }
        if (!D_00697F10)
            func_0035FE34(D_006B3EB0);
        data->handle = func_00360554(D_006B3EB0, a, b, 1);
        Data *target = self->data;
        s32 *file = (s32 *)_Znwj(12);
        func_001DD930(file, name, func_001DD6B0(), 0);
        target->file = file;
        Data *out = self->data;
        out->value = func_00400E80(func_0036BBE0((char *)func_003704E8(out->handle)), *self->data->file, 2);
        func_001EF708(self, name);
        func_0035CFCC(self);
    }
    dispose(&str, &tmp);
}
