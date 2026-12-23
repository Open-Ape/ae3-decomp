/* matching device: -mvu0-use-vf1-vf31 enables the packed position update. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* Layout inferred from the 24-byte rows and the transform and position stores. */
struct Key { s128 a, b; };
struct Matrix { s128 x, y, z, w; };
struct Row { const char *name; u8 pad[20]; };
struct State { void *vt; Row *rows; s32 count; u8 pad[0x84]; Key key; };
struct Object { void *vt; Key key; u8 pad[0x70]; Vec pos; s128 origin; };
struct Entry;
struct Methods { void *pad[3]; int (*transform)(Entry *, s128, Matrix *); };
struct Entry { Methods *vt; };

extern "C" {
Object *func_0020BA94();
Key Octaword_fromText(const char *);
Entry *entities_find_0020B130(const Key &);
void func_00441F40(Matrix *);
void func_0020B498(Object *, const Key &);
void func_0020B8F0(s32);
extern char D_006AFFE0[];
}

static inline void identity(Matrix &m)
{
    /* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
    register Vec unitW asm("vf0");
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unitW));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.w = w;
    m.y = y;
    m.x = x;
    m.z = z;
}

extern "C" void func_0029B620(State *self)
{
    self->key = func_0020BA94()->key;
    for (s32 i = 0; i < self->count; ++i) {
        Entry *entry = entities_find_0020B130(Octaword_fromText(self->rows[i].name));
        Matrix m;
        func_00441F40(&m);
        if (entry) {
            entry->vt->transform(entry, 0, &m);
        } else {
            /* matching device: keep both temporary matrix copies in the fallback path. */
            Matrix copy, other;
            func_00441F40(&other);
            identity(other);
            copy = other;
            m = copy;
        }
        Object *obj = new Object;
        func_0020B498(obj, Octaword_fromText(self->rows[i].name));
        obj->vt = D_006AFFE0;
        obj->origin = m.w;
        Vec z = (Vec)m.z;
        Vec w = (Vec)m.w;
        Vec delta = __builtin_mips5900_vmulf(15, z, 30.0f, z);
        obj->pos = __builtin_mips5900_vadd(15, w, delta, w);
        func_0020B8F0((s32)obj);
    }
}
