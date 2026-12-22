#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 for the masked scale rows and the constant in vf0. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Matrix {
    s128 row[4];
};

/* Layouts inferred from the prize machine setup. */
struct Name { s128 lo, hi; };
struct Model { u8 pad[0x30]; u8 visible; u8 pad31[0xCB]; void *motion; };
struct Layout { const char *name; f32 x, z; const char *open, *win; };
struct Clip { f32 pad[2], length; };
struct Track {
    u8 pad[0x2C];
    f32 start, duration;
    u8 pad34[8];
    u8 enabled;
    u8 pad3D[0x4B];
    Clip **clip;

    void play()
    {
        f32 frames = (*clip)->length - 1.0f;
        start = 1.0f;
        duration = frames;
    }
};
struct Screen { u8 pad[0x114]; void *root; };
struct Save { u8 pad[0x3E8], unlocked[3]; };
struct Machine {
    const void *vtable;
    u8 pad4[0x12C];
    s32 view;
    Model *models[4];
    Model *hand;
    s32 state, step;
    s32 selected;
    s32 result, timer, count;
    u8 enabled[4];
    void *child;
    u8 closing;
    u8 pad169[3];
    s32 sound;
};

extern "C" {
void func_00441F40(Matrix *);
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);

extern Save D_00649910;
extern const Layout D_006F14C0[];
extern const char D_006F0430[], D_006AFEF0[], D_006F0DC8[], D_006F0DD0[], D_006F0DE0[], D_006F0A88[], D_006F0A70[];
extern void *D_0064943C;
extern s32 D_00649DC4;
/* matching device: the matched definition takes the last argument as a word. */
void func_0052A418(Machine *, s32, s32, const char *, s32, Screen *);
void func_0035AB88(Name *, const char *);
void *func_00281870();
void *func_002818B8(void *, const Name *);
void func_0027CE10(void *);
void func_00253FBC(void *, s32, s32);
void func_002540E4(void *, s128, s128, s128, f32);
void func_00254094(void *, f32);
void func_00254560(void *, s32);
Model *func_0027F8CC(void *, const Name *, const Matrix *, s32);
void func_0026AEEC(void *, s128, f32);
/* matching device: the matched definition takes plain words for these arguments. */
void func_0023C3D8(void *, const Name *);
Track *func_002A8FFC(void *, const char *);
/* matching device: the matched definition lists no arguments; the callers pass both. */
Track *func_002A91D8(void *, const char *);
void func_002A8930(Track *, s32);
void func_002A89E8(Track *, s32);
void func_00202DE8(f32, f32);
}

static inline Matrix &Multiply(Matrix &result, const Matrix &a, const Matrix &b)
{
    func_00441F40(&result);
    func_00441F70(&result, &a, &b);
    return result;
}

/* matching device: pack the scalar bit patterns into pairs before the final row. */
static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline s128 Point(s128 v)
{
    /* matching device: retain XYZ and set the homogeneous coordinate in integer registers. */
    s128 zw = m2c_ee_ppacw_bits(1.0f, v);
    return m2c_ee_pcpyld(m2c_ee_prot3w(zw), v);
}

static inline Matrix &RotY(Matrix &m, f32 angle)
{
    func_00441F40(&m);
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    s128 x = Pack(c, 0.0f, -s, 0.0f);
    s128 y = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    s128 z = func_0044BD3C(s, 0.0f, c, 0.0f);
    s128 pos = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = pos;
    return m;
}

static inline Matrix &RotX(Matrix &m, f32 angle)
{
    func_00441F40(&m);
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    s128 x = Pack(1.0f, 0.0f, 0.0f, 0.0f);
    s128 y = func_0044BD3C(0.0f, c, s, 0.0f);
    s128 z = func_0044BD3C(0.0f, -s, c, 0.0f);
    s128 pos = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = pos;
    return m;
}

static inline Matrix &Scale(Matrix &m, f32 size)
{
    func_00441F40(&m);
    Vec v = (Vec)func_0044BD3C(size, size, size, 0.0f);
    Vec x = __builtin_mips5900_vsub(14, v, v, v);
    Vec y = __builtin_mips5900_vsub(13, v, v, v);
    Vec z = __builtin_mips5900_vsub(11, v, v, v);
    m.row[0] = (s128)x;
    m.row[1] = (s128)y;
    m.row[2] = (s128)z;
    m.row[3] = (s128)unit;
    return m;
}

static inline Matrix &Translate(Matrix &m, s128 position)
{
    func_00441F40(&m);
    /* matching device: the two masked moves define all four lanes before use. */
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)position, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    s128 r = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(r, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.row[3] = (s128)w;
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    return m;
}

extern "C" void func_002980EC(Machine *self, Screen *screen)
{
    func_0052A418(self, 0, 4, D_006F0430, 4, screen);
    self->vtable = D_006AFEF0;
    self->view = 0;
    self->sound = -1;
    self->count = 0;
    self->child = 0;
    self->state = 0;
    self->step = 0;
    self->closing = 0;
    self->result = 0;
    self->timer = 0;

    Name name;
    void *manager = func_00281870();
    func_0035AB88(&name, D_006F0DC8);
    void *set = func_002818B8(manager, &name);
    func_0027CE10(set);

    void *view = D_0064943C;
    func_00253FBC(view, 0x200, D_00649DC4);
    func_002540E4(view, Pack(0.0f, 0.0f, 0.0f, 0.0f), Pack(0.0f, 0.0f, 1.0f, 0.0f), Pack(0.0f, -1.0f, 0.0f, 0.0f), 0.0f);
    func_00254094(view, 10.0f);
    func_00254560(view, 1);

    self->enabled[0] = 1;
    {
        int i = 0;
        const Save *data = &D_00649910;
        const u8 *src = data->unlocked;
        for (; i < 3; ++i)
            ((u8 *)(i + (int)self))[0x161] = *src++;
    }

    for (int i = 0; i < 4; ++i) {
        Matrix world, turn, tmp, scale;
        const Layout *base = D_006F14C0;
        int off = sizeof(Layout) * i;
        /* matching device: subtracting the negated offset keeps the table base as the first operand of the sum. */
        int back = -off;
        const Layout *p = (const Layout *)((int)base - back);
        f32 angle = -0.5235986114f;
        /* matching device: the empty statement takes the scheduling slot between the angle and the 1.0 constant. */
        asm("" : "+f"(angle));
        f32 x = p->x;
        f32 z = p->z;
        s128 xy;
        /* matching device: the unused third operand counts one more use of the pointer, which puts it in t7. */
        asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(0.0f), "r"(x), "r"(p));
        s128 zw = m2c_ee_ppacw_bits(0.0f, z);
        world = Translate(turn, m2c_ee_ppacw(zw, xy));

        turn = RotX(tmp, angle);
        turn.row[3] = Point(Pack(0.0f, 0.0f, 10.0f, 0.0f));
        turn = Multiply(tmp, turn, world);

        /* matching device: copy the rows one by one, so that the unit row is stored directly from vf0. */
        Matrix &small = Scale(scale, 0.01f);
        tmp.row[0] = small.row[0];
        tmp.row[1] = small.row[1];
        tmp.row[2] = small.row[2];
        tmp.row[3] = (s128)unit;
        /* matching device: keep the position row in t6. */
        register s128 at asm("$14") = turn.row[3];
        tmp.row[3] = Point(at);
        world = tmp;

        func_0035AB88(&name, ((const Layout *)(off + (int)base))->name);
        self->models[i] = func_0027F8CC(set, &name, &world, 0);
        func_0026AEEC(self->models[i], Pack(0.3f, 0.3f, 0.3f, 1.0f), 1.0f);
        if (!((u8 *)(i + (int)self))[0x160])
            self->models[i]->visible = 0;
    }

    {
        Matrix world, product, turn, tmp;
        world = Scale(product, 0.03f);
        turn = RotY(tmp, 3.141592026f);
        world = Multiply(product, turn, world);
        world.row[3] = Point(Pack(0.0f, -0.5f, 10.0f, 0.0f));
        func_0035AB88(&name, D_006F0DD0);
        self->hand = func_0027F8CC(set, &name, &world, 0);
    }
    void *motion = self->hand->motion;
    func_0035AB88(&name, D_006F0DE0);
    func_0023C3D8(motion, &name);
    self->selected = -1;

    void *root = screen->root;
    {
        Track *track = func_002A8FFC(root, D_006F0A88);
        if (track) {
            func_002A8930(track, 1);
            func_002A89E8(track, 0);
            track->enabled = 1;
            track->play();
        }
    }
    {
        Track *track = func_002A91D8(root, D_006F0A70);
        if (track)
            func_002A89E8(track, 0);
    }
    func_00202DE8(0.0f, 1.0f);
    Track *track = func_002A8FFC(screen->root, D_006F0A70);
    if (track)
        track->play();
}
