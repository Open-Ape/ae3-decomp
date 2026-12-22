#include "common.h"

/* Loads one object of a pack file and sets the object up. Names are guesses from the calls and stores below. */

typedef int Words __attribute__((vector_size(16)));

/* The four floats are kept as one 128-bit integer. The type sets the order of the stores around it. */
struct Vector {
    s128 q;
};

/* One component of a vector. */
struct Component {
    Vector *vector;
    s32 index;
};

struct File {
    void *entries;
    u8 pad4[12];
};

struct Object {
    u8 pad0[8];
    bool active;
    u8 pad9[7];
    char path[64], key[64];
    f32 height;
    s32 state;
    u8 pad98[0x58];
    s32 handles[22];
    s32 id;
    f32 scale;
    u8 pad150[16];
    Vector size, offset;
};

extern "C" {
char *strncpy(char *, const char *, u32);
char *strncat(char *, const char *, u32);
void func_0024DA28(File *);
void func_0024DAC0(File *);
void **func_00252E1C();
s32 func_00252BC4(void **, File *, const char *, const char *);
s32 func_0024DC84(File *, const char *);
s32 func_0024DC9C(File *, const char *);
s32 func_00252C18(void **);
s32 func_00252B3C(void **, const char *, s32, s32);
void func_001E825C(s32, s32, const char *, s32);
s32 func_0037052C(s32);
s32 func_003704E8(s32);
void func_001F0268(s32);
extern const char D_006EE620[], D_006EE630[], D_006EE638[];
}

static inline Vector makeVector(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    Vector result;
    /* matching device: pack the two pairs of floats in general registers before merging them. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    result.q = (s128)__builtin_mips5900_ppacw(zw, xy);
    return result;
}

static inline f32 read(const Component &component)
{
    Words bits;
    f32 value;
    /* matching device: shift the selected component into the low word and copy its bits without conversion. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2"
        : "=r"(bits) : "r"(component.index * 4), "r"(component.vector->q));
    asm("sll %0,%1,0" : "=r"(value) : "r"(bits));
    return value;
}

extern "C" void func_00289B50(Object *self, const char *path, const char *key, f32 scale)
{
    char name[128];
    Component component;
    File file;
    Vector size;

    strncpy(self->path, path, 64);
    strncpy(self->key, key, 64);
    strncpy(name, self->path, 128);
    strncat(name, D_006EE620, 128);
    strncat(name, self->key, 128);
    strncat(name, D_006EE630, 128);

    void **manager = func_00252E1C();
    func_0024DA28(&file);
    func_00252B3C(manager, name, func_00252C18(manager), 0);
    func_00252BC4(manager, &file, self->path, D_006EE638);
    s32 data = func_0024DC84(&file, self->key);
    func_001E825C(data, func_0024DC9C(&file, self->key), self->key, 2);

    self->scale = scale;
    self->active = false;
    size = makeVector(0.65f, 0.65f, 1.0f, 0.0f);
    self->size = size;
    self->offset = makeVector(0.1f, 0.0f, 0.0f, 0.0f);
    component.vector = &size;
    component.index = 1;
    self->height = read(component) * 36.0f;
    self->id = -1;
    self->state = 0;

    for (s32 i = 0; i < 22; ++i) {
        if (func_0037052C(self->handles[i]) & 0xFF)
            func_001F0268(func_003704E8(self->handles[i]));
    }
    func_0024DAC0(&file);
}
