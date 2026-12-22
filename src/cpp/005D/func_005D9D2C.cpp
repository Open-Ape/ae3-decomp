#include "m2c_ee_packed.h"

namespace std { void __throw_out_of_range(const char *); }

struct Name { s128 a, b; };
struct Params { Name key; f32 x, y, z, a, b, c, d; };
struct Reply { u8 pad[4]; bool flag; };
struct Object;
struct ObjectVt { void *f0, *f4; Reply *(*query)(Object *, s128); };
struct Object { ObjectVt *vt; };
struct Camera { u8 pad[0x20]; Params params; };
struct View { s128 pos; f32 a, c, b, d; };

template <class T> struct Vector {
    T *start, *finish, *end;
    u32 size() const { return finish - start; }
    T &at(u32 n) { if (n >= size()) std::__throw_out_of_range("vector"); return start[n]; }
};
/* Field names are inferred: the first camera, or the one whose trigger is set, supplies the values that the view
 * parameters approach by one percent per update. */
struct Self {
    u8 pad[0x58];
    bool started;
    Vector<Camera *> cameras;
    s32 state;
    Camera *current;
    Params params;
    bool valid;
};
extern "C" {
extern const s128 D_00718300;
void func_005DA5B0(Self *);
Object *func_0020B130(Camera *);
Object *func_0020B150(Camera *);
void *func_00281870();
void *func_0028197C(void *, const Name &);
void func_0027EFE4(void *, const View &);
Name func_0035AB88(const char *);
void func_005D9B64(Params *);

static inline Reply *ask(Object *o, s128 k) { return o->vt->query(o, k); }

void func_005D9D2C(Self *self)
{
    if (!self->started) {
        self->started = true;
        func_005DA5B0(self);
    }
    Params p;
    func_005D9B64(&p);
    switch (self->state) {
    case 0: {
        Camera *c = self->cameras.at(0);
        p = c->params;
        if (!self->valid) {
            self->valid = true;
            self->params = p;
        }
        for (Camera **it = self->cameras.start; it != self->cameras.finish; ++it) {
            Object *o = func_0020B130(*it);
            if (o) {
                Reply *r = ask(o, D_00718300);
                if (r && r->flag) {
                    self->state = 1;
                    self->current = *it;
                    return;
                }
            }
        }
        break;
    }
    case 1: {
        Camera *c = self->current;
        p = c->params;
        Object *o = func_0020B150(c);
        Reply *r = ask(o, D_00718300);
        if (r && !r->flag)
            self->state = 0;
        break;
    }
    }
    self->params.x += (p.x - self->params.x) * 0.01f;
    self->params.y += (p.y - self->params.y) * 0.01f;
    self->params.z += (p.z - self->params.z) * 0.01f;
    self->params.a += (p.a - self->params.a) * 0.01f;
    self->params.b += (p.b - self->params.b) * 0.01f;
    self->params.c += (p.c - self->params.c) * 0.01f;
    self->params.d += (p.d - self->params.d) * 0.01f;
    View v;
    v.pos = m2c_ee_vec4_bits(self->params.x, self->params.y, self->params.z, 0.0f);
    v.a = self->params.a;
    v.c = self->params.c;
    v.b = self->params.b;
    v.d = self->params.d;
    func_0027EFE4(func_0028197C(func_00281870(), func_0035AB88("default")), v);
}
}
