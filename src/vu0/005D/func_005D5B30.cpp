/* matching device: -mvu0-use-vf1-vf31 makes the unit vector available in vf0. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Matrix { s128 x, y, z, w; };
struct Name { s128 a, b; };
extern "C" void func_00441F40(Matrix *);

static inline Matrix Identity()
{
    Matrix m;
    func_00441F40(&m);
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.y = y;
    m.w = w;
    m.x = x;
    m.z = z;
    return Matrix(m);
}

/* Field names are inferred from the interpolator calls and the matrix copies. */
struct State;
struct Self {
    u8 pad[0x120];
    Name name;
    u8 pad140[0x54];
    f32 blend, blend2;
    u8 pad19C[4];
    Matrix base, result;
    f32 weight;
    u8 pad224[12];
    State *state;
    u8 pad234[0x30];
    void *model;
};
extern "C" {
void func_0037A738(f32 *, f32);
void func_00378728(void *);
Name func_0035AB88(const char *);
Matrix func_0037F978(State **, const void *);
Matrix *func_0037FF10(State **);
Matrix *func_0037FF04(State **);
extern const char D_00717EE0[];

static inline s32 equal(s128 a, s128 b)
{
    s128 eq = m2c_ee_pceqw(a, b);
    s32 same;
    /* matching device: reduce the comparison to a 32-bit flag. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(same) : "r"(eq));
    return same;
}

static inline bool isPlaying(const Self *self, const Name &name)
{
    return equal(self->name.a, name.a) && equal(self->name.b, name.b);
}

void func_005D5B30(Self *self)
{
    func_0037A738(&self->blend, 1.0f);
    func_0037A738(&self->blend2, 1.0f);
    func_0037A738(&self->weight, 1.0f);
    func_00378728(self->model);
    Name name = func_0035AB88(D_00717EE0);
    if (isPlaying(self, name)) {
        self->result = Identity();
    } else if (self->blend > 0.1f) {
        func_0037F978(&self->state, &self->base);
        if (self->weight > 0.2f)
            self->result = *func_0037FF10(&self->state);
        else
            self->result = Identity();
        self->base = *func_0037FF04(&self->state);
    }
}
}
