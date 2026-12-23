#include "game/entity/FogSelectorEntity.h"
#include "m2c_ee_packed.h"

namespace std { void __throw_out_of_range(const char *); }

typedef simd::Octaword Name;
typedef FogSelectorEntityFog Fog;
typedef FogSelectorEntityEntry Entry;
struct Reply { u8 pad[4]; bool flag; };
struct View { s128 pos; f32 a, c, b, d; };

template <class T> struct Vector {
    T *start, *finish, *end;
    u32 size() const { return finish - start; }
    T &at(u32 n) { if (n >= size()) std::__throw_out_of_range("vector"); return start[n]; }
};
extern "C" {
extern const s128 D_00718300;
void func_005DA5B0(FogSelectorEntity *);
Entity *entities_find_0020B130(const Name *);
Entity *entities_find_0020B150(const Name *);
void *func_00281870();
void *func_0028197C(void *, const Name &);
void func_0027EFE4(void *, const View &);
Name Octaword_fromText(const char *);
void func_005D9B64(Fog *);

static inline Reply *ask(Entity *o, s128 k) { return (Reply *)o->query((u128)k); }

void FogSelectorEntity_update(FogSelectorEntity *self)
{
    if (!self->started) {
        self->started = true;
        func_005DA5B0(self);
    }
    Fog p;
    func_005D9B64(&p);
    switch (self->step) {
    case 0: {
        Entry *c = ((Vector<Entry *> &)self->entries).at(0);
        p = c->fog;
        if (!self->valid) {
            self->valid = true;
            self->fog = p;
        }
        for (Entry **it = self->entries; it != self->entriesEnd; ++it) {
            Entity *o = entities_find_0020B130(&(*it)->trigger);
            if (o) {
                Reply *r = ask(o, D_00718300);
                if (r && r->flag) {
                    self->step = 1;
                    self->current = *it;
                    return;
                }
            }
        }
        break;
    }
    case 1: {
        Entry *c = self->current;
        p = c->fog;
        Entity *o = entities_find_0020B150(&c->trigger);
        Reply *r = ask(o, D_00718300);
        if (r && !r->flag)
            self->step = 0;
        break;
    }
    }
    self->fog.f20 += (p.f20 - self->fog.f20) * 0.01f;
    self->fog.f24 += (p.f24 - self->fog.f24) * 0.01f;
    self->fog.f28 += (p.f28 - self->fog.f28) * 0.01f;
    self->fog.f2C += (p.f2C - self->fog.f2C) * 0.01f;
    self->fog.f30 += (p.f30 - self->fog.f30) * 0.01f;
    self->fog.f34 += (p.f34 - self->fog.f34) * 0.01f;
    self->fog.f38 += (p.f38 - self->fog.f38) * 0.01f;
    View v;
    v.pos = m2c_ee_vec4_bits(self->fog.f20, self->fog.f24, self->fog.f28, 0.0f);
    v.a = self->fog.f2C;
    v.c = self->fog.f34;
    v.b = self->fog.f30;
    v.d = self->fog.f38;
    func_0027EFE4(func_0028197C(func_00281870(), Octaword_fromText("default")), v);
}
}
