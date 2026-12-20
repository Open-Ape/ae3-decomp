/* matching device: -mvu0-use-vf1-vf31 exposes the VU constant vector. */
#include "m2c_ee_packed.h"

typedef float v4sf __attribute__((vector_size(16)));
/* matching device: vf0 holds (0, 0, 0, 1). */
register v4sf unit asm("vf0");

/* Layout inferred from the parallel slot arrays and the 0x30-byte entry stride. */
struct Name { u128 lo, hi; };
struct Entry { char name[0x20]; u8 tail[0x10]; };
struct Slots {
    s32 owner, unk4;
    s32 ids[16];
    void *links[16];
};

struct Cursor { void *data; };
struct Matrix { s128 x, y, z, w; };

extern "C" {
void *func_00252E1C();
void *func_00252CD8(void *, s32, s32);
void func_0026E704(Cursor *, void *);
void func_0026E7D8(Cursor *);
void func_0026EA64(Cursor *);
s32 func_0026E85C(Cursor *);
Entry *func_0026E880(Cursor *, s32);
void *func_00281870();
void *func_0028197C(void *, const Name &);
void func_00441F40(Matrix *);
void *func_0027F8CC(void *, Entry *, const Matrix &, s32);
s32 func_00268B34(void *, Entry *);
}

static inline void identity(Matrix &m)
{
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.w = w;
    m.y = y;
    m.x = x;
    m.z = z;
}

extern "C" void *func_0025DA0C(Slots *self, s32 index, const Name &name)
{
    /* matching device: form the indexed addresses with the offset first. */
    s32 *ids = self->ids;
    s32 *slot = (s32 *)((u32)index * 4 + (u32)ids);
    if (*slot != -1) {
        void *mgr = func_00252E1C();
        if (func_00252CD8(mgr, self->owner, *slot)) {
            /* matching device: keep a separate argument copy after initializing the scratch matrix. */
            Matrix copy, scratch;
            Cursor cursor;
            Cursor *c = &cursor;
            func_0026E704(c, func_00252CD8(mgr, self->owner, *slot));
            func_0026EA64(c);
            void *group = func_0028197C(func_00281870(), name);
            Entry *entry = func_0026E880(c, 0);
            func_00441F40(&scratch);
            identity(scratch);
            copy = scratch;
            void **link = (void **)((u32)slot + sizeof(self->ids));
            *link = func_0027F8CC(group, entry, copy, 0);
            for (s32 i = 1; i < func_0026E85C(c); ++i)
                func_00268B34(*(void **)((u32)index * 4 + (u32)ids + sizeof(self->ids)), func_0026E880(c, i));
            void *result = *(void **)((u8 *)self->links + (index << 2));
            func_0026E7D8(c);
            return result;
        }
    }
    return NULL;
}
