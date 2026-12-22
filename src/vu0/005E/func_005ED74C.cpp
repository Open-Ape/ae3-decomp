/* matching device: -mvu0-use-vf1-vf31 enables the VU constant register used by the identity matrices. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the unit basis. */
register Vec unit asm("vf0");

struct Matrix {
    s128 x, y, z, w;
    Matrix();
};
struct Parts {
    Matrix m[4];
    Parts() {}
};
/* The shared empty string of the C++ library: length, capacity and reference count, then the text. */
struct StringRep { s32 length, capacity, references; char text[4]; };
/* matching device: reserve the first quadword of the frame for the string's allocator. */
struct Allocator { char unused[16]; };
struct Clip { u8 pad[4]; char *name; };
struct Sprite { u8 bytes[0xF0]; };

/* The names are inferred from the calls and from the initial values. */
struct Self {
    u8 pad0[4];
    s32 f4;
    f32 time;
    u8 padC[4];
    Matrix current;
    s32 f50;
    u8 pad54[0xC];
    Matrix previous;
    Matrix parts[4];
    u8 lookup[8];
    Clip clip;
    bool f1B0, f1B1;
    s32 f1B4;
    Self();
};

extern "C" {
extern StringRep D_00772900;
extern const char D_00719FE8[];
void func_00441F40(Matrix *);
void func_0037A6DC(f32 *, f32);
void func_0037D5C0(void *);
void func_0037B43C(Clip *);
void func_00626C70(Allocator *);
void func_0038A8C0(Sprite *, f32);
void func_0037B0B4(Clip *, Sprite *, const char *);
}

inline Matrix::Matrix() { func_00441F40(this); }
inline void *operator new(unsigned int, void *p) { return p; }

/* The rows stay plain 128-bit values: vector-typed temporaries change the order of the row stores. */
static inline Matrix identity()
{
    Matrix m;
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.w = w;
    m.y = y;
    m.x = x;
    m.z = z;
    return Matrix(m);
}

/* Constructor: the members first, then an empty name, identity matrices and a new sprite. */
extern "C" void func_005ED74C(Self *self)
{
    Allocator allocator;
    func_0037A6DC(&self->time, 0.0f);
    new (&self->current) Matrix;
    new (&self->previous) Matrix;
    new (self->parts) Parts;
    func_0037D5C0(self->lookup);
    Clip *clip = &self->clip;
    func_0037B43C(clip);
    ++D_00772900.references;
    self->clip.name = D_00772900.text;
    func_00626C70(&allocator);
    self->f4 = 0;
    self->f50 = 0;
    self->current = identity();
    self->previous = identity();
    for (s32 i = 0; i < 4; i++)
        self->parts[i] = identity();
    Sprite *sprite = new Sprite;
    func_0038A8C0(sprite, 0.0f);
    func_0037B0B4(clip, sprite, D_00719FE8);
    self->f1B0 = false;
    self->f1B1 = false;
    self->f1B4 = 0;
}
