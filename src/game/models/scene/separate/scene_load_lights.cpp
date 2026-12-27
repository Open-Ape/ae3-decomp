/*
 * The lights of a stage, from its file "ltb".
 *
 * The file is a list of records. Each light is followed by its regions: the boxes and spheres where it shines.
 *
 * matching device: the lights and the vectors have types of their own here. The compiler may change the order of a load
 * and a store only when their types are different, so the types decide the order of the copies.
 */

#include "game/types.h"
#include "m2c_ee_packed.h"

typedef float Floats __attribute__((vector_size(16)));

/* The constant vector (0, 0, 0, 1) of the vector unit. */
register Floats vf0 asm("vf0");

/* Three types with the same contents. */
struct RecordVector { u128 quad; };
struct VectorA { u128 quad; };
struct VectorB { u128 quad; };

static inline u128 load(const RecordVector &from) { RecordVector v = from; return v.quad; }
static inline u128 loadA(const RecordVector &from) { VectorA v = *(const VectorA *)&from; return v.quad; }
static inline u128 loadB(const RecordVector &from) { VectorB v = *(const VectorB *)&from; return v.quad; }
static inline void store(VectorA &to, u128 quad) { VectorA v; v.quad = quad; to = v; }
static inline void store(VectorB &to, u128 quad) { VectorB v; v.quad = quad; to = v; }

struct Vector;

/* One lane of a vector, by its number. */
struct Lane {
    Vector *const vector;
    const s32 index;

    Lane(Vector *vector, s32 index) : vector(vector), index(index) {}
    f32 get() const;
    operator f32() const;
    void operator=(f32 value) const;
};

struct Vector {
    u128 quad;

    Vector() {}
    Vector(u128 bits) { quad = bits; }
    Lane operator[](s32 index) { return Lane(this, index); }
};

struct LightFile {
    u32 tag;                /* the lower three bytes are "LTB" */
    s32 unknown_04[2];
    s32 count;              /* of the lights */
};

struct Record {
    enum Kind { AMBIENT = 0, DIRECTIONAL = 1, POINT = 2, HEMISPHERE = 3, BOX = 10, SPHERE = 11 };

    s32 kind;               /* 0x00 */
    s32 unknown_04;
    s32 regionCount;        /* 0x08: so many of the next records are regions of this light */
    s32 size;               /* 0x0C: of this record, in units of 16 bytes */

    RecordVector nameLo, nameHi;        /* 0x10 */
    RecordVector color;                 /* 0x30 */
    RecordVector direction;             /* 0x40: of a directional light, away from it. A point light has its position here and the
                                         * square of its radius in the last lane, a hemisphere light its other color */
    RecordVector hemisphereDirection;   /* 0x50 */
};

/* A box where a light shines. */
struct BoxRecord {
    s32 kind, unknown_04, unknown_08, size;
    RecordVector rotation;              /* 0x10 */
    RecordVector position;              /* 0x20 */
    RecordVector edges;                 /* 0x30: the whole length */
};

/* A sphere where a light shines. */
struct SphereRecord {
    s32 kind, unknown_04, unknown_08, size;
    RecordVector sphere;                /* 0x10: the middle, and the radius in the last lane */
};

struct LightManager;

struct Scene {
    u8 unknown_00[0x28];
    LightManager *lights;   /* 0x28 */
};

extern "C" u8 Scene_Light_vtable[], Scene_Ambient_vtable[], Scene_DirLight_vtable[], Scene_PointLight_vtable[],
    Scene_HemiSphLight_vtable[];

static inline u128 scale(u128 v, f32 factor)
{
    return (u128)__builtin_mips5900_vmulf(15, (Floats)v, factor, (Floats)v);
}

/* matching device: the character makes the store of the pointer wait for all loads. */
union Vtable {
    void *functions;
    char any;
};

/* The classes of lights of game/models/scene.h, made from a record. */
struct Ambient {
    Vtable vtable;
    Vector nameLo, nameHi, color;
    u8 off;
    s32 mask;

    /* matching device: always_inline, also for the others; retail has no function for them. */
    Ambient(const Record *record) __attribute__((always_inline));
    ~Ambient() { vtable.functions = Scene_Light_vtable; }
};

inline Ambient::Ambient(const Record *record)
{
    u128 lo = load(record->nameLo);
    u128 color = load(record->color);
    nameLo.quad = lo;
    this->color.quad = color;
    off = 0;
    mask = 15;
    nameHi.quad = load(record->nameHi);
    vtable.functions = Scene_Ambient_vtable;
}

struct DirLight {
    Vtable vtable;
    VectorA nameLo;
    VectorB nameHi, color;
    u8 off;
    s32 mask;
    VectorB direction;

    DirLight(const Record *record) __attribute__((always_inline));
    ~DirLight() { vtable.functions = Scene_Light_vtable; }
};

inline DirLight::DirLight(const Record *record)
{
    u128 lo = load(record->nameLo);
    u128 towards = scale(load(record->direction), -1.0f);
    store(nameLo, lo);
    u128 color = loadB(record->color);
    u128 hi = loadA(record->nameHi);
    store(this->color, color);
    store(nameHi, hi);
    off = 0;
    mask = 15;
    store(direction, towards);
    vtable.functions = Scene_DirLight_vtable;
}

struct PointLight {
    Vtable vtable;
    Vector nameLo, nameHi, color;
    u8 off;
    /* matching device: the character has the same use as in Vtable. */
    union {
        s32 mask;
        char any;
    };
    Vector position;        /* and the radius in the last lane */

    PointLight(const Record *record, u128 position) __attribute__((always_inline));
    ~PointLight() { vtable.functions = Scene_Light_vtable; }
};

inline PointLight::PointLight(const Record *record, u128 position)
{
    nameLo.quad = load(record->nameLo);
    off = 0;
    u128 color = load(record->color);
    u128 hi = load(record->nameHi);
    this->color.quad = color;
    nameHi.quad = hi;
    this->position.quad = position;
    mask = 15;
    vtable.functions = Scene_PointLight_vtable;
}

struct HemiSphLight {
    Vtable vtable;
    VectorA nameLo, nameHi, color;
    bool off;
    s32 mask;
    Vector direction;
    VectorA otherColor;

    HemiSphLight(const Record *record, u128 direction) __attribute__((always_inline));
    ~HemiSphLight() { vtable.functions = Scene_Light_vtable; }
};

inline HemiSphLight::HemiSphLight(const Record *record, u128 direction)
{
    u128 color = load(record->color);
    u128 lo = load(record->nameLo);
    store(this->color, color);
    store(nameLo, lo);
    off = false;
    this->direction.quad = direction;
    mask = 15;
    u128 hi = load(record->nameHi);
    u128 other = load(record->direction);
    store(otherColor, other);
    store(nameHi, hi);
    vtable.functions = Scene_HemiSphLight_vtable;
}

/* Scene::LightManager::LightRegion of game/models/scene.h. */
struct LightRegion {
    Vector x, y, z, position;       /* the matrix from the region into the world */
    Vector size;            /* half the edges of a box, or the radius */
    Vector high, low;       /* LightManager_addRegion fills them */
    s32 shape;              /* -1 everywhere, 0 box, 1 sphere */
    s32 light;
};

extern "C" {
s32 Scene_addAmbient(Scene *self, const Ambient &light) throw();
s32 Scene_addDirLight(Scene *self, const DirLight &light) throw();
s32 Scene_addPointLight(Scene *self, const PointLight &light) throw();
s32 Scene_addHemiSphLight(Scene *self, const HemiSphLight &light) throw();
void Scene_buildLightTree(Scene *self);
void LightManager_addRegion(LightManager *self, const LightRegion &region);
void Matrix_construct(LightRegion *matrix);                        /* the constructor of a matrix */
void Matrix_fromQuaternion(LightRegion *matrix, u128 rotation);         /* the matrix of a rotation */
f32 simd_Vector_get(u128 v, s32 lane) throw();                    /* one lane */
u128 simd_Vector_with(u128 v, s32 lane, f32 value) throw();        /* replaces one lane */
}

inline f32 Lane::get() const
{
    u128 t;
    f32 value;
    /* matching device: the shift by a number of bytes has no builtin; the waiting instructions are part of it. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(vector->quad));
    /* matching device: a move from an integer to a float register that keeps the lower word. */
    asm("sll %0,%1,0" : "=r"(value) : "r"(t));
    return value;
}

inline Lane::operator f32() const { return simd_Vector_get(vector->quad, index); }

inline void Lane::operator=(f32 value) const
{
    store(*(VectorA *)vector, simd_Vector_with(vector->quad, index, value));
}

static inline Record *next(Record *record)
{
    return (Record *)((u8 *)record + record->size * 16);
}

/* Adds the lights and regions of a file. The number of lights, or -1 if the data is something else. */
extern "C" s32 Scene_loadLights(Scene *self, LightFile *file)
{
    if ((file->tag & 0xFFFFFF) != 0x42544C)
        return -1;
    Record *record = (Record *)(file + 1);
    s32 count = file->count;
    s32 light = -1;
    for (s32 n = 0; n < count; ++n) {
        switch (record->kind) {
        case Record::AMBIENT:
            light = Scene_addAmbient(self, Ambient(record));
            break;
        case Record::DIRECTIONAL:
            light = Scene_addDirLight(self, DirLight(record));
            break;
        case Record::POINT: {
            Vector position = Vector(record->direction.quad);
            position[3] = __builtin_sqrtf(position[3].get());
            light = Scene_addPointLight(self, PointLight(record, position.quad));
            break;
        }
        case Record::HEMISPHERE:
            light = Scene_addHemiSphLight(self, HemiSphLight(record, scale(record->hemisphereDirection.quad, -1.0f)));
            break;
        }
        s32 regionCount = record->regionCount;
        record = next(record);
        for (s32 i = 0; i < regionCount; ++i, record = next(record)) {
            switch (record->kind) {
            case Record::BOX: {
                LightRegion region;
                Matrix_construct(&region);
                region.shape = -1;
                region.light = light;
                Matrix_fromQuaternion(&region, ((const BoxRecord *)record)->rotation.quad);
                region.position.quad = ((const BoxRecord *)record)->position.quad;
                region.size = Vector(scale(((const BoxRecord *)record)->edges.quad, 0.5f));
                region.shape = 0;
                LightManager_addRegion(self->lights, region);
                break;
            }
            case Record::SPHERE: {
                LightRegion region;
                Vector &sphere = *(Vector *)&((SphereRecord *)record)->sphere;
                Matrix_construct(&region);
                region.shape = -1;
                region.light = light;
                /* The matrix that changes nothing, moved to the middle of the sphere. */
                region.position.quad = m2c_ee_pcpyud(0, m2c_ee_prot3w((u128)vf0));
                region.y.quad = m2c_ee_pcpyud(region.position.quad, 0);
                region.x.quad = m2c_ee_prot3w(region.y.quad);
                region.z.quad = m2c_ee_prot3w(region.x.quad);
                region.position.quad = m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(1.0f, sphere.quad)), sphere.quad);
                region.size[0] = (f32)sphere[3];
                region.shape = 1;
                LightManager_addRegion(self->lights, region);
                break;
            }
            }
        }
    }
    Scene_buildLightTree(self);
    return count;
}
