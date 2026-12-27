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
void Matrix_construct(Matrix *);
void Timer_set(f32 *, f32);
void MessagePipe_construct(void *);
void ValueInterfaceMap_construct(Clip *);
void allocator_destruct_Char(Allocator *);
void ValueInterface_constructX(Sprite *, f32);
void ValueInterfaceMap_add(Clip *, Sprite *, const char *);
}

inline Matrix::Matrix() { Matrix_construct(this); }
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
extern "C" void EntityModelData_construct(Self *self)
{
    Allocator allocator;
    Timer_set(&self->time, 0.0f);
    new (&self->current) Matrix;
    new (&self->previous) Matrix;
    new (self->parts) Parts;
    MessagePipe_construct(self->lookup);
    Clip *clip = &self->clip;
    ValueInterfaceMap_construct(clip);
    ++D_00772900.references;
    self->clip.name = D_00772900.text;
    allocator_destruct_Char(&allocator);
    self->f4 = 0;
    self->f50 = 0;
    self->current = identity();
    self->previous = identity();
    for (s32 i = 0; i < 4; i++)
        self->parts[i] = identity();
    Sprite *sprite = new Sprite;
    ValueInterface_constructX(sprite, 0.0f);
    ValueInterfaceMap_add(clip, sprite, D_00719FE8);
    self->f1B0 = false;
    self->f1B1 = false;
    self->f1B4 = 0;
}
