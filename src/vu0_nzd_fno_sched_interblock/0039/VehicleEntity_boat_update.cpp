/* Updates the vehicle for one frame and keeps its water ripple under it. */
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 and vf0 for the constant W row, -mno-check-zero-division for the
   constant remainder and -fno-sched-interblock to keep both arms of the ripple test in their own blocks. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Matrix { Vec x, y, z, w; };
struct Name { s128 lo, hi; };
/* The handle is copied as one unaligned word. */
/* The nontrivial copy returns it through a hidden pointer, the first parameter in the definition of func_00165518. */
struct Handle {
    char id[4];
    Handle(const Handle &h) { *this = h; }
};
struct Motion { s128 direction, position; };

/* Layout inferred from the update calls and field accesses. */
struct VehicleEntity_boat {
    u8 pad0[0x7C0];
    Motion motion;
    u8 pad7E0[0x100];
    Matrix world;
    u8 pad920[0x18E];
    Handle ripple;
    u8 padAB2[0x76];
    f32 timer;
    f32 waterHeight;
    u8 padB30[4];
    s32 frames;
};

extern "C" {
extern f32 D_00635484;
extern const char D_0071E540[];
void func_003A6AF0(VehicleEntity_boat *);
void func_003A0028(Motion *);
void func_003A02D8(Motion *, Matrix *);
void func_00392B18(VehicleEntity_boat *);
void func_003931B8(VehicleEntity_boat *, f32);
void func_003A0328(Motion *, f32);
void func_003A05D0(Motion *, f32);
void func_003923E0(VehicleEntity_boat *);
s32 func_001651E4(Handle *);
void func_00441F40(Matrix *);
s128 func_0044BD3C(f32, f32, f32, f32);
void *func_001652A8(Handle *);
void func_0015DF6C(void *, const Matrix *);
Name Octaword_fromText(const char *);
Handle func_00165518(const Name &, s128, s128);
void func_00165410(Handle *, f32);
}

static inline s128 withY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: replace the Y word without converting the float. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

static inline s128 withW(s128 v, f32 w)
{
    s128 t = m2c_ee_ppacw_bits(w, v);
    return m2c_ee_pcpyld(m2c_ee_prot3w(t), v);
}

static inline s128 vec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* Each row keeps one component of the scale and clears the others. */
static inline void setScale(Matrix &m, f32 x, f32 y, f32 z)
{
    s128 v = func_0044BD3C(x, y, z, 0.0f);
    m.x = __builtin_mips5900_vsub(14, (Vec)v, (Vec)v, (Vec)v);
    m.y = __builtin_mips5900_vsub(13, (Vec)v, (Vec)v, (Vec)v);
    m.z = __builtin_mips5900_vsub(11, (Vec)v, (Vec)v, (Vec)v);
    m.w = unit;
}

static inline void copyScale(Matrix &to, const Matrix &from)
{
    to.x = from.x;
    to.y = from.y;
    to.z = from.z;
    to.w = unit;
}

extern "C" void VehicleEntity_boat_update(VehicleEntity_boat *self)
{
    f32 dt = 1.0f / D_00635484;
    func_003A6AF0(self);
    self->frames = (self->frames + 1) % 120;
    func_003A0028(&self->motion);
    func_003A02D8(&self->motion, &self->world);
    func_00392B18(self);
    func_003931B8(self, dt);
    func_003A0328(&self->motion, dt);
    func_003A05D0(&self->motion, dt);
    func_003923E0(self);

    s128 pos = withY(self->motion.position, self->waterHeight);
    Handle *ripple = &self->ripple;
    /* matching device: both matrices are declared here so the name and handle below get their own stack slots. */
    Matrix pose, basis;
    if (func_001651E4(ripple)) {
        func_00441F40(&basis);
        setScale(basis, 1.0f, 1.0f, 1.0f);
        copyScale(pose, basis);
        pose.w = (Vec)withW(pos, 1.0f);
        func_0015DF6C(func_001652A8(ripple), &pose);
    } else {
        *ripple = func_00165518(Octaword_fromText(D_0071E540), withW(pos, 1.0f), vec4(1.0f, 1.0f, 1.0f, 0.0f));
        func_00165410(ripple, 0.0f);
    }
    self->timer -= dt;
}
