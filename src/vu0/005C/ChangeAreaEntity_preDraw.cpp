/* matching device: -mvu0-use-vf1-vf31 for the translation and scale matrices. */
#include "game/entity/ChangeAreaEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

struct DbgDraw;
extern "C" void DbgDraw_construct(DbgDraw *) throw();

/* The debug-draw context: a function-local static built by DbgDraw_construct on first use (guard D_0072C6C8). */
struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { DbgDraw_construct(this); }
};

inline DbgDraw &GetD_0072C6E0()
{
    static DbgDraw s;
    return s;
}

static inline s128 Vec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

typedef float Vec __attribute__((vector_size(16)));

/* matching device: vf0 supplies zero in XYZ and one in W. */
register Vec unit asm("vf0");

typedef m2c_ee_v2di Pair;
typedef m2c_ee_v4si Words;
struct Rows { Pair x, y, z; Vec w; };
union MatrixRows { s128 row[4]; Rows basis; };
extern "C" {
void DbgDraw_setDepthWrite(DbgDraw *, s32) throw();
void DbgDraw_setDepthTest(DbgDraw *, s32) throw();
void DbgDraw_addBox(DbgDraw *, const MatrixRows *, s128, s32);
void Matrix_construct(MatrixRows *);
MatrixRows *Matrix_multiply(MatrixRows *, const MatrixRows *, const MatrixRows *);
}

static inline void Scale(MatrixRows &copy, MatrixRows &m, s128 scale)
{
    Matrix_construct(&m);
    Vec s = (Vec)scale;
    m.row[0] = (s128)__builtin_mips5900_vsub(14, s, s, s);
    m.row[1] = (s128)__builtin_mips5900_vsub(13, s, s, s);
    m.row[2] = (s128)__builtin_mips5900_vsub(11, s, s, s);
    m.row[3] = (s128)unit;
    copy = m;
}

static inline void Translate(MatrixRows &copy, MatrixRows &m, s128 t)
{
    Matrix_construct(&m);
    // The two masked moves write all four lanes.
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    Pair z = (Pair)(__int128_t)0;
    Pair r3 = __builtin_mips5900_pcpyud(z, (Pair)__builtin_mips5900_prot3w((Words)unit));
    Pair r1 = __builtin_mips5900_pcpyud(r3, z);
    Words r0 = __builtin_mips5900_prot3w((Words)r1);
    Words r2 = __builtin_mips5900_prot3w(r0);
    m.basis.w = w;
    m.basis.x = (Pair)r0;
    m.basis.y = r1;
    m.basis.z = (Pair)r2;
    copy.basis.x = m.basis.x;
    copy.basis.y = m.basis.y;
    copy.basis.z = m.basis.z;
    copy.basis.w = m.basis.w;
}

typedef simd::Octaword Name;

extern "C" {
MatrixRows *Matrix_fromQuaternion(MatrixRows *, s128);
void EntitySwitches_takeMessages(void *);
u8 EntitySwitches_isSensorOn(void *);
const Name *stage_getAreaName();
u8 stage_isSnakeGame();
s32 isDebugDisplayOn();
void transmitters_add(s32, const Name *, const s128 *);
void collision_addBox(s32, s128, const MatrixRows &, s128, ChangeAreaEntity *, s32);
}

static inline bool Equal(const ChangeAreaEntity &obj, const Name &b)
{
    return sameName(obj.nextArea.lo, b.lo) && sameName(obj.nextArea.hi, b.hi);
}

/* matching device: the bool return preserves the XOR after comparing both name halves. */
static inline bool Different(const ChangeAreaEntity &obj, const Name &b) { return !Equal(obj, b); }

static inline void Rotation(MatrixRows &copy, MatrixRows &m, s128 q)
{
    Matrix_construct(&m);
    copy = *Matrix_fromQuaternion(&m, q);
}

static inline void Multiply(MatrixRows &dst, const MatrixRows &a, const MatrixRows &b)
{
    Matrix_construct(&dst);
    Matrix_multiply(&dst, &a, &b);
}

/* matching device: expand each submission at its own stack slot and keep the field offsets relative to self. */
#define SUBMIT_VOLUME(volume, copy, id) \
    do { \
        s128 angle = (volume).rotation; \
        Matrix_construct(&work); \
        const MatrixRows *src = Matrix_fromQuaternion(&work, angle); \
        s128 row = src->row[0]; \
        /* matching device: place the type before transferring the position. */ \
        register s32 type asm("a0") = 1; \
        s128 pos = (volume).position; \
        /* matching device: prepare the matrix argument before storing the first row. */ \
        register MatrixRows *out asm("a2") = &copy; \
        /* matching device: store the first row once the position is loaded. */ \
        asm("sq %1,%0" : "=m"(copy.row[0]) : "r"(row), "r"(pos)); \
        /* matching device: set up the owner and tag between the first two rows. */ \
        register ChangeAreaEntity *owner asm("t0") = self; \
        /* matching device: reserve t1 for the volume index. */ \
        register s32 tag asm("t1") = id; \
        /* matching device: hold the owner in t0 before copying the remaining rows. */ \
        asm("" : : "r"(owner)); \
        copy.row[1] = src->row[1]; \
        copy.row[2] = src->row[2]; \
        copy.row[3] = src->row[3]; \
        collision_addBox(type, pos, *out, (volume).size, owner, tag); \
    } while (0)

extern "C" void ChangeAreaEntity_preDraw(ChangeAreaEntity *self)
{
    self->leaving = 0;
    self->touched = 0;
    EntitySwitches_takeMessages(&self->visibility);
    if (self->transmitterType == 5) {
        transmitters_add(3, &self->nextArea, (const s128 *)self->transmitterMatrix);
        transmitters_add(5, &self->bananaName, (const s128 *)self->transmitterMatrix);
    } else {
        const Name *other = stage_getAreaName();
        const Name *name = &self->nextArea;
        if (Different(*self, *other))
            transmitters_add(self->transmitterType, name, (const s128 *)self->transmitterMatrix);
    }

    /* matching device: the two draws reuse the matrix slots in different orders. */
    MatrixRows first, work, second, rot1, pose, translation, scale, temp, rot2;
    if (EntitySwitches_isSensorOn(&self->visibility))
        SUBMIT_VOLUME(self->box, first, 1);
    if (!stage_isSnakeGame())
        SUBMIT_VOLUME(self->preloadBox, second, 2);
    if (!isDebugDisplayOn())
        return;

    Rotation(rot1, work, self->box.rotation);
    DbgDraw &d = GetD_0072C6E0();
    DbgDraw_setDepthWrite(&d, 1);
    DbgDraw_setDepthTest(&d, 1);
    s128 green = Vec4(0.0f, 1.0f, 0.0f, 1.0f);
    Translate(translation, scale, self->box.position);
    Multiply(pose, translation, rot1);
    Scale(scale, temp, self->box.size);
    Multiply(work, pose, scale);
    DbgDraw_addBox(&d, &work, green, 0);
    if ((self->ticks >> 3) & 3) {
        Rotation(rot2, temp, self->preloadBox.rotation);
        DbgDraw &d = GetD_0072C6E0();
        DbgDraw_setDepthWrite(&d, 1);
        DbgDraw_setDepthTest(&d, 1);
        s128 yellow = Vec4(1.0f, 1.0f, 0.0f, 1.0f);
        Translate(translation, pose, self->preloadBox.position);
        Multiply(scale, translation, rot2);
        Scale(pose, work, self->preloadBox.size);
        Multiply(temp, scale, pose);
        DbgDraw_addBox(&d, &temp, yellow, 0);
    }
}

#undef SUBMIT_VOLUME
