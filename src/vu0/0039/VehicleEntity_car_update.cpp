#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 schedules the matrix and vector operations. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the homogeneous coordinate. */
register Vec vz asm("vf0");
static inline s128 bits(Vec v) { return (s128)v; }
static inline Vec vector(s128 v) { return (Vec)v; }

struct Matrix { Vec x, y, z, w; };
struct Basis { s128 x, y, z; };
struct Rows { s128 x, y, z, w; };
struct Name { s128 lo, hi; };
struct Handle { u8 bytes[4]; };
struct Model { u8 pad[0xFC]; void *animation; };
struct Marker {
    u8 pad[0x20];
    bool flag20;
    u8 pad21[0x37];
    f32 x, stepX, targetX;
    u8 pad64[0xC];
    f32 y, stepY, targetY;
    u8 pad7C[0xC];
    void *model;
};
struct Actor {
    u8 pad[0x20];
    Rows transform;
    s32 type;
};
struct Spawn {
    u8 pad[0x20];
    bool active;
    u8 rest[0x41F];
};

/* Field names are inferred from the vehicle update, lamp names and map labels. */
struct VehicleEntity_car {
    u8 pad[0x60];
    f32 life;
    u8 pad64[0x2AC], spawn[0x444], clock[0x1C], effect[0x10];
    s128 origin;
    u8 pad790[0x10], fade[0x20], body[0x10];
    s128 position;
    u8 pad7E0[0x90];
    Vec velocity;
    u8 pad880[0x20];
    Vec acceleration;
    u8 pad8B0[0x14];
    f32 limit;
    u8 pad8C8[8];
    Vec wheels[4];
    u8 pad910[0x20];
    Matrix transform;
    u8 pad970[0x40];
    bool brake, flag9B1, boost, contact, skid;
    u8 pad9B5[3];
    f32 response;
    u8 pad9BC[0x64];
    Model *model;
    bool player;
    s32 state;
    f32 spin, wheelAngle, amount, input;
    u8 page[0x14];
    s128 mapScale, mapOffset;
    u8 padA70[0x80], motion[0xA0];
    s32 direction, jointL, jointR;
    bool boosting;
    Name normalName, boostName;
    Handle exhaust[2];
    u8 padBE8[0x28];
    Handle lamps[2];
    u8 padC18[8];
    Name brakeName;
    Handle brakes[2];
    u8 padC48[8];
    Name skidName;
    Handle skidFx[4];
    Name dustName;
    Handle dustFx[4];
    u8 padCB0[0xE0];
    s32 countdown;
};

extern "C" {
extern f32 D_00635484, D_00635488;
extern s32 D_00649098, D_006496FC;
extern char D_00698E48[], D_0071EB20[], D_0071E7B8[], D_0071E8F0[], D_0071E900[], D_0071E928[], D_0071E938[];
extern Name D_0071EA60, D_0071EA80, D_0071EAA0, D_0071EAC0, D_0071EAE0, D_0071EB00;
void func_0020BD78(const Name &, s32, f32);
void func_003A6224(void *, f32);
void func_003A640C(void *, f32);
void func_003A6700(void *, f32);
void func_003A60C8(VehicleEntity_car *);
/* matching device: declared as this caller uses it; the definition is void (void). */
void func_003A6AF0(VehicleEntity_car *);
/* matching device: declared as this caller uses it; the definition is void (void). */
void func_0024B820(const char *, u32);
/* matching device: declared as this caller uses it; the definition is void (void). */
void func_0024B828(const char *);
void func_003A0028(void *);
void func_003A02D8(void *, Matrix *);
void func_00396B0C(VehicleEntity_car *);
void func_003972BC(VehicleEntity_car *, f32);
void func_003982E0(VehicleEntity_car *);
/* matching device: declared as this caller uses it; the definition is float (Vec a, Vec b). */
f32 func_004748AC(s128, s128);
void func_003A0328(void *, f32);
void func_003A05D0(void *, f32);
void func_00394A0C(void *, s128, s128, f32);
/* matching device: declared as this caller uses it; the definition is s32 (void *self, s8 wrap, s32 index, f32 delta). */
void func_0023C8D0(void *, s32, s32, f32);
s32 func_001651E4(Handle *);
void func_0016525C(Handle *, s32);
void *func_001652A8(Handle *);
void func_0015DF6C(void *, const Matrix *);
s32 func_0036F508(void *, s32, s32);
void func_00165578(Handle *, Name *, s128);
Handle *func_0016563C(Handle *, Name *, Matrix *);
void func_00441F40(Matrix *);
/* matching device: declared as this caller uses it; the definition is v4sf * (v4sf *dst, v4sf *a, v4sf *b). */
void func_00441F70(Matrix *, const Matrix *, const Matrix *);
s128 func_0044BD3C(f32, f32, f32, f32);
s32 func_00267F8C(Model *, Matrix *);
void *func_00268AA4(Model *);
s32 func_002564AC(void *, const Name &, Matrix *);
/* matching device: declared as this caller uses it; the definition is s32 (s32 *). */
s32 func_00256490(void *, s32, Matrix *);
f32 func_003A5E1C(VehicleEntity_car *);
f32 func_003A5F8C(f32);
s32 func_00362178(const Name &);
void Octaword_fromText(Name *, const char *);
Marker *func_002A8F60(void *, const Name &);
void func_002A8930(Marker *, s32);
s32 func_0038E4BC(void *, const char *);
s128 func_0038EE1C(void *, s32, s32);
/* matching device: declared as this caller uses it; the definition is s32 (s32). */
Actor *func_00235278(s32);
int sprintf(char *, const char *, ...);
f32 func_0036DEC8(f32);
void func_0038E1C0(void *, f32);
void func_003A63F0(void *, s128, s128);
f32 func_003A6694(void *);
/* matching device: declared as this caller uses it; the definition is void (s32, s32). */
void func_0026B524(Model *, s32);
void func_0026AEEC(Model *, s128, f32);
/* matching device: declared as this caller uses it; the definition is unsigned char (char *p). */
s32 func_003A668C(void *);
void func_003A58E4(Spawn *, void *);
/* matching device: declared as this caller uses it; the definition is void * (s32). */
void *VehicleEntity_car_create(Spawn *);
void Entity_kill(VehicleEntity_car *);
/* matching device: declared as this caller uses it; the definition is unsigned char (char *p). */
s32 func_003A6A90(void *);
/* matching device: declared as this caller uses it; the definition is void (void). */
void func_0026B594(Model *);
/* matching device: declared as this caller uses it; the definition is void (s32, s32). */
void func_0026AF80(Model *, s32);
/* matching device: declared as this caller uses it; the definition is void (s32, s32). */
void func_0026B3A4(Model *, s32);
f32 func_003A69F4(void *);
void func_00395054(VehicleEntity_car *, f32);
void func_002A9174(void *);
}

static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: pack the scalar lanes in pairs before combining them. */
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline f32 low(s128 v)
{
    f32 x;
    /* matching device: extract the low word without converting it. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline s128 upper(s128 v)
{
    /* matching device: the upper pair moves to the low lanes for GetZ. */
    return m2c_ee_pcpyud(v, 0);
}

static inline s128 withY(s128 v, f32 y)
{
    s128 xy;
    /* matching device: interleave X and Y in the low pair. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), xy);
}

static inline s128 withW(s128 v)
{
    /* matching device: build the homogeneous lane with a packed rotation. */
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(1.f, v)), v);
}

static inline s128 mapPoint(s128 v)
{
    f32 y = low(m2c_ee_prot3w(v));
    s128 zw;
    /* matching device: combine the original Z and Y for the map coordinates. */
    asm("pextlw %0,%1,%2" : "=r"(zw) : "r"(y), "r"(m2c_ee_pcpyud(v, v)));
    return m2c_ee_pcpyld(m2c_ee_prot3w(zw), v);
}

static inline Vec dot3(Vec a, Vec b)
{
    Vec t = __builtin_mips5900_vmul(15, a, b, b);
    t = __builtin_mips5900_vaddbc(11, t, t, 2, t);
    return __builtin_mips5900_vaddbc(15, t, t, 4, t);
}

static inline f32 length(Vec v)
{
    Vec d = dot3(v, v);
    f32 square;
    /* matching device: extract the low word straight from the vector register. */
    asm("sll %0,%1,0" : "=r"(square) : "r"(d));
    return __builtin_sqrtf(square);
}

static inline Vec normalized(Vec v)
{
    Vec d = dot3(v, v);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

static inline Vec mapPosition(Vec pos, Vec scale, Vec offset)
{
    Vec p = __builtin_mips5900_vmul(15, pos, scale, pos);
    return __builtin_mips5900_vadd(15, p, offset, p);
}

static inline f32 speed(s128 v)
{
    s128 flat = withY(v, 0.f);
    return __builtin_sqrtf(func_004748AC(flat, flat)) * 0.359999955f;
}

static inline Vec transform(VehicleEntity_car *self, Vec p)
{
    Vec q = __builtin_mips5900_vmulbc(15, self->transform.x, p, 1, self->transform.x);
    q = __builtin_mips5900_vmaddbc(15, q, self->transform.y, p, 2, self->transform.y);
    q = __builtin_mips5900_vmaddbc(15, q, self->transform.z, p, 4, self->transform.z);
    return __builtin_mips5900_vmaddbc(15, q, self->transform.w, vz, 8, self->transform.w);
}

static inline void translate(Matrix &dst, Matrix &m, s128 pos)
{
    func_00441F40(&m);
    /* matching device: the two masked moves define all four lanes. */
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)pos, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    s128 y = m2c_ee_pcpyud(m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)vz)), 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    dst.w = m.w = w;
    dst.x = m.x = (Vec)x;
    dst.y = m.y = (Vec)y;
    dst.z = m.z = (Vec)z;
}

static inline void stop(Handle *h, s32 mode)
{
    if (func_001651E4(h))
        func_0016525C(h, mode);
}

static inline void setFade(VehicleEntity_car *self, f32 amount)
{
    func_0026B524(self->model, 11);
    func_0026AEEC(self->model, pack(0.5f, 0.5f, 0.5f, amount), 1.f - amount);
}

static inline Marker *find(VehicleEntity_car *self, Name &name, const char *text)
{
    Octaword_fromText(&name, text);
    return func_002A8F60(self->page, name);
}

extern "C" void VehicleEntity_car_update(VehicleEntity_car *self)
{
    Name name;
    Matrix temp, world;
    Handle result;
    Matrix shifted, translation, scale, work;
    char text[64];
    Spawn spawn;

    if (self->player && self->countdown > 0 && --self->countdown == 0) {
        name = D_0071EA60;
        func_0020BD78(name, 0, 2.f);
    }
    f32 dt = 1.f / D_00635484;
    func_003A6224(self->clock, dt);
    func_003A640C(self->effect, dt);
    func_003A6700(self->fade, dt);
    func_003A60C8(self);
    func_003A6AF0(self);
    func_0024B820(D_0071EB20, 0x8000FFFF);
    s128 old = self->position;
    func_003A0028(self->body);
    func_003A02D8(self->body, &self->transform);
    self->contact = false;
    func_00396B0C(self);
    func_003972BC(self, dt);
    func_003982E0(self);

    if ((!self->player || self->input == 0.f) && self->contact) {
        if (speed((s128)self->velocity) < 5.f) {
            Vec up = vector(pack(0.f, 1.f, 0.f, 0.f));
            self->acceleration = __builtin_mips5900_vmul(15, self->acceleration, up, self->acceleration);
        }
    }
    func_003A0328(self->body, dt);
    func_003A05D0(self->body, dt);
    if (self->player) {
        if (self->brake)
            self->response = 0.02f;
        else {
            f32 *value = &self->response;
            f32 v = *value;
            f32 diff = 0.5f - v;
            f32 next;
            if (diff > 0.005f)
                next = v + 0.005f;
            else if (diff < -0.005f)
                next = v - 0.005f;
            else
                next = 0.5f;
            *value = next;
        }
        func_00394A0C(self->motion, old, self->position, dt);
        func_0023C8D0(self->model->animation, 0, 0, 1.f / D_00635484);
    } else {
        func_0023C8D0(self->model->animation, 0, 0, -1.f / D_00635484);
        self->brake = false;
        self->skid = false;
    }
    if (self->amount < 1.f) {
        f32 sign = 1.f;
        Vec v = self->velocity;
        if (low(bits(dot3(v, self->transform.z))) < 0.f)
            sign = -1.f;
        self->wheelAngle += sign * (length(v) * D_00635488) * 0.0625f;
        self->spin += sign * (length(v) * D_00635488) * 0.125f;
        if (self->skid)
            self->wheelAngle += D_00635488 * 62.5f;
    }

    if (self->skid) {
        for (s32 i = 0; i < 4; ++i) {
            s128 point = bits(transform(self, self->wheels[i]));
            Handle *h = &self->skidFx[i];
            if (func_001651E4(h)) {
                translate(temp, world, point);
                func_0015DF6C(func_001652A8(h), &temp);
            } else if (func_0036F508(D_00698E48, 0, 100) < 33) {
                func_00165578(&result, &self->skidName, withW(point));
                *h = result;
            }
        }
    } else {
        for (s32 i = 0; i < 4; ++i)
            stop(&self->skidFx[i], 1);
    }
    if (self->brake) {
        for (s32 i = 0; i < 4; ++i) {
            s128 point = bits(transform(self, self->wheels[i]));
            Handle *h = &self->dustFx[i];
            if (func_001651E4(h)) {
                translate(world, temp, point);
                func_0015DF6C(func_001652A8(h), &world);
            } else if (func_0036F508(D_00698E48, 0, 100) < 33) {
                func_00165578(&result, &self->dustName, withW(point));
                *h = result;
            }
        }
    } else {
        for (s32 i = 0; i < 4; ++i)
            stop(&self->dustFx[i], 1);
    }

    func_00441F40(&world);
    func_003A02D8(self->body, &world);
    s128 shift = pack(0.f, -5.f, 0.f, 0.f);
    func_00441F40(&scale);
    /* matching device: the two masked moves define all four lanes. */
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)shift, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    s128 y = m2c_ee_pcpyud(m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)vz)), 0);
    translation.y = scale.y = (Vec)y;
    s128 x;
    /* matching device: finish both Y stores before rotating to X. */
    asm("prot3w %0,%1" : "=r"(x) : "r"(y), "m"(scale.y), "m"(translation.y));
    translation.x = (Vec)x;
    /* matching device: preserve Y until the first X store. */
    asm("" : "+r"(y) : "m"(translation.x));
    /* matching device: reuse the Y register for Z after copying X. */
    s128 z;
    asm("prot3w %0,%1" : "=r"(z) : "r"(x), "0"(y));
    scale.x = (Vec)x;
    translation.z = scale.z = (Vec)z;
    translation.w = scale.w = w;
    /* matching device: keep the output pointer in s0 across matrix construction. */
    register Matrix *out asm("s0") = &temp;
    asm("" : "+r"(out));
    func_00441F40(&shifted);
    func_00441F70(&shifted, &world, &translation);
    func_00441F40(&work);
    Vec v = vector(func_0044BD3C(1.f, 1.f, 1.f, 0.f));
    scale.x = work.x = __builtin_mips5900_vsub(14, v, v, v);
    scale.y = work.y = __builtin_mips5900_vsub(13, v, v, v);
    scale.z = work.z = __builtin_mips5900_vsub(11, v, v, v);
    scale.w = work.w = vz;

    func_00441F40(out);
    func_00441F70(out, &shifted, &scale);
    Model *model;
    /* matching device: schedule the model load alongside the four matrix copies. */
    asm("lw %0,%1" : "=r"(model) : "m"(self->model));
    world = temp;
    func_00267F8C(model, &world);

    if (self->player) {
        func_00441F40(&work);
        name = D_0071EA80;
        func_002564AC(func_00268AA4(self->model), name, &work);
        if (func_001651E4(&self->lamps[1]))
            func_0015DF6C(func_001652A8(&self->lamps[1]), &work);
        else {
            Octaword_fromText(&name, D_0071E7B8);
            /* matching device: prepare the result pointer before the matrix argument. */
            Handle *p = &result;
            asm("" : "+r"(p) : : "a2");
            func_0016563C(p, &name, &work);
            self->lamps[1] = result;
        }
        name = D_0071EAA0;
        func_002564AC(func_00268AA4(self->model), name, &work);
        if (func_001651E4(&self->lamps[0]))
            func_0015DF6C(func_001652A8(&self->lamps[0]), &work);
        else {
            Octaword_fromText(&name, D_0071E7B8);
            /* matching device: prepare the result pointer before the matrix argument. */
            Handle *p = &result;
            asm("" : "+r"(p) : : "a2");
            func_0016563C(p, &name, &work);
            self->lamps[0] = result;
        }
        if (self->boost) {
            if (!self->boosting) {
                stop(&self->exhaust[0], 3);
                stop(&self->exhaust[1], 3);
                self->boosting = true;
            }
            void *bones = func_00268AA4(self->model);
            func_00441F40(&scale);
            if (self->jointL >= 0) {
                func_00256490(bones, self->jointL, &scale);
                if (func_001651E4(&self->exhaust[0]))
                    func_0015DF6C(func_001652A8(&self->exhaust[0]), &scale);
                else {
                    func_0016563C(&result, &self->boostName, &scale);
                    self->exhaust[0] = result;
                }
            }
            if (self->jointR >= 0) {
                func_00256490(bones, self->jointR, &scale);
                if (func_001651E4(&self->exhaust[1]))
                    func_0015DF6C(func_001652A8(&self->exhaust[1]), &scale);
                else {
                    func_0016563C(&result, &self->boostName, &scale);
                    self->exhaust[1] = result;
                }
            }
        } else {
            if (self->boosting) {
                stop(&self->exhaust[0], 3);
                stop(&self->exhaust[1], 3);
                self->boosting = false;
            }
            void *bones = func_00268AA4(self->model);
            func_00441F40(&scale);
            if (self->jointL >= 0) {
                func_00256490(bones, self->jointL, &scale);
                if (func_001651E4(&self->exhaust[0]))
                    func_0015DF6C(func_001652A8(&self->exhaust[0]), &scale);
                else {
                    func_0016563C(&result, &self->normalName, &scale);
                    self->exhaust[0] = result;
                }
            }
            if (self->jointR >= 0) {
                func_00256490(bones, self->jointR, &scale);
                if (func_001651E4(&self->exhaust[1]))
                    func_0015DF6C(func_001652A8(&self->exhaust[1]), &scale);
                else {
                    func_0016563C(&result, &self->normalName, &scale);
                    self->exhaust[1] = result;
                }
            }
        }
    } else {
        stop(&self->exhaust[0], 3);
        stop(&self->exhaust[1], 3);
        self->boosting = false;
    }

    if (self->player) {
        f32 limit = func_003A5F8C(func_003A5E1C(self) * 200.1f);
        if (func_003A5F8C(250.5f) < limit)
            limit = func_003A5F8C(250.5f);
        self->limit = limit;
        if (self->boost)
            self->limit = func_003A5F8C(150.f);
        if (D_006496FC & 0x8000) {
            name = D_0071EAC0;
            func_00362178(name);
        }

        s32 count = D_00649098;
        s32 id = func_0038E4BC(find(self, name, D_0071E8F0)->model, D_0071E900);
        s128 point = func_0038EE1C(find(self, name, D_0071E8F0)->model, id, 4);
        Vec half = vector(pack(0.5f, 0.f, 0.5f, 0.f));
        Vec delta = __builtin_mips5900_vsub(15, vector(mapPoint(point)), half, half);
        s128 offset = bits(__builtin_mips5900_vadd(15, delta, (Vec)self->mapOffset, (Vec)self->mapOffset));
        s32 used = 0;
        for (s32 i = 0; i < count; ++i) {
            Actor *actor = func_00235278(i);
            /* matching device: separate the two type tests to retain both branches. */
            if (actor->type == 1)
                goto show;
            if (actor->type == 2) {
            show:
                sprintf(text, D_0071E928, used++);
                Marker *marker = find(self, name, text);
                func_002A8930(marker, 1);
                marker->flag20 = false;
                *(Basis *)&work = *(Basis *)&actor->transform;
                Vec at = (Vec)actor->transform.w;
                work.w = at;
                s128 pos = bits(mapPosition(at, (Vec)self->mapScale, (Vec)offset));
                marker->targetX = marker->x = low(pos);
                marker->targetY = marker->y = low(upper(pos));
            }
            if (used == 8)
                break;
        }
        for (s32 i = used; i < 8; ++i) {
            sprintf(text, D_0071E928, i);
            func_002A8930(find(self, name, text), 0);
        }
        Marker *marker = find(self, name, D_0071E938);
        func_002A8930(marker, 1);
        s128 pos = bits(mapPosition(self->transform.w, (Vec)self->mapScale, (Vec)offset));
        s128 dir = bits(normalized(self->transform.z));
        f32 x = low(dir);
        f32 z = -low(upper(dir));
        if (!self->direction) {
            x = -x;
            z = low(upper(dir));
        }
        f32 angle = func_0036DEC8(x / z);
        if (z < 0)
            angle += 3.14159203f;
        func_0038E1C0(marker->model, angle);
        f32 mx = low(pos);
        /* matching device: transfer X to the FPU before extracting the upper pair. */
        asm("" : "+f"(mx));
        f32 my = low(upper(pos));
        marker->x = mx;
        marker->targetX = mx;
        /* matching device: keep the two X writes ahead of the Y writes. */
        asm("");
        marker->y = my;
        marker->targetY = my;
    }

    if (!self->player) {
        if (self->life <= 0.f) {
            if (self->state == 3) {
                self->origin = self->position;
                setFade(self, func_003A6694(self->effect));
                if (!func_003A668C(self->effect)) {
                    func_003A58E4(&spawn, self->spawn);
                    spawn.active = true;
                    VehicleEntity_car_create(&spawn);
                    Entity_kill(self);
                }
            } else {
                func_003A63F0(self->effect, self->position, pack(20, 20, 20, 0));
                self->state = 3;
                stop(&self->exhaust[0], 3);
                stop(&self->exhaust[1], 3);
            }
        } else if (!self->state) {
            if (!func_003A6A90(self->fade)) {
                self->state = 1;
                func_0026B594(self->model);
                func_0026AF80(self->model, 0);
                func_0026B3A4(self->model, 0);
            } else {
                setFade(self, func_003A69F4(self->fade));
            }
        }
    }

    func_00395054(self, speed((s128)self->velocity) * 0.0133333327f + 1.f);
    if (self->amount > 0.1f && self->player) {
        func_00441F40(&work);
        name = D_0071EAE0;
        func_002564AC(func_00268AA4(self->model), name, &work);
        if (func_001651E4(&self->brakes[1]))
            func_0015DF6C(func_001652A8(&self->brakes[1]), &work);
        else {
            func_0016563C(&result, &self->brakeName, &work);
            self->brakes[1] = result;
        }
        name = D_0071EB00;
        func_002564AC(func_00268AA4(self->model), name, &work);
        if (func_001651E4(&self->brakes[0]))
            func_0015DF6C(func_001652A8(&self->brakes[0]), &work);
        else {
            func_0016563C(&result, &self->brakeName, &work);
            self->brakes[0] = result;
        }
    } else {
        stop(&self->brakes[1], 3);
        stop(&self->brakes[0], 3);
    }
    func_002A9174(self->page);
    func_0024B828(D_0071EB20);
}
