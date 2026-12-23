/* func_00168E60: prepares one draw pass. It chooses the drawing context and the camera (the scene's own, or a fixed
   one at the origin that looks along +Z), stores the camera's view and projection matrices with their products in
   the shared view record, and opens the pass's packet. Field names are guesses. */
/* matching device: -mvu0-use-vf1-vf31 enables the vector builtins. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

static inline u128 vec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 zw, xy;
    /* matching device: pack the scalar words of each half directly. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

static inline Vec axisY()
{
    Vec unset;
    Vec v = __builtin_mips5900_vsub(13, unit, unit, unset);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

static inline Vec negate(Vec v)
{
    Vec zero = __builtin_mips5900_vsub(15, unit, unit, unit);
    return __builtin_mips5900_vsub(15, zero, v, zero);
}

struct Matrix {
    s128 r[4];
    Matrix();
};

extern "C" Matrix *func_00441F70(Matrix *out, const Matrix *a, const Matrix *b);

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

struct Camera {
    s32 pad;
    s32 handle;
};

struct View {
    u8 pad[0x10];
    Matrix world, inverse, projection, combined;
};

struct Pass {
    u8 pad[0x124];
    s32 ids[80];
    u64 *packet;
    void *entry;
    s32 camera;
    void *context;
};

struct Key {
    f32 sort;
    s32 *ids;
    u32 count;
    s32 params[3];
};

extern "C" {
extern View *D_0063D568;
extern void **D_00649434;
extern Camera *D_0064943C;
extern s32 D_00649DC4;
/* matching device: the guard byte is declared as an array, so its load keeps its order after the context store. */
extern char D_00731E08[];
extern Camera D_00731E10;
void func_0016939C(void);
int atexit(void (*)(void));
void func_00253E1C(Camera *);
void func_00254040(Camera *, f32, f32, f32);
void func_00253FBC(Camera *, s32, s32);
void func_002540E4(Camera *, u128, u128, u128, f32);
void func_00254280(Camera *);
Matrix *func_00359F44(Matrix *, const Matrix *);
void func_003AFC08(Key *);
void *func_003B7A00(void *, Key *);
s32 func_003B76D0(void *, void *);
s32 func_003B7708(void *, s32);
u32 func_003B7740(void *, f32);
/* matching device: the definitions of the next three functions return these addresses as s32. */
const Matrix *func_003BAF48(s32);
const Matrix *func_003BAF58(s32);
const Matrix *func_003BAF68(s32);
u64 *func_003AFE58(u64 *, u64, u64);
u64 *func_003AFEA8(u64 *, void *);
}

extern "C" void func_00168E60(Pass *self, s32 fixedCamera)
{
    if (!fixedCamera) {
        self->context = D_00649434[11];
        self->camera = D_0064943C->handle;
    } else {
        self->context = D_00649434[12];
        u128 eye = vec4(0.0f, 0.0f, 0.0f, 0.0f);
        u128 target = vec4(0.0f, 0.0f, 1.0f, 0.0f);
        if (!D_00731E08[0]) {
            func_00253E1C(&D_00731E10);
            D_00731E08[0] = 1;
            atexit(func_0016939C);
        }
        func_00254040(&D_00731E10, 10.0f, 0.1f, 6000.0f);
        func_00253FBC(&D_00731E10, 512, D_00649DC4);
        Vec down = negate(axisY());
        func_002540E4(&D_00731E10, eye, target, (u128)down, 0.0f);
        func_00254280(&D_00731E10);
        self->camera = D_00731E10.handle;
        func_003B7708(self->context, self->camera);
    }

    const Matrix *world = func_003BAF48(self->camera);
    const Matrix *projection = func_003BAF58(self->camera);
    const Matrix *inverse = func_003BAF68(self->camera);
    if (!self->camera || !projection || !world || !inverse) {
        self->packet = 0;
        return;
    }

    Matrix worldCopy = *world;
    Matrix projectionCopy = *projection;
    View *view = D_0063D568;
    view->world = worldCopy;
    view->combined = view->projection * worldCopy;
    View *again = D_0063D568;
    again->projection = projectionCopy;
    again->combined = projectionCopy * again->world;
    func_00359F44(&D_0063D568->inverse, &D_0063D568->world);

    Key key;
    func_003AFC08(&key);
    key.ids = self->ids;
    key.count = 80;
    self->entry = func_003B7A00(self->context, &key);
    func_003B76D0(self->context, self->entry);
    self->packet = (u64 *)func_003B7740(self->context, 0.0f);
    self->packet = func_003AFE58(self->packet, 8, 0);
    self->packet = func_003AFEA8(self->packet, self->context);
}
