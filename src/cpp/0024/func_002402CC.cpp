#include "common.h"

struct Vec4;

/* A reference to one float lane of a vector. */
struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: preserve the shift latency before extracting the selected lane. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: move the low word into a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline u128 Splat(f32 f)
{
    u128 t;
    /* matching device: copy the float into all four lanes. */
    __asm__("ppacw %0,%1,%1\n\tppacw %0,%0,%0" : "=r"(t) : "r"(f));
    return t;
}

struct Item;
struct Layer;
struct Material;
struct Renderer;

struct Color { f32 r, g, b, a; };

struct Params;
extern "C" void func_003AF428(Params *) throw();

struct Params {
    union { u128 q; Color color; };
    s32 useVector;
    u128 *vector;
    u8 pad18[0x28];
    Params() { func_003AF428(this); }
};

struct Camera { s32 unk0; s32 unk4; };

struct Iterator {
    Item **current;
    explicit Iterator(Item **const &p) : current(p) {}
    Item **const &base() const { return current; }
    Item *&operator*() const { return *current; }
};
inline s32 operator-(const Iterator &a, const Iterator &b) { return a.base() - b.base(); }

inline Iterator operator+(const Iterator &a, s32 n) { return Iterator(a.base() + n); }

struct Scene {
    Item **begin;
    Item **finish;
    Item **endOfStorage;
    Camera camera;
    u8 pad14[0xC];
    u128 color;
    u8 useVector;
    u8 pad31[0xF];
    u128 vector;
    Iterator first() const { return Iterator(begin); }
    Iterator last() const { return Iterator(finish); }
    u32 size() const { return u32(last() - first()); }
    bool empty() const { return begin == finish; }
};

extern Scene *D_006490CC;
extern Renderer *D_0064942C;
struct Layers { Layer *layer[14]; };
extern Layers *D_00649434;

extern "C" {
bool func_00284178();
void func_003B76F8(Layer *, s32);
void func_00254280(Camera *);
void func_003B7708(Layer *, s32);
Material *func_003AF8F0(Renderer *, Params *);
void func_003B76E8(Layer *, Material *);
bool func_0026B550(Item *);
s32 func_0026B57C(Item *);
s32 func_003B7820(Layer *);
s32 func_00283FC8(s32);
void func_003B7840(Layer *, s32);
bool func_0026AFAC(Item *);
s32 func_0026A854(Item *);
u128 func_0026A8F4(s32, u128);
void func_0026831C(Item *, Layer *, s32, f32);
}

/* Draws every item of the current scene, with its own layer and color where it has them. */
extern "C" void func_002402CC()
{
    if (!D_006490CC || D_006490CC->empty() || func_00284178())
        return;
    Layer *base = D_00649434->layer[13];
    func_003B76F8(base, 0);
    Scene *scene = D_006490CC;
    Camera *camera = &scene->camera;
    func_00254280(camera);
    func_003B7708(base, scene->camera.unk4);
    Params p;
    Scene *s = D_006490CC;
    u128 color = s->color;
    u8 use = s->useVector;
    p.q = color;
    if (use) {
        p.useVector = 1;
        p.vector = &D_006490CC->vector;
    }
    Material *material = func_003AF8F0(D_0064942C, &p);
    func_003B76E8(base, material);
    for (u32 i = 0; i < D_006490CC->size(); i++) {
        Item *item = *(D_006490CC->first() + i);
        Layer *layer = base;
        if (func_0026B550(item)) {
            s32 index = func_0026B57C(item);
            layer = D_00649434->layer[index];
            func_003B7708(layer, camera->unk4);
            func_003B76E8(layer, material);
            func_003B76F8(layer, 0);
            s32 state = func_00283FC8(func_003B7820(layer));
            Layer *l = layer;
            /* matching device: set the first argument before the result is moved to the second. */
            __asm__("" : "=r"(l) : "0"(l));
            func_003B7840(l, state);
        }
        if (func_0026AFAC(item)) {
            Vec4 v;
            /* matching device: the address of v is taken first and stays in a saved register. */
            Vec4 &c = v;
            Params q;
            v.q = Splat(1.0f);
            v.q = func_0026A8F4(func_0026A854(item), v.q);
            Renderer *renderer = D_0064942C;
            q.color.r = c[0];
            q.color.g = c[1];
            q.color.b = c[2];
            q.color.a = c[3];
            func_003B76E8(base, func_003AF8F0(renderer, &q));
        }
        func_0026831C(item, layer, 1, 1.0f);
        if (func_0026AFAC(item))
            func_003B76E8(base, material);
    }
}
