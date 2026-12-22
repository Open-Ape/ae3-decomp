/* matching device: -mvu0-use-vf1-vf31 enables the vector register moves. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant W lane. */
register v4sf vz asm("vf0");

struct Name {
    u128 a, b;
};

struct Matrix {
    u128 r[4];
    Matrix() {}
    Matrix(const Matrix &m) { r[0] = m.r[0]; r[1] = m.r[1]; r[2] = m.r[2]; r[3] = m.r[3]; }
};

/* The layouts and field names are inferred from field accesses. */
struct Model {
    u8 pad00[0x30];
    bool visible;
    u8 pad31[0xCB];
    void *motion;
};

/* One icon per gadget on the selection wheel; the RC car has a separate propeller model. */
struct GadgetWheel {
    s32 state[7];
    u8 pad1C[0x14];
    Model *icon[7];
    Model *propeller;
    Matrix origin;
    f32 angle[7];
    f32 target[7];
    bool turned;
    bool clockwise;
    s32 selected;
    s32 fD0;
    f32 phase[7];
    f32 fade[7];
};

struct SaveState {
    s32 character;
    u8 pad04[0x3C];
    s32 gadget[7];
};

extern "C" {
extern SaveState D_00649910;
extern const Name D_006F3F20, D_006F3F40, D_006F3F60, D_006F3F80, D_006F3FA0, D_006F3FC0, D_006F3FE0;
extern const Name D_006F4000, D_006F4020, D_006F4040, D_006F4060, D_006F4080, D_006F40A0, D_006F40C0;
extern const Name D_006F40E0, D_006F4100;
extern const Name D_006F4120, D_006F4140, D_006F4160, D_006F4180, D_006F41A0, D_006F41C0, D_006F41E0;
extern const Name D_006F4200, D_006F4220, D_006F4240, D_006F4260, D_006F4280, D_006F42A0, D_006F42C0;
extern const Name D_006F42E0, D_006F4300;
void func_0023C3D8(void *, const Name &);
Model *func_00240118(const Name &, const Matrix &);
const Name *func_0034A890();
void func_00441F40(Matrix *);
void func_00539468(GadgetWheel *self, s32 selected);
}

static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack the low float words in pairs. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

static inline Matrix Translate(u128 t)
{
    Matrix m;
    func_00441F40(&m);
    v2di z = (v2di)(__int128_t)0;
    v2di zw = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    u128 r1 = (u128)__builtin_mips5900_pcpyud(zw, z);
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    u128 r3 = (u128)__builtin_mips5900_vmove(8, vz, w);
    m.r[3] = r3;
    u128 r0 = (u128)__builtin_mips5900_prot3w((v4si)r1);
    m.r[1] = r1;
    u128 r2 = (u128)__builtin_mips5900_prot3w((v4si)r0);
    m.r[0] = r0;
    m.r[2] = r2;
    return Matrix(m);
}

void func_00539468(GadgetWheel *self, s32 selected)
{
    SaveState *save = &D_00649910;
    s32 i = 6;

    /* matching device: identical arms end the basic block, so the live-range pass copies the counter for the first loop. */
    if (save->character == 0)
        self->state[0] = save->gadget[0];
    else
        self->state[0] = save->gadget[0];
    self->state[1] = save->gadget[1];
    self->state[2] = save->gadget[2];
    self->state[3] = save->gadget[3];
    self->state[4] = save->gadget[4];
    self->state[5] = save->gadget[5];
    self->state[6] = save->gadget[6];
    s32 slot = 0;
    do {
        self->phase[slot] = 0.0f;
        self->fade[slot] = 0.6f;
        slot++;
    } while (--i >= 0);
    /* matching device: copy the rows in this order. */
    Matrix start = Translate(Pack(0.0f, 0.0f, 1.0f, 0.0f));
    self->origin.r[2] = start.r[2];
    self->origin.r[0] = start.r[0];
    self->origin.r[3] = start.r[3];
    self->origin.r[1] = start.r[1];
    Name name;

    if (save->character == 0) {
        for (i = 0; i < 7; i++) {
            if (!self->icon[i]) {
                if (self->state[i] == 2) {
                    switch (i) {
                    case 0: name = Name(D_006F3F20); break;
                    case 1: name = Name(D_006F3F40); break;
                    case 2: name = Name(D_006F3F60); break;
                    case 3: name = Name(D_006F3F80); break;
                    case 4: name = Name(D_006F3FA0); break;
                    case 5: name = *func_0034A890(); break;
                    case 6: name = Name(D_006F3FC0); break;
                    }
                } else {
                    name = Name(D_006F3FE0);
                }
                Model *model = func_00240118(name, self->origin);
                void *motion = model->motion;
                self->icon[i] = model;
                switch (i) {
                case 0: func_0023C3D8(motion, Name(D_006F4000)); break;
                case 1: func_0023C3D8(motion, Name(D_006F4020)); break;
                case 2: func_0023C3D8(motion, Name(D_006F4040)); break;
                case 3: func_0023C3D8(motion, Name(D_006F4060)); break;
                case 4: func_0023C3D8(motion, Name(D_006F4080)); break;
                case 5: func_0023C3D8(motion, Name(D_006F40A0)); break;
                case 6: func_0023C3D8(motion, Name(D_006F40C0)); break;
                }
            }
        }
        if (!self->propeller) {
            Model *model = func_00240118(Name(D_006F40E0), self->origin);
            void *motion = model->motion;
            Name sel = Name(D_006F4100);
            self->propeller = model;
            func_0023C3D8(motion, sel);
            self->propeller->visible = false;
        }
    } else {
        for (i = 0; i < 7; i++) {
            if (!self->icon[i]) {
                if (self->state[i] == 2) {
                    switch (i) {
                    case 0: name = Name(D_006F4120); break;
                    case 1: name = Name(D_006F4140); break;
                    case 2: name = Name(D_006F4160); break;
                    case 3: name = Name(D_006F4180); break;
                    case 4: name = Name(D_006F41A0); break;
                    case 5: name = *func_0034A890(); break;
                    case 6: name = Name(D_006F41C0); break;
                    }
                } else {
                    name = Name(D_006F41E0);
                }
                Model *model = func_00240118(name, self->origin);
                void *motion = model->motion;
                self->icon[i] = model;
                switch (i) {
                case 0: func_0023C3D8(motion, Name(D_006F4200)); break;
                case 1: func_0023C3D8(motion, Name(D_006F4220)); break;
                case 2: func_0023C3D8(motion, Name(D_006F4240)); break;
                case 3: func_0023C3D8(motion, Name(D_006F4260)); break;
                case 4: func_0023C3D8(motion, Name(D_006F4280)); break;
                case 5: func_0023C3D8(motion, Name(D_006F42A0)); break;
                case 6: func_0023C3D8(motion, Name(D_006F42C0)); break;
                }
            }
        }
        if (!self->propeller) {
            Model *model = func_00240118(Name(D_006F42E0), self->origin);
            void *motion = model->motion;
            Name sel = Name(D_006F4300);
            self->propeller = model;
            func_0023C3D8(motion, sel);
            self->propeller->visible = false;
        }
    }

    /* Icons are spaced a seventh of a turn apart, starting near 140 degrees. */
    s32 index = selected;
    for (s32 n = 0; n < 7; n++) {
        self->target[index] = self->angle[index] = n * 0.8971428f + 2.4422219f;
        index = index != 6 ? index + 1 : 0;
    }
    self->selected = selected;
    self->clockwise = true;
    self->turned = false;
}
