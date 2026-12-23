#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* matching device: compare four packed words and pack the comparison mask into the low 64 bits. */
static inline s32 equalHalf(s128 a, s128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    s32 result;
    u64 n = ~bits;
    /* matching device: reduce the packed comparison to a single flag. */
    __asm__("sltiu %0,%1,1" : "=r"(result) : "r"(n));
    return result;
}

union NameBlock { s128 half[2]; char text[32]; };
struct Name {
    s128 lo, hi;
    /* matching device: store through the union so later loads stay behind the copy. */
    void put(const Name &o)
    {
        ((NameBlock *)this)->half[0] = o.lo;
        ((NameBlock *)this)->half[1] = o.hi;
    }
};

/* matching device: compare both halves by value, stopping after the low one. */
static inline bool truth(bool value) { return value; }
#define SAME(a, b) truth(equalHalf((a).lo, (b).lo) && equalHalf((a).hi, (b).hi))
/* matching device: build a record in place inside the local buffer. */
inline void *operator new(unsigned int, void *p) { return p; }
struct Item {
    u8 pad[0xA0], field[0x30];
};

extern "C" {
void Octaword_fromText(Name *, const char *);
s32 atoi(const char *);
f32 atoff(const char *);
s32 strcmp(const char *, const char *);
void func_0017D1F0(Item *, void *, const char *, s32, void *);
void func_0017DA00(Item *, s32);
void func_0017DA10(Item *, f32);
void func_00239624(void *);
}

/* matching device: -mvu0-use-vf1-vf31 (folder flags) enables the VU0 vector arithmetic. */
typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: constant homogeneous vector. */
register Vec unit asm("vf0");
struct Matrix;
extern "C" void func_00441F40(Matrix *);
struct Matrix {
    Vec x, y, z, pos;
    Matrix &operator=(const Matrix &o)
    {
        Vec a = o.x, b = o.y, c = o.z, d = o.pos;
        x = a;
        y = b;
        z = c;
        pos = d;
        return *this;
    }
};
struct Model { u8 pad[64]; Vec pos, forward; };

struct Handle {
    s16 index, id;
};

/* Command and effect state inferred from the loads and calls. */
struct State {
    u8 pad0[16], part[4];
    void *owner;
    u8 pad18[72 - 24];
    Model *model;
    u8 pad4C[1296 - 76], turn[144];
    u8 pad5A0[8];
    s32 phase;
    u8 action[1748 - 1452];
    f32 initial, remaining;
    s32 frames;
    u8 pad6E0[8];
    void *target;
    u8 secondary[1992 - 1772];
    s32 count;
    u8 pad7CC[20];
    f32 value, height;
    u8 pad7E8[8];
    f32 angle;
    u8 pad7F4[2288 - 2036];
    s32 mode;
    u8 pad8F4[44];
    Item items[2];
    u8 padAC0[32], source[16], receiver[6384 - 2800];
    u8 effectA[176], effectB[272];
    u8 tail[4];
};
struct Owner { void *table; State *state; };

struct Record;
extern "C" {
extern const Name D_006D3E40, D_006D3E60, D_006D3E80, D_006D3EA0, D_006D3EC0, D_006D3EE0;
extern const Name D_006D3F00, D_006D3F20, D_006D3F40, D_006D3F60, D_006D3F80, D_006D3FA0;
extern const Name D_006D3FC0, D_006D3FF0, D_006D4010, D_007341D0, D_007341F0, D_007347A0;
extern const char D_006D4030[], D_006D4038[], D_006D4040[], D_006D4048[], D_006D4058[];
extern const char D_006D4070[], D_006D4080[], D_006D4088[], D_006D4090[], D_006D4098[];
extern const s128 D_006D3FE0;
extern s64 D_006A2F28;
extern u8 D_006AC578[];
extern s8 D_00734920;
extern void *D_00734928;
s128 func_001A8C78(void *);
Matrix func_00277E6C(Model *, const Name &);
void *StoneEntity_006AEA10_create(const Name &, const char *, s128, s128, void *);
s128 func_00359D08();
/* matching device: arguments typed as passed by this caller; the definition uses other types. */
void func_001A8BC4(void *, Vec *, Vec *);
/* matching device: arguments typed as passed by this caller; the definition uses other types. */
void func_00276F68(Model *, const Name &, s32, s32);
void func_001AC620(void *);
void func_001AC6F8(void *);
s32 func_001A73CC(const Name &, s128, f32);
Matrix *func_00275FF8(Model *);
/* matching device: arguments typed as passed by this caller; the definition uses other types. */
void func_0016563C(Handle *, const Name &, const Matrix *);
void func_0017F618(void *, s32, u8, f32, f32);
s32 func_0018B5E8(void *, s32);
f32 func_00276580(Model *);
/* matching device: arguments typed as passed by this caller; the definition uses other types. */
s32 func_00188A48(void *, void *, void *, s32, Record *);
void func_0020C0F8(f32, f32, f32, f32);
/* matching device: arguments typed as passed by this caller; the definition uses other types. */
s32 func_0036252C(const Name &, s128, s32, s32, s32, s32, s32, f32);
void func_003627D4(s32, s32);
void func_001AD008(void *);
}

static inline Vec right()
{
    Vec v;
    v = __builtin_mips5900_vsub(14, unit, unit, v);
    v = __builtin_mips5900_vaddbc(1, unit, unit, 8, v);
    return v;
}

static inline Vec up()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    v = __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
    return v;
}

static inline Vec minus(Vec v)
{
    Vec zero = __builtin_mips5900_vsub(15, unit, unit, unit);
    return __builtin_mips5900_vsub(15, zero, v, zero);
}

static inline Vec rotate(const Matrix &m, Vec v)
{
    Vec t, out;
    t = __builtin_mips5900_vmulbc(15, m.x, v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.y, v, 2, t);
    return __builtin_mips5900_vmaddbc(15, t, m.z, v, 4, out);
}

static inline Vec squared(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline Vec normal(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline f32 length(Vec v)
{
    f32 x;
    /* matching device: extract the low lane of the vector sum. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(squared(v)));
    return __builtin_sqrtf(x);
}

static inline s128 useHeight(Vec v, s128 ref)
{
    Words rotated = __builtin_mips5900_prot3w((Words)ref);
    f32 y;
    Words xy;
    /* matching device: replace Y while retaining the other three lanes. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(rotated));
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    return (s128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((Pair)v, (Pair)v), (Pair)xy);
}

static inline Vec add(Vec a, Vec b)
{
    Vec out;
    return __builtin_mips5900_vadd(15, a, b, out);
}
static inline Vec sub(Vec a, Vec b)
{
    Vec out;
    return __builtin_mips5900_vsub(15, a, b, out);
}
static inline Vec scale(Vec v, f32 k)
{
    Vec out;
    return __builtin_mips5900_vmulf(15, v, k, out);
}
static inline s64 nextSerial() { return D_006A2F28++; }

struct Record {
    s128 direction, point;
    f32 power;
    u8 pad[12];
    s128 key;
    s64 serial;
    Record(s128 d, s128 p, f32 w, s128 k)
    {
        direction = d;
        point = p;
        power = w;
        key = k;
        serial = nextSerial();
    }
};

extern "C" void func_001A90D4(Owner *self, s32, s32 count, const char **args)
{
    Name key, first;
    Matrix m, temp;
    Name other;
    Handle effect;
    Name start, stop;
    u8 recordData[80] __attribute__((aligned(16)));
    Vec left, rightSide;

    Octaword_fromText(&key, args[0]);
    first = D_006D3E40;
    if (SAME(key, first)) {
        s32 index = atoi(args[1]);
        if (!strcmp(args[2], D_006D4030)) {
            func_0017D1F0(&self->state->items[index], self->state->model, args[3], atoi(args[4]), 0);
        } else if (!strcmp(args[2], D_006D4038)) {
            func_0017DA00(&self->state->items[index], 1);
            func_0017DA10(&self->state->items[index], atoff(args[3]));
            func_00239624(self->state->items[index].field);
        }
        return;
    }
    first = D_006D3E60;
    if (SAME(key, first)) {
        if (!strcmp(args[1], D_006D4040)) {
            func_00441F40(&m);
            s128 end = func_001A8C78(self->state->part);
            f32 reach = length(sub(self->state->model->pos, (Vec)end));
            f32 distance = reach;
            if (reach > 10.0f)
                distance = reach - 10.0f;
            bool local = args[2][0] == 'v';
            new (&temp) Matrix(func_00277E6C(self->state->model, D_007341D0));
            m = temp;
            Vec origin = m.pos;
            Vec pos = origin;
            Vec step, dir;
            if (local)
                step = rotate(m, right());
            else
                step = self->state->model->forward;
            /* matching device: explicit vector copy keeps a second direction register. */
            dir = __builtin_mips5900_vmove(15, step, dir);
            if (local) {
                Vec offset = scale(dir, distance);
                origin = add(pos, scale(rotate(m, right()), 10.0f));
                end = (s128)(Words)add(origin, offset);
            } else {
                step = __builtin_mips5900_vmulf(15, step, distance, step);
                /* matching device: keep the unscaled direction live across the scale. */
                asm("" : "+r"(distance) : "j"(dir));
                end = useHeight(add(pos, step), end);
            }
            other.put(D_006D3E80);
            StoneEntity_006AEA10_create(other, D_006D4058, (s128)origin, end, self->state->owner);

            new (&temp) Matrix(func_00277E6C(self->state->model, D_007341F0));
            Vec dir2;
            m.x = temp.x;
            m.y = temp.y;
            m.z = temp.z;
            s128 place = *(s128 *)&temp.pos;
            *(s128 *)&m.pos = place;
            origin = (Vec)place;
            if (local)
                step = rotate(m, minus(right()));
            else
                step = self->state->model->forward;
            dir2 = step;
            pos = (Vec)place;
            step = __builtin_mips5900_vmulf(15, step, distance, step);
            end = useHeight(add(pos, step), end);
            if (local) {
                Vec offset = scale(dir2, distance);
                origin = add(pos, scale(rotate(m, minus(right())), 10.0f));
                end = (s128)(Words)add(origin, offset);
            } else {
                step = scale(dir2, distance);
                end = useHeight(add(pos, step), end);
            }
            other.put(D_006D3EA0);
            StoneEntity_006AEA10_create(other, D_006D4058, (s128)origin, end, self->state->owner);
            return;
        } else if (!strcmp(args[1], D_006D4048)) {
            func_00441F40(&temp);
            {
                Matrix *out = &m;
                other.put(D_006D3EC0);
                new (out) Matrix(func_00277E6C(self->state->model, other));
            }
            temp.x = m.x;
            temp.y = m.y;
            temp.z = m.z;
            *(s128 *)&temp.pos = *(s128 *)&m.pos;
            Vec axis = minus(up());
            Vec offset = scale(rotate(temp, axis), 20.0f);
            /* matching device: keep the axis live across the scale. */
            asm("" : "+j"(offset) : "j"(axis));
            left = add(offset, scale(normal((Vec)func_00359D08()), 10.0f));
            {
                Vec *out = &left;
                func_001A8BC4(self->state->part, &temp.pos, out);
            }
            /* matching device: copy the high half first to keep the store order. */
            other.hi = D_006D3EE0.hi;
            other.lo = D_006D3EE0.lo;
            new (&m) Matrix(func_00277E6C(self->state->model, other));
            temp.x = m.x;
            temp.y = m.y;
            temp.z = m.z;
            *(s128 *)&temp.pos = *(s128 *)&m.pos;
            offset = scale(rotate(temp, up()), 20.0f);
            rightSide = add(offset, scale(normal((Vec)func_00359D08()), 10.0f));
            {
                Vec *out = &rightSide;
                func_001A8BC4(self->state->part, &temp.pos, out);
            }
            if (--self->state->count <= 0)
                func_00276F68(self->state->model, D_007347A0, 0, 0);
            return;
        } else if (!strcmp(args[1], D_006D4070)) {
            if (!strcmp(args[2], D_006D4080)) {
                func_001AC620(self->state->effectA);
                func_001AC620(self->state->effectB);
            } else if (!strcmp(args[2], D_006D4088)) {
                s128 origin = (s128)self->state->model->pos;
                other.put(D_006D3F00);
                func_001A73CC(other, origin, 1.0f);
                func_001AC6F8(self->state->effectA);
                func_001AC6F8(self->state->effectB);
            }
            return;
        }
    }
    other = D_006D3F20;
    if (SAME(key, other)) {
        f32 value = atoff(args[1]);
        if (self->state->value == 0.0f) {
            if (value > 0.0f) {
                first.put(D_006D3F40);
                start = first;
                func_0016563C(&effect, start, func_00275FF8(self->state->model));
                s128 origin = (s128)self->state->model->pos;
                first.put(D_006D3F60);
                func_001A73CC(first, origin, 1.0f);
            }
        } else if (value == 0.0f) {
            first.put(D_006D3F80);
            stop = first;
            func_0016563C(&effect, stop, func_00275FF8(self->state->model));
        }
        f32 &rate = self->state->value;
        rate = value < 0.0f ? -0.000001f : 0.000001f;
        return;
    }
    other = D_006D3FA0;
    if (SAME(key, other)) {
        if (!strcmp(args[1], D_006D4090)) {
            bool high = count >= 3 && args[2][0] == 'h';
            func_0017F618(self->state->turn, 0, 1, 0.0f, high ? -5.7585392f : -3.14159274f);
            State *s = self->state;
            s->phase = 0;
            func_0018B5E8(s->action, 3);
            if (!high)
                self->state->angle = 0.785398185f;
        } else if (!strcmp(args[1], D_006D4098)) {
            State *s = self->state;
            s->phase = 0;
            func_0018B5E8(s->action, 2);
            State *t = self->state;
            t->height = func_00276580(t->model);
            self->state->angle = 0.0f;
        }
        return;
    }
    other = D_006D3FC0;
    if (SAME(key, other)) {
        Record &record = *new (recordData) Record(0, 0, 0.0f, D_006D3FE0);
        State *s = self->state;
        void *source = s->source;
        func_00188A48(s->receiver, source, s->owner, 0, &record);
        func_0020C0F8(1.0f, 10.0f, 1.0f, 0.0f);
        s128 origin = (s128)self->state->model->pos;
        first.put(D_006D3FF0);
        s32 id = func_0036252C(first, origin, 64, 64, 0, 0, 0, 1.0f);
        func_003627D4(id, 3072);
        return;
    }
    other = D_006D4010;
    if (SAME(key, other)) {
        if (!self->state->mode) {
            func_00276F68(self->state->model, D_007347A0, 0, 0);
        } else {
            if (!D_00734920) {
                D_00734928 = D_006AC578;
                /* matching device: volatile keeps the flag store after the table store. */
                *(volatile s8 *)&D_00734920 = 1;
            }
            State *s = self->state;
            s->remaining = 0.199999988f;
            s->initial = 0.199999988f;
            s->target = &D_00734928;
            s->frames = 15;
            func_0018B5E8(s->secondary, 3);
            func_001AD008(self->state->tail);
        }
    }
}
