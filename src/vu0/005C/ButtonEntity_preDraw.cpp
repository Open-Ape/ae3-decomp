/* matching device: -mvu0-use-vf1-vf31 for the distance and matrix calculations. */
#include "game/entity/ButtonEntity.h"
#include "name_compare.h"
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: homogeneous origin. */
register Vec unit asm("vf0");
struct Matrix { union { s128 row[4]; Vec v[4]; }; };

struct Name { u128 lo, hi; };
struct Model { u8 pad[0x30]; u8 active; };
extern const char D_00716BD0[], D_00716BE0[];
extern s32 D_0064991C;
extern s8 D_0072C6C8;
extern u8 D_0072C6E0[];
extern "C" {
void ButtonEntity_takeSensorMessages(ButtonEntity *);
void Octaword_fromText(Name *, const char *);
s32 MessagePipe_take(void *, Name *);
Matrix *EntityTransform_makeMatrix(void *);
Matrix *PathMotion_getMatrix(void *);
Entity *entities_findByName(const Name *);
/* matching device: the argument is a name record here; the definition takes its characters. */
Words quadword_fromText(Name *);
s32 Model_setMatrix(void *, Matrix *);
Words getPlayerPosition();
void drawDebugLine(Words, Words, Words);
void collision_addSphere(s32, Vec, f32, ButtonEntity *, s32);
void *Model_getCollision(void *);
s32 ModelCollision_submit(void *, ButtonEntity *);
void *Model_getShapes(void *);
s32 SensorSet_submit(void *, ButtonEntity *, s32, s32);
s32 isDebugDisplayOn();
void SensorSet_draw(void *, s32);
void DbgDraw_construct(void *);
void DbgDraw_setDepthWrite(void *, s32);
void DbgDraw_setDepthTest(void *, s32);
void DbgDraw_addBox(void *, Matrix *, Words, s32);
void Matrix_construct(Matrix *);
/* matching device: declared without its result, which is unused here. */
void Matrix_multiply(Matrix *, Matrix *, Matrix *);
Vec simd_Vector_make(f32, f32, f32, f32);

static inline void scale(Matrix &copy, Matrix &m, Vec s)
{
    Vec x = __builtin_mips5900_vsub(14, s, s, s);
    Vec y = __builtin_mips5900_vsub(13, s, s, s);
    Vec z = __builtin_mips5900_vsub(11, s, s, s);
    Vec w = unit;
    m.v[0] = x;
    m.v[1] = y;
    m.v[2] = z;
    m.v[3] = w;
    copy.v[0] = m.v[0];
    copy.v[1] = m.v[1];
    copy.v[2] = m.v[2];
    copy.v[3] = m.v[3];
}

/* matching device: the two half packs are asm ppacw so they keep their order. */
static inline Words MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

static inline Vec originRows(const Matrix &m, Vec self)
{
    /* matching device: hold the four rows in the registers used by the original. */
    register Vec x asm("vf6") = m.v[0];
    register Vec y asm("vf3") = m.v[1];
    register Vec z asm("vf4") = m.v[2];
    register Vec w asm("vf5") = m.v[3];
    Vec t, u;
    t = __builtin_mips5900_vmulbc(15, x, self, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, y, self, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, z, self, 4, t);
    u = __builtin_mips5900_vmaddbc(15, t, w, self, 8, t);
    return u;
}
static inline Vec origin(Matrix &m)
{
    Vec a = __builtin_mips5900_vmulbc(15, m.v[0], unit, 1, m.v[0]);
    a = __builtin_mips5900_vmaddbc(15, a, m.v[1], unit, 2, m.v[1]);
    a = __builtin_mips5900_vmaddbc(15, a, m.v[2], unit, 4, m.v[2]);
    return __builtin_mips5900_vmaddbc(15, a, m.v[3], unit, 8, m.v[3]);
}

static inline bool named(ButtonEntity *self, const Name &b)
{
    bool result = false;
    if (sameName(self->name.lo, b.lo)) result = sameName(self->name.hi, b.hi);
    return result;
}
static inline bool keyless(ButtonEntity *self)
{
    bool result = false;
    if (emptyName(self->settings.parent.lo)) result = emptyName(self->settings.parent.hi);
    return result;
}
static inline bool blocked(ButtonEntity *self)
{
    if (self->settings.once == 1 && self->settings.on == 1) return true;
    return false;
}
static inline bool otherName(ButtonEntity *self, const Name &b) { return !named(self, b); }
static inline f32 xcoord(Words v)
{
    f32 x;
    /* matching device: extract the low word of the packed position. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
static inline bool leftOf(Words a, Words b)
{
    f32 y = xcoord(b);
    f32 x = xcoord(a);
    if (y > x) return true;
    return false;
}
void ButtonEntity_preDraw(ButtonEntity *self)
{
    Name unused, name;
    Matrix m, from, zero, scratch;
    self->touched = self->hit = 0;
    self->trigger.on = self->trigger.next;
    if (!self->hidden) ButtonEntity_takeSensorMessages(self);
    Octaword_fromText(&name, D_00716BD0);
    if (MessagePipe_take(self->messages, &name))
        self->hidden = 1;
    if (self->enabled && !self->hidden) {
        Octaword_fromText(&name, D_00716BE0);
        if (named(self, name)) {
            Words target = getPlayerPosition();
            if (leftOf((Words)self->transform.position.quad, target) && !blocked(self)) {
                Vec offset = (Vec)MakeVec4(10,0,0,0);
                collision_addSphere(4, (Vec)__builtin_mips5900_vadd(15,self->position,offset,self->position), 4, self, 0);
            }
        } else {
            s32 alarm = 0;
            if (!blocked(self)) {
                if (!self->settings.playerOnly)
                    alarm = 1;
                else {
                    if (!self->trigger.on) {
                        if (D_0064991C == 5) alarm = 1;
                    } else
                        alarm = 0;
                }
            }
            if (alarm) {
                f32 height = 0;
                if (self->settings.lever) height = 7;
                Vec offset = (Vec)MakeVec4(0, height, 0, 0);
                collision_addSphere(4, (Vec)__builtin_mips5900_vadd(15,self->position,offset,self->position), 10, self, 0);
            }
        }
    }
    if (!self->motion) {
        Matrix_construct(&m);
        const Name *key = (const Name *)&self->settings.parent;
        if (keyless(self)) {
            Matrix *other = EntityTransform_makeMatrix(&self->local);
            Matrix_multiply(&m, EntityTransform_makeMatrix(&self->transform), other);
        } else {
            Entity *entry = entities_findByName(key);
            if (entry) {
                Matrix_construct(&from);
                /* matching device: the result goes through a word and only its low byte is tested. */
                s32 found = entry->getMatrix((u128)quadword_fromText((Name *)&self->settings.parentPoint), &from);
                if ((u8)found)
                    Matrix_multiply(&m, &from, EntityTransform_makeMatrix(&self->local));
                else {
                    Matrix_construct(&scratch);
                    scale(zero, scratch, simd_Vector_make(0, 0, 0, 0));
                    m.v[0] = zero.v[0];
                    m.v[1] = zero.v[1];
                    m.v[2] = zero.v[2];
                    m.v[3] = zero.v[3];
                }
            }
        }
        Model_setMatrix(self->model, &m);
        if (self->secondModel) Model_setMatrix(self->secondModel, &m);
        if (self->thirdModel) Model_setMatrix(self->thirdModel, &m);
        Words pos = (Words)originRows(m, unit);
        Words color = MakeVec4(1, 0, 0, 1);
        self->position = (Vec)pos;
        drawDebugLine(getPlayerPosition(), pos, color);
    } else {
        Matrix_construct(&scratch);
        Matrix *other = EntityTransform_makeMatrix(&self->local);
        Matrix_multiply(&scratch, PathMotion_getMatrix(self->motion), other);
        Model_setMatrix(self->model, &scratch);
        if (self->secondModel) Model_setMatrix(self->secondModel, &scratch);
        self->position = origin(scratch);
    }
    if (!self->hidden) ((Model *)self->model)->active = self->f450 != 1;
    else ((Model *)self->model)->active = 0;
    if (self->secondModel) {
        if (!self->hidden) ((Model *)self->secondModel)->active = self->f450 != 1;
        else ((Model *)self->secondModel)->active = 0;
    }
    if (!self->f450 && !self->hidden) {
        Octaword_fromText(&name, D_00716BE0);
        if (otherName(self, name)) {
            ModelCollision_submit(Model_getCollision(self->model), self);
            if (self->enabled)
                SensorSet_submit(Model_getShapes(self->model), self, -1, 0);
        }
        if (self->settings.lever) {
            if (self->secondModel) ModelCollision_submit(Model_getCollision(self->secondModel), self);
            if (self->thirdModel) {
                ModelCollision_submit(Model_getCollision(self->thirdModel), self);
                SensorSet_submit(Model_getShapes(self->thirdModel), self, -1, 0);
            }
        }
        if (self->secondModel) {
            ModelCollision_submit(Model_getCollision(self->secondModel), self);
            if (!blocked(self)) {
                if (self->enabled) SensorSet_submit(Model_getShapes(self->secondModel), self, -1, 0);
                if (isDebugDisplayOn() && self->enabled) SensorSet_draw(Model_getShapes(self->secondModel), -1);
            }
        }
    }
    if (isDebugDisplayOn()) {
        if (!D_0072C6C8) {
            DbgDraw_construct(D_0072C6E0);
            D_0072C6C8 = 1;
        }
        u8 *log = D_0072C6E0;
        DbgDraw_setDepthWrite(log, 1);
        DbgDraw_setDepthTest(log, 1);
        Words color = self->trigger.on ? MakeVec4(1,0,0,1) : MakeVec4(0,0,1,1);
        DbgDraw_addBox(log, EntityTransform_makeMatrix(&self->transform), color, 0);
    }
}
}
