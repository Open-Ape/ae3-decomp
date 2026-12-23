/* Factory: fills an area with actors on a 20-unit grid, or makes one actor when the settings name no area.
 * matching device: -mvu0-use-vf1-vf31 for the position increments. Class and field names are inferred. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

struct Name { s128 lo, hi; };
/* The unset name is zero in both halves. */
struct NoName : Name { NoName() { lo = 0; hi = 0; } };

struct Matrix { u128 x, y, z, w; };
struct Pose { Words pos; u128 dir; Words scale; Matrix matrix; };
struct Params { Matrix matrix; Pose pose; };
struct Settings { Name kind, group, place, model, target, area; };

extern "C" {
void func_00379B9C(Pose *, Name, s32) throw();
void func_00379864(Pose *) throw();
/* matching device: the result is not used here, so it is declared void. */
void func_0037A0B8(Pose *) throw();
Matrix *func_0037A1CC(Pose *) throw();
void func_00441F40(Matrix *) throw();
/* matching device: the last two arguments carry the struct names of this file; the definition names them differently. */
void DropableEntity_construct(void *, Settings *, Params *) throw();
}

/* The actor built by DropableEntity_construct. */
struct Actor {
    u8 data[0x430];
    Actor(Settings *settings, Params *params) { DropableEntity_construct(this, settings, params); }
};

static inline s32 equalHalf(s128 a, s128 b)
{
    u64 differs = ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    /* matching device: test the packed comparison in the low 64 bits. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(differs));
    return result;
}

static inline bool lacksArea(const Settings *settings, const Name &none)
{
    return equalHalf(settings->area.lo, none.lo) && equalHalf(settings->area.hi, none.hi);
}

static inline bool hasArea(const Settings *settings, const Name &none)
{
    return !lacksArea(settings, none);
}

static inline s128 makeVec(f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: pack the low half before the high half. */
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline Vec add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline f32 lowWord(u128 value)
{
    f32 f;
    /* matching device: read the low word without a numeric conversion. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(value));
    return f;
}

static inline f32 getX(const Words &v) { return lowWord((u128)v); }
static inline f32 getZ(const Words &v) { return lowWord(m2c_ee_pcpyud((s128)v, 0)); }

/* Reference to one lane of a vector. */
struct Lane {
    Vec *const value;
    const s32 index;
    Lane(Vec *v, s32 i) : value(v), index(i) {}
    operator f32() const
    {
        u128 lane;
        /* matching device: wait for the vector load and shift the selected word to the low lane. */
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2"
            : "=r"(lane) : "r"(4 * index), "r"(*value));
        return lowWord(lane);
    }
};

static inline bool less(f32 a, f32 b) { return a < b; }

extern "C" void *func_00373FC8(Settings *settings)
{
    NoName none;
    Pose source;
    Vec pos = (Vec)makeVec(0.0f, 0.0f, 0.0f, 1.0f);
    void *result = 0;
    if (hasArea(settings, none)) {
        {
            /* matching device: reserve the two quadwords below the name argument. */
            Words unused[2];
            func_00379B9C(&source, settings->area, 0);
        }
        func_0037A0B8(&source);
        for (; less(Lane(&pos, 0), getX(source.scale)); pos = add(pos, (Vec)makeVec(20.0f, 0.0f, 0.0f, 0.0f))) {
            for (; less(Lane(&pos, 2), getZ(source.scale)); pos = add(pos, (Vec)makeVec(0.0f, 0.0f, 20.0f, 0.0f))) {
                Params params;
                func_00441F40(&params.matrix);
                func_00379864(&params.pose);
                params.matrix = source.matrix;
                params.pose.pos = (Words)pos;
                params.pose.scale = (Words)makeVec(1.0f, 1.0f, 1.0f, 0.0f);
                result = new Actor(settings, &params);
            }
        }
    } else {
        Params params;
        func_00441F40(&params.matrix);
        func_00379864(&params.pose);
        {
            /* matching device: reserve the two quadwords above the name argument. */
            Words unused[2];
            func_00379B9C(&source, settings->place, 1);
        }
        params.matrix = *func_0037A1CC(&source);
        params.pose.pos = (Words)makeVec(0.0f, 0.0f, 0.0f, 1.0f);
        params.pose.scale = (Words)makeVec(1.0f, 1.0f, 1.0f, 0.0f);
        result = new Actor(settings, &params);
    }
    return result;
}
