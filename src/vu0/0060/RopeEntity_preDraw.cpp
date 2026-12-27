/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector arithmetic. */
#include "game/entity/RopeEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant W unit vector. */
register Vec unit asm("vf0");

typedef simd::Octaword Name;
struct Matrix { u128 x, y, z, w; };
struct Entry { u128 pos, dir, scale; Matrix matrix; };

static inline bool same(const Name &a, const Name &b)
{
    return sameName(a.lo, b.lo) && sameName(a.hi, b.hi);
}

struct Model { u8 pad[0x30]; u8 active; };
struct RopeEntitySegment {
    u8 pad[0x2C];
    RopeEntity *owner;
    u128 pos;
    u8 pad40[0xE0];
    RopeEntitySegment *next;
    s32 index;
};
struct RopeEntityPoint { u8 pad[0x10]; u128 pos; };

extern "C" {
extern const char D_0071C218[], D_0071C220[], D_0071C248[];
extern Name D_0071C300, D_0071C320, D_0071C340, D_0071C370;
extern u128 D_0071C360; /* "iRope" */
void _ZSt20__throw_out_of_rangePKc(const char *);
}

/* The parts of the compiler's std::vector that are inlined here. */
template <class T>
struct Iterator {
    T *current;
    explicit Iterator(T *const &p) : current(p) {}
    T *const &base() const { return current; }
    T &operator*() const { return *current; }
    Iterator operator+(const int &n) const { return Iterator(current + n); }
};

template <class T>
inline int operator-(const Iterator<T> &a, const Iterator<T> &b) { return a.base() - b.base(); }

template <class T>
struct Vector {
    T *first, *last, *limit;

    Iterator<T> begin() { return Iterator<T>(first); }
    Iterator<T> end() { return Iterator<T>(last); }
    u32 size() { return u32(end() - begin()); }
    T &operator[](u32 n) { return *(begin() + n); }
    void check(u32 n)
    {
        if (n >= size())
            _ZSt20__throw_out_of_rangePKc(D_0071C218);
    }
    T &at(u32 n)
    {
        check(n);
        return (*this)[n];
    }
};

/* matching device: these prototypes use the local types; some differ from the matched definitions: 0037AC30 (unused
   result), 00384CB4 (pointer second argument), 00359E74 and 00468E24 (128-bit integer instead of vector types). */
extern "C" {
void *trapRender_get();
void TrapRender_add(void *, RopeEntity *);
u128 VectorMap_get(void *, const Name &);
s32 MessagePipe_take(void *, const Name &);
Entity *getPlayer();
void PlayerGrip_addTarget(s32, RopeEntity *);
void messagePipe_sendNameToEntity(Name *, Name *, Name *);
void EntityStateMachine_preDraw(void *);
f32 Vector_dot(u128, u128);
void collision_addSphere(s32, u128, f32, RopeEntity *, s32);
void Matrix_construct(Matrix *);
void EntityStateMachine_getStateName(Name *, void *);
void Octaword_fromText(Name *, const char *);
void RopeEntity_makeLineMatrix(Matrix *, RopeEntity *);
u128 multiplyMatrixVector(Matrix *, u128);
u128 simd_withW(u128, f32);
Matrix *Matrix_fromQuaternion(Matrix *, u128);
void Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
void Model_setMatrix(Model *, Matrix *);
void EntityTransform_drawBox(Entry *, u128, s32);
u128 simd_Vector_make(f32, f32, f32, f32);
f32 RopeEntitySegment_getLength(RopeEntitySegment *);
u128 simd_normalize(u128);
void collision_addBox(s32, u128, const Matrix &, u128, RopeEntity *, s32);
}

static inline bool silent(RopeEntity *self, u128 lo)
{
    return emptyName(lo) && emptyName(self->settings.target.hi);
}

static inline u128 pack(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy = m2c_ee_ppacw_bits(y, x);
    u128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline u128 point(u128 v)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(1.0f, v)), v);
}

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, v);
    return d;
}

/* The quaternion that turns one unit direction into another, given their dot product. */
static inline u128 arc(Vec a, Vec b, f32 dot)
{
    f32 s = dot + 1.0f;
    s = __builtin_sqrtf(s + s);
    Vec axis = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    axis = __builtin_mips5900_vmulf(15, axis, 1.0f / s, axis);
    return simd_withW((u128)axis, s * 0.5f);
}

static inline void rotation(Matrix &out, Matrix &m, u128 q)
{
    Matrix_construct(&m);
    out = *Matrix_fromQuaternion(&m, q);
}

static inline void translation(Matrix &out, Matrix &copy, Matrix &m, u128 p)
{
    Matrix_construct(&m);
    u128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((u128)unit));
    u128 y = m2c_ee_pcpyud(w, 0);
    u128 x = m2c_ee_prot3w(y);
    u128 z = m2c_ee_prot3w(x);
    Vec t;
    t = __builtin_mips5900_vmove(7, (Vec)p, t);
    t = __builtin_mips5900_vmove(8, unit, t);
    m.y = y;
    *(Vec *)&m.w = t;
    m.x = x;
    m.z = z;
    copy.x = x;
    copy.y = y;
    copy.z = z;
    *(Vec *)&copy.w = t;
    out.x = x;
    out.y = y;
    out.z = z;
    *(Vec *)&out.w = t;
}

static inline void scaling(Matrix &out, Matrix &m, u128 s)
{
    Matrix_construct(&m);
    Vec v = (Vec)s;
    Vec x = __builtin_mips5900_vsub(14, v, v, v);
    Vec y = __builtin_mips5900_vsub(13, v, v, v);
    Vec z = __builtin_mips5900_vsub(11, v, v, v);
    *(Vec *)&out.w = unit;
    *(Vec *)&m.w = unit;
    *(Vec *)&m.x = x;
    *(Vec *)&m.z = z;
    *(Vec *)&out.x = x;
    *(Vec *)&out.z = z;
    *(Vec *)&m.y = y;
    *(Vec *)&out.y = y;
}

static inline u128 world(Matrix &m, RopeEntitySegment *segment)
{
    RopeEntity_makeLineMatrix(&m, segment->owner);
    return multiplyMatrixVector(&m, simd_withW(segment->pos, 1.0f));
}

extern "C" void RopeEntity_preDraw(RopeEntity *self)
{
    Name names[4];
    Matrix placed, base, final, turn, scaled, temp;
    TrapRender_add(trapRender_get(), self);
    if (!self->trigger.fixed)
        self->trigger.on = self->trigger.next;
    (Entry &)self->posture.last = (Entry &)self->posture.next;
    names[0].lo = D_0071C300.lo;
    names[0].hi = D_0071C300.hi;
    ((Entry &)self->start).pos = VectorMap_get(self->vectorMap, names[0]);
    names[0] = D_0071C320;
    ((Entry &)self->end).pos = VectorMap_get(self->vectorMap, names[0]);
    if (!self->kicked) {
        names[0] = D_0071C340;
        if (MessagePipe_take(self->messages, names[0]))
            self->kicked = true;
    }
    if (!self->started) {
        Entity *source = getPlayer();
        s32 handle = 0;
        if (source)
            handle = (s32)source->query(D_0071C360);
        PlayerGrip_addTarget(handle, self);
        u128 sound = self->settings.target.lo;
        if (!silent(self, sound)) {
            u128 nameLo = self->name.lo;
            u128 lo = D_0071C370.lo;
            u128 hi = D_0071C370.hi;
            u128 nameHi = self->name.hi;
            u128 soundHi = self->settings.target.hi;
            names[0].lo = nameLo;
            names[0].hi = nameHi;
            names[1].lo = lo;
            names[1].hi = hi;
            names[3].lo = sound;
            names[3].hi = soundHi;
            messagePipe_sendNameToEntity(&names[3], &names[1], &names[0]);
        }
        self->started = true;
    }
    for (u32 i = 0; i < ((Vector<RopeEntitySegment *> &)self->segments).size() - 1; ++i) {
        RopeEntitySegment *segment = ((Vector<RopeEntitySegment *> &)self->segments).at(i);
        RopeEntity *shown = segment->owner;
        if (shown->playerNear) {
            u128 size = simd_Vector_make(3.0f, 3.0f, RopeEntitySegment_getLength(segment), 0);
            u128 b = world(base, segment->next);
            u128 a = world(base, segment);
            Vec d = __builtin_mips5900_vsub(15, (Vec)b, (Vec)a, (Vec)b);
            u128 up = simd_Vector_make(0, 0, 1.0f, 0);
            u128 heading = simd_normalize((u128)d);
            f32 dot = Vector_dot(up, heading);
            rotation(placed, base, arc((Vec)up, (Vec)heading, dot));
            u128 p = world(base, segment);
            u128 q = world(base, segment->next);
            Vec sum = __builtin_mips5900_vadd(15, (Vec)p, (Vec)q, (Vec)p);
            collision_addBox(1, (u128)__builtin_mips5900_vmulf(15, sum, 0.5f, sum), placed, size, shown,
                          segment->index + 100);
        }
    }
    EntityStateMachine_preDraw(self->states);
    self->playerNear = false;
    Vec a = (Vec)((Entry &)self->start).pos;
    Vec b = (Vec)((Entry &)self->end).pos;
    u128 total = point((u128)__builtin_mips5900_vadd(15, a, b, a));
    u128 middle = (u128)__builtin_mips5900_vmulf(15, (Vec)total, 0.5f, (Vec)total);
    Vec d = __builtin_mips5900_vsub(15, a, b, a);
    f32 half = __builtin_sqrtf(Vector_dot((u128)d, (u128)d)) * 0.5f;
    collision_addSphere(1, middle, half * 1.1f, self, 0x78);
    self->playerAround = false;
    collision_addSphere(1, middle, half * 5.0f, self, 0x8C);
    if (self->model) {
        self->model->active = !self->modelHidden;
        u128 scale = pack(0.8f, 0.8f, 0.8f, 0.0f);
        u32 count = ((Vector<RopeEntityPoint *> &)self->points).size();
        Matrix_construct(&base);
        void *state = self->states;
        s32 free = 0;
        if ((EntityStateMachine_getStateName(&names[3], state), Octaword_fromText(&names[2], D_0071C248), same(names[3], names[2])) ||
            (EntityStateMachine_getStateName(&names[1], state), Octaword_fromText(&names[0], D_0071C220), same(names[1], names[0])))
            /* matching device: hide the value so that the test of the low bit stays. */
            asm("" : "=r"(free) : "0"(1));
        u128 to, from;
        s32 bit = free;
        bit &= 1;
        if (bit) {
            to = point(((Vector<RopeEntityPoint *> &)self->points).at(count - 1)->pos);
            from = point(((Vector<RopeEntityPoint *> &)self->points).at(count - 2)->pos);
            translation(base, placed, final, from);
        } else {
            to = ((Entry &)self->end).pos;
            RopeEntitySegment *segment = ((Vector<RopeEntitySegment *> &)self->segments).at(count - 2);
            RopeEntity_makeLineMatrix(&final, segment->owner);
            from = multiplyMatrixVector(&final, point(segment->pos));
            translation(base, final, placed, ((Entry &)self->end).pos);
        }
        Vec direction = __builtin_mips5900_vsub(15, (Vec)to, (Vec)from, (Vec)to);
        u128 up = pack(0.0f, 0.0f, 1.0f, 0.0f);
        Vec ahead = normalized(direction);
        u128 heading = (u128)ahead;
        f32 dot = Vector_dot(up, heading);
        rotation(turn, scaled, arc((Vec)up, (Vec)heading, dot));
        Matrix_construct(&placed);
        Matrix_multiply(&placed, &base, &turn);
        scaling(scaled, temp, scale);
        Matrix_construct(&final);
        Matrix_multiply(&final, &placed, &scaled);
        Model_setMatrix(self->model, &final);
    }
    EntityTransform_drawBox((Entry *)&self->start, pack(1.0f, 0.0f, 0.0f, 1.0f), 0);
    EntityTransform_drawBox((Entry *)&self->end, simd_Vector_make(0, 0, 1.0f, 1.0f), 0);
}
