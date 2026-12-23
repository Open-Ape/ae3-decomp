/* matching device: limit the scheduler pending list to two for the key lookup. */
#include "common.h"
#include "mmi.h"

extern "C" u128 func_0044BD80(u128, s32, f32);
struct Vec4;

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    void operator=(f32 v) const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline void ElemRef::operator=(f32 v) const
{
    p->q = func_0044BD80(p->q, i, v);
}

/* Layout inferred from the 32-byte key and the vector store at offset 0x80. */
struct Key { u128 a, b; };
struct Obj { u8 pad[0x80]; Vec4 pos; u8 gap[0x30]; Key key; };
struct Entry {
    void *(**vt)(Entry *, s128);
};

extern "C" {
extern s128 D_0071DED0;
Entry *entities_find_0020B130(const Key *);

void func_00389CF0(Obj *self)
{
    s32 empty = 0;
    s32 low = EQ128_ZERO(self->key.a);
    /* matching device: form the key address in a0 before reading its upper half. */
    Key *key = &self->key;
    asm("" : : "r"(key));
    if (low)
        empty = EQ128_ZERO(self->key.b) != 0;

    /* matching device: invert the result while keeping the key live in a0. */
    s32 test;
    asm("xori %0,%1,1" : "=r"(test) : "r"(empty), "r"(key));
    if (test) {
        Entry *entry = entities_find_0020B130(key);
        if (entry) {
            void *item = entry->vt[2](entry, D_0071DED0);
            if (item) {
                f32 value = *(f32 *)((u8 *)item + 0x10);
                self->pos[0] = value;
            }
        }
    }
}
}
