#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: -mvu0-use-vf1-vf31 makes the unit vector available in vf0. */
register Vec unit asm("vf0");

struct Vec4 {
    u128 q;
    Vec4() {}
};
struct Matrix {
    u128 x, y, z, w;
    Matrix();
};
struct Name { u128 lo, hi; };
struct Model { u8 pad[0x40]; u128 position; Vec direction; };
struct Entry { s32 value, index; };
struct Kind {
    struct Ops { void *pad[2]; s32 (*kind)(Kind *); } *ops;
};
struct Context { void *pad; Kind *state; };
struct Link;
struct Handler {
    struct Ops { u8 pad[0x40]; s32 (*update)(Handler *, Link *); } *ops;
};
struct Link { Handler *handler; u8 pad[8]; };
struct Target {
    u8 pad[0x30];
    u128 position;
    u8 pad40[12];
    u32 mode;
    bool valid() { return mode < 2; }
};
struct Handle { s32 value; };
struct Ref {
    const void *table;
    void *target;
};
struct Segment { u8 pad[0x20]; u128 position; };
struct Part { u8 data[0xB0]; };
struct Piece { u8 data[0x1E0]; };
struct Actor {
    u8 pad0[4];
    void *owner;
    u8 pad8[0xC];
    bool shown;
    u8 pad15[0x23];
    Model *model;
    u8 pad3C[4];
    u128 position, previous;
    s32 index;
    u8 pad64[0xC];
    Matrix transform;
    u8 padB0[0x710];
    bool linked;
    bool active;
    u8 pad7C2;
    bool hidden;
    u8 pad7C4[0x18];
    f32 angle;
    u8 pad7E0[4];
    s32 joint;
    u8 pad7E8[0x68];
    Matrix body;
    u8 pad890[0x14];
    s32 last;
    u8 pad8A8[0x38];
    s32 count;
    Segment **segments;
    void **objects;
    u8 pad8EC[4];
    Handle target;
    u8 pad8F4[0x1C];
    u8 component[0x100];
    Entry first[1];
    u8 padA18[4];
    s32 selected, slot;
    u8 padA24[0x44];
    Entry second[1];
    u8 padA70[4];
    s32 selected2, slot2;
    u8 padA7C[0x14];
    u8 tag[0x40];
    Link link;
    u8 padADC[0x304];
    Part parts[16];
    u8 slotA[0xB0], slotB[0xB0];
    u8 pad1A40[0xC0];
    Piece pieces[19];
    u8 tail[0x60];
    u8 effect[1];
};

extern "C" {
extern const Name D_006D4220, D_006D4240, D_006D4260, D_006D4280;
extern const u8 enemy_MonkeyRobot_VehicleFinder_vtable[], EntityVisitor_vtable[];
s32 Puppet_replaceTextureNumber(Model *, s32, s32);
/* matching device: typed pointers here; the matched definition uses other pointer types. */
Matrix *Puppet_getLocalMatrices(Model *);
/* matching device: typed pointers here; the matched definition uses other pointer types. */
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
f32 fastSin(f32);
f32 fastCos(f32);
s128 simd_Vector_make(f32, f32, f32, f32);
void Zenmai_preDraw(void *);
void enemy_MonkeyRobotCartridge_preDraw(void *);
void Puppet_onLocalMatricesChanged(Model *);
void LoosePart_preDraw(void *);
void NodeFilter_apply(void *);
void Puppet_onNodeMatricesChanged(Model *);
void Puppet_preDraw(Model *);
/* matching device: typed pointers here; the matched definition uses other pointer types. */
s32 Puppet_getMarkMatrix(Model *, s32, Matrix *);
/* matching device: returned by value here; the callee fills the hidden result pointer. */
Matrix Puppet_markMatrixByName(Model *, Name *);
void enemy_MonkeyRobotMagazine_preDraw(void *, const Matrix &);
/* matching device: the tag and the matrix are typed pointers here; the matched definition uses quadword pointers. */
void transmitters_add(s32, void *, const Matrix &);
/* matching device: the definition returns the same address as an int. */
Target *getPlayer();
/* matching device: typed pointers here; the matched definition uses other pointer types. */
s32 EntityHandle_isValid(Handle *);
/* matching device: the definition returns the same address as an int. */
Target *EntityHandle_get(Handle *);
/* matching device: typed pointers here; the matched definition uses other pointer types. */
void entities_forEach(Ref *);
/* matching device: the returned pointer is not used here. */
void EntityHandle_assign(Handle *, void *);
void *Model_getCollision(void *);
/* matching device: typed pointers here; the matched definition uses other pointer types. */
s32 ModelCollision_submit(void *, void *);
/* matching device: returned by value here; the definition takes the result pointer as its first argument. */
Matrix Puppet_getNodeMatrixByName(Model *, Name *);
/* matching device: the position is an unsigned quadword and the owner a pointer here; the matched definition uses s128 and s32. */
void collision_addSphere(s32, u128, f32, void *, s32);
/* matching device: the definition uses only the object; this caller also passes a position and a scale. */
void enemySound_keepAlive(void *, Vec4 *, f32);
}

static inline u128 withOne(u128 v)
{
    Words pair;
    /* matching device: replace W and preserve XYZ. */
    __asm__("ppacw %0,%1,%2" : "=r"(pair) : "r"(1.0f), "r"(v));
    return (u128)__builtin_mips5900_pcpyld((Pair)__builtin_mips5900_prot3w(pair), (Pair)v);
}

static inline u128 pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: pack adjacent scalar components in integer registers. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

static inline Matrix rotationX(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = pack(1.0f, 0.0f, 0.0f, 0.0f), y = simd_Vector_make(0.0f, c, s, 0.0f),
         z = simd_Vector_make(0.0f, -s, c, 0.0f), w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.x = x;
    m.y = y;
    m.z = z;
    m.w = w;
    return Matrix(m);
}

static inline s128 prot3w(s128 v) { return (s128)__builtin_mips5900_prot3w((Words)v); }
static inline s128 pcpyud(s128 a, s128 b) { return (s128)__builtin_mips5900_pcpyud((Pair)a, (Pair)b); }

static inline Matrix translation(u128 pos)
{
    Matrix m;
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)pos, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    s128 zero = 0;
    s128 z0 = pcpyud(zero, prot3w((s128)unit));
    s128 y = pcpyud(z0, zero);
    s128 x = prot3w(y);
    s128 z = prot3w(x);
    m.w = (u128)w;
    m.x = x;
    m.y = y;
    m.z = z;
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix m;
    Matrix_multiply(&m, &a, &b);
    return m;
}

static inline f32 dist2(u128 a, u128 b)
{
    Vec v = __builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)b);
    v = __builtin_mips5900_vmul(15, v, v, v);
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    v = __builtin_mips5900_vaddbc(15, v, v, 4, v);
    f32 x;
    /* matching device: extract the low word of the packed sum. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

/* matching device: form the byte offset before adding the table base. */
static inline s32 entryValue(const Entry *entries, s32 index)
{
    const u8 *base = (const u8 *)entries;
    return ((const Entry *)(base + ((u32)index << 3)))->value;
}

static inline bool near(bool all, u128 pos, const Actor *self, u128 b, u128 a, f32 limit)
{
    return all || dist2(pos, self->model->position) < limit || dist2(pos, b) < limit || dist2(pos, a) < limit;
}

/* Per-frame update of a segmented actor: poses the model, refreshes its parts, updates the segments near a target and places two effects. */
extern "C" s32 enemy_MonkeyRobot_preDraw(Actor *self, Context *ctx)
{
    /* matching device: one counter for the first two loops; the segment loop has its own. */
    s32 i;
    self->shown = self->hidden;
    if (!self->active)
        return 0;
    {
        s32 slot = self->slot;
        Puppet_replaceTextureNumber(self->model, slot, entryValue(self->first, self->selected));
    }
    Puppet_replaceTextureNumber(self->model, self->slot2, entryValue(self->second, self->selected2));
    Matrix *base = Puppet_getLocalMatrices(self->model);
    /* matching device: scale the joint index before adding the matrix base. */
    Matrix *joint = (Matrix *)(((u32)self->joint << 6) + (u32)base);
    *joint = self->body * rotationX(self->angle);
    Zenmai_preDraw(self->component);
    for (i = 0; i < 16; ++i)
        enemy_MonkeyRobotCartridge_preDraw(&self->parts[i]);
    Puppet_onLocalMatricesChanged(self->model);
    u128 here = withOne(self->model->position);
    self->previous = self->position;
    self->position = here;
    if (ctx->state->ops->kind(ctx->state) == 5) {
        for (i = 0; i < 19; ++i)
            LoosePart_preDraw(&self->pieces[i]);
        NodeFilter_apply(self->tail);
        Puppet_onNodeMatricesChanged(self->model);
    }
    Puppet_preDraw(self->model);
    Puppet_getMarkMatrix(self->model, self->index, &self->transform);
    Name name;
    name = D_006D4220;
    enemy_MonkeyRobotMagazine_preDraw(self->slotA, Puppet_markMatrixByName(self->model, &name));
    name = D_006D4240;
    enemy_MonkeyRobotMagazine_preDraw(self->slotB, Puppet_markMatrixByName(self->model, &name));
    if (!self->hidden) {
        if (self->linked)
            self->link.handler->ops->update(self->link.handler, &self->link);
        transmitters_add(2, self->tag, self->transform);
    }
    u128 a, b;
    a = b = getPlayer()->position;
    Vec4 pair[2];
    pair[0].q = pair[1].q = b;
    Handle *handle = &self->target;
    if (!EntityHandle_isValid(handle) || !EntityHandle_get(handle)->valid()) {
        Ref ref;
        ref.target = 0;
        ref.table = enemy_MonkeyRobot_VehicleFinder_vtable;
        entities_forEach(&ref);
        EntityHandle_assign(handle, ref.target);
        ref.table = EntityVisitor_vtable;
    }
    if (EntityHandle_isValid(handle) && EntityHandle_get(handle)->valid())
        a = EntityHandle_get(handle)->position;
    bool all = !self->active || ctx->state->ops->kind(ctx->state) == 8;
    f32 limit = 0.0f;
    if (self->count)
        limit = dist2(self->segments[0]->position, self->segments[self->last + 1]->position) * 1.1f;
    for (s32 i = 0; i < self->count; ++i) {
        u128 pos = self->segments[i]->position;
        if (near(all, pos, self, b, a, limit))
            ModelCollision_submit(Model_getCollision(self->objects[i]), self->owner);
    }
    {
        Matrix m;
        name = D_006D4260;
        m = Puppet_getNodeMatrixByName(self->model, &name) * translation(pack(0.0f, 15.0f, 0.0f, 1.0f));
        collision_addSphere(4, m.w, 18.0f, self->owner, 999);
        name = D_006D4280;
        m = Puppet_getNodeMatrixByName(self->model, &name) * translation(pack(0.0f, 0.0f, -3.0f, 1.0f));
        Vec dir = self->model->direction;
        dir = __builtin_mips5900_vmulf(15, dir, 5.0f, dir);
        u128 end = m.w;
        end = (u128)__builtin_mips5900_vsub(15, (Vec)end, dir, (Vec)end);
        collision_addSphere(4, end, 12.0f, self->owner, 184);
    }
    Vec4 saved;
    saved.q = self->model->position;
    enemySound_keepAlive(self->effect, &saved, 1.0f);
    return 0;
}
