/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations and -fforce-addr keeps the shared
 * addresses in registers. */
/* Per-frame update of the player: gravity and movement, body placement, camera, laser sight and lock-on markers.
 * Names are inferred. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant one for the reciprocal square root. */
register Vec unit asm("vf0");

struct Name {
    u128 word[2];

    Name() {}
    Name(const Name &other)
    {
        word[0] = other.word[0];
        word[1] = other.word[1];
    }
};
struct Matrix;
extern "C" void func_00441F40(Matrix *);
/* matching device: a type of its own for the returned rows keeps each row load behind the previous store. */
struct Rows { s128 r[4]; };

struct Matrix {
    s128 x, y, z, pos;

    Matrix() { func_00441F40(this); }
    Matrix(const Rows &m)
    {
        x = m.r[0];
        y = m.r[1];
        z = m.r[2];
        pos = m.r[3];
    }
    Matrix(const Matrix &m)
    {
        x = m.x;
        y = m.y;
        z = m.z;
        pos = m.pos;
    }
    Matrix &operator=(const Matrix &m)
    {
        x = m.x;
        y = m.y;
        z = m.z;
        pos = m.pos;
        return *this;
    }
};
struct Hit {
    s128 point, normal;
    u8 pad[12];
    bool hit;
};
struct Camera { u8 pad[0x20]; Vec eye, target; };
/* The nontrivial copy returns it through a hidden pointer, the first parameter in the definition of func_00165578. */
struct Handle {
    s16 index, id;
    Handle(const Handle &h) : index(h.index), id(h.id) {}
};
struct Part { u8 pad[0x30]; u8 visible; };
struct Countdown { s16 left, limit; };
struct Effect { u8 pad[0x40]; };

/* The body starts 0x70 bytes into the player. */
struct Body {
    u8 pad000[0x180];
    Effect effect;
    s32 handle, handleState;
    u8 pad1C8[0xE];
    Countdown aim;
    u8 pad1DA[2];
    Countdown sight;
    u8 pad1E0[0x30];
    Vec position, direction, velocity;
    u8 pad240[0x10];
    Vec angles;
    u8 pad260[0x10];
    Vec lean;
    s128 turn;
    u8 pad290[0x50];
    Vec aimDirection, aimPoint, look;
    u8 pad310[0x70];
    u8 chain[0x350];
    f32 blink;
    u8 pad6D4[0x20];
    u32 flags;
    u8 pad6F8[0xC];
    s32 request;
    s32 mode;
    u8 pad70C[4];
    void *marker;
    u8 pad714[0x1C];
    f32 fall, headAngle;
    u8 pad738[0xC];
    f32 height, chainScale;
    u8 pad74C[4];
#ifndef VERSION_SCPS_15096
    f32 gravity;
#endif
    u8 pad754[2];
    bool landed;
#ifdef VERSION_SCPS_15096
    u8 pad753;
#else
    u8 pad757[5];
#endif
    Part *model, *weapon;
    s32 sightColour;
    u8 pad768[0x10];
    s32 stance;
};
struct Player {
    u8 pad000[0x70];
    Body body;
#ifndef VERSION_SCPS_15096
    u8 pad7F0[0x10];
#endif
    s32 stage;
};

extern "C" {
extern f32 D_00635488;
extern void **D_0064943C;
extern bool D_00693E80;
extern const Name D_00700CF0, D_00700D10, D_00700D30, D_00700D50, D_00700D70, D_00700D90, D_00700DB0, D_00700DD0;
extern const Name D_00700DF0, D_00700E10, D_00700E30, D_00700E50, D_00700E70, D_00700E90, D_00700EB0;
extern const char D_00700ED0[], D_00700EE0[], D_00700EF8[], D_00700F10[];
/* matching device: names are passed by value and matrices, hits and handles are returned by value. The callees take
 * their addresses, which is the same call. */
s32 func_001651E4(void *);
void func_00165220(void *);
Handle func_00165578(const Name *, Vec);
void *func_00221680();
void BulletEntity_006AEAB8_create(void *, const char *, Vec, Vec, s32);
s32 func_002564AC(void *, const Name *, Matrix *);
void *func_00268AA4(void *);
void func_00276234(Body *, const Vec *);
void func_0027651C(Body *, s32);
void func_00276538(Body *, Vec);
s32 func_00277D0C(Body *, const Name &, Matrix *);
Matrix func_00277E6C(Body *, const Name &);
void func_002782E0(Body *);
void func_00278550(Body *);
Hit func_0028FFB0(Vec, Vec, s32, f32, s32, s32);
void func_002BC124(Body *, Name);
void func_002BC228(Body *, Name);
void func_002BC434(Body *, Name);
void func_002BCACC(Body *, Name);
void func_002BCB68(Body *, Name);
void func_002BCCAC(Body *, Name);
void func_002BD268(const Vec *);
Camera *func_002BD32C(Name);
void func_002BFCC4(void *);
void MGSGrenadeEntity_create(void *, const char *, Player *, const Matrix *, Vec, f32);
void func_002C5D6C(s32);
void func_002E348C(Body *, f32);
void func_002E3DB4(void *, Body *, Camera *, s32);
void func_002E4518(void *, Body *, Vec, void *, f32);
void func_002E59D8(Body *);
void func_002E80A0(Body *, s32);
s32 func_002E8230(Body *, s32, s32);
s32 func_002EB150();
const Rows *func_00359E74(Matrix *, s128);
void func_00359F44(Matrix *, void *);
s128 func_0035A8D0(const s128 *, const Words *, f32);
void Octaword_fromText(Name *, const char *);
s32 func_0036252C(const Name *, Vec, s32, s32, s32, s32, s32, f32);
f32 fastSin(f32);
f32 fastCos(f32);
void *func_003BAF48(void *);
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0044C39C(Vec);
f32 func_0044C3A8(Vec);
f32 func_0044C3B8(Vec);
s128 func_0044C3C8(Vec, f32);
s128 func_0044C3DC(s128, s128);
f32 func_004748AC(Vec, Vec);
void func_0054FD28(Effect *, Body *, s32);
void func_00552E84(Effect *, void *, s32);
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }

static inline Vec normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    v = __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1)), v);
    return v;
}

static inline f32 low(Words v)
{
    f32 value;
    /* matching device: extract the low word as a float. */
    asm("sll %0,%1,0" : "=r"(value) : "r"(v));
    return value;
}

static inline f32 getY(Vec v) { return low(__builtin_mips5900_prot3w((Words)v)); }
static inline f32 getW(Vec v)
{
    return low(__builtin_mips5900_prot3w((Words)__builtin_mips5900_pcpyud((Pair)v, (Pair)(s128)0)));
}

static inline Words vector(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    /* matching device: pack the scalar pairs before joining them into one quadword. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

static inline Vec setW(Vec v, f32 w)
{
    Words zw;
    /* matching device: insert W without changing XYZ. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(v));
    zw = __builtin_mips5900_prot3w(zw);
    return (Vec)__builtin_mips5900_pcpyld((Pair)zw, (Pair)v);
}

static inline Vec lerp(Vec a, Vec b, f32 t) { return add(scale(a, 1.0f - t), scale(b, t)); }

/* matching device: convert whole quadwords through a call so each row stays in one register. */
static inline s128 bits(Vec v) { return (s128)v; }
static inline Vec row(s128 v) { return (Vec)v; }

static inline s128 axisTurn(s128 axis, f32 half)
{
    f32 s = fastSin(half);
    Vec sized = __builtin_mips5900_vmulf(15, row(axis), s, __builtin_mips5900_vpromotef(s));
    return func_0044C3C8(sized, fastCos(half));
}

static inline Matrix rotation(Vec angles)
{
    s128 x = axisTurn(func_0044BD3C(1.0f, 0.0f, 0.0f, 0.0f), func_0044C39C(angles) * 0.5f);
    s128 y = axisTurn(func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f), func_0044C3A8(angles) * 0.5f);
    s128 z = axisTurn(func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f), func_0044C3B8(angles) * 0.5f);
    s128 q = func_0044C3DC(func_0044C3DC(z, y), x);
    Matrix m;
    return *func_00359E74(&m, q);
}


static inline Vec transform(const Matrix &m, Vec v)
{
    Vec t = __builtin_mips5900_vmulbc(15, row(m.x), v, 1, v);
    t = __builtin_mips5900_vmaddbc(15, t, row(m.y), v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, row(m.z), v, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, row(m.pos), v, 8, v);
}

static inline void updateJump(Body *self)
{
    self->flags &= ~0x10000000;
    if (func_002E8230(self, !(self->flags & 0x20000), 1))
        self->flags |= 0x10000000;
}

static inline void tick(Countdown &timer)
{
    if (timer.limit >= 0 && --timer.left < 0)
        timer.left = 0;
}

static inline Matrix joint(void *model, Name name)
{
    Matrix m;
    func_002564AC(model, &name, &m);
    return m;
}

extern "C" void func_00552188(Player *player)
{
    Body *self = &player->body;
    if ((self->flags & 0x2000) && D_00693E80)
        self->request = 14;
    else if (!func_002EB150())
        self->request = 1;

    if (!(self->flags & 0x20))
        func_002E59D8(self);
    if (!(self->flags & 0x200) && !self->landed) {
#ifdef VERSION_SCPS_15096
        self->fall -= 0.2f;
#else
        self->fall -= self->gravity * 0.2f;
#endif
        self->velocity = add(self->velocity, (Vec)vector(0.0f, self->fall, 0.0f, 0.0f));
        if (getY(self->velocity) < 0.0f)
            updateJump(self);
    }
    if (!(self->flags & 0x100))
        func_002E80A0(self, 1);
    if (!(self->flags & 0x200) && !self->landed && getY(self->velocity) < 0.0f)
        updateJump(self);
    self->position = add(self->position, self->velocity);
    self->landed = false;
    if (func_004748AC(self->angles, self->angles) > 0.0f) {
        Matrix turn = rotation(self->angles);
        self->direction = transform(turn, self->direction);
    }
    {
        Vec offset = (Vec)vector(0.0f, self->height, 0.0f, 0.0f);
        Vec place = add(self->position, offset);
        func_00276234(self, &place);
    }
    func_00276538(self, self->direction);
    if ((self->flags & 0x2000) || (self->flags & 0x100000))
        func_0027651C(self, 0);
    else
        func_0027651C(self, 1);
    if (self->flags & 0x1008)
        self->model->visible = true;
    else
        self->model->visible = false;
    if (self->flags & 0x2000) {
        self->weapon->visible = true;
        func_002E4518(self->weapon, self, self->look, self->chain, self->chainScale);
    } else {
        self->weapon->visible = false;
    }
    func_002782E0(self);
    if (self->flags & 0x8000) {
        Matrix foot;
        foot = func_00277E6C(self, Name(D_00700CF0));
        self->position = add(self->position, sub(self->position, row(foot.pos)));
        func_00276234(self, &self->position);
    }
    if (self->flags & 4) {
        func_002E348C(self, self->headAngle);
    } else {
        self->lean = lerp(self->lean, (Vec)vector(0.0f, 0.0f, 0.0f, 0.0f), 0.2f);
        Words identity = vector(0.0f, 0.0f, 0.0f, 1.0f);
        self->turn = func_0035A8D0(&self->turn, &identity, 0.2f);
    }
    func_00278550(self);
    func_002BD268(&self->position);
    if (self->flags & 0x800000)
        func_002BC434(self, D_00700D10);
    func_002BC228(self, D_00700D30);
    if ((bool)(self->flags & 1))
        func_002BCCAC(self, D_00700D50);
    if (self->flags & 0x1000000) {
        func_002BCACC(self, D_00700D70);
        func_002BCB68(self, D_00700D90);
    }
    func_002BC124(self, D_00700DB0);
    if (self->flags & 8) {
        Camera *camera = func_002BD32C(D_00700DD0);
        if (!(self->flags & 0x800000))
            camera = func_002BD32C(D_00700DF0);
        s32 still = self->mode == 3;
        if (self->flags & 0x400000)
            still |= 2;
        func_002E3DB4(self->model, self, camera, still);
    }
    if ((self->flags & 0x400) && !(self->flags & 0x20000)) {
        if (self->mode == 2) {
            Matrix target, muzzle;
            Vec direction = self->aimDirection;
            f32 range = getW(self->aimPoint);
            target = func_00277E6C(self, Name(D_00700E10));
            target.pos = bits(setW(self->aimPoint, 1.0f));
            if (self->flags & 0x800000) {
                Camera *camera = func_002BD32C(D_00700E30);
                direction = normalize(add(normalize(sub(camera->target, camera->eye)), self->aimDirection));
            }
            tick(self->sight);
            muzzle = func_00277E6C(self, Name(D_00700E50));
            Hit hit = func_0028FFB0(row(muzzle.pos), row(target.pos), 0, 0.0f, 3, 0);
            if (hit.hit)
                target.pos = bits(setW(add(row(hit.point), row(hit.normal)), 1.0f));
            void *effects = func_00221680();
            MGSGrenadeEntity_create(effects, D_00700ED0, player, &target, scale(direction, range), -1.0f);
        } else if (self->mode == 1) {
            Matrix muzzle;
            if ((self->flags & 0x800000) || (self->flags & 0x1000000)) {
                void *model = func_00268AA4(self->model);
                muzzle = joint(model, D_00700E70);
                self->aimPoint = row(muzzle.pos);
                self->aimDirection = normalize(row(muzzle.z));
            }
            tick(self->aim);
            muzzle = func_00277E6C(self, Name(D_00700E90));
            Hit hit = func_0028FFB0(row(muzzle.pos), self->aimPoint, 0, 0.0f, 3, 0);
            if (hit.hit) {
                {
                    Name name;
                    Octaword_fromText(&name, D_00700EE0);
                    func_00165578(&name, self->aimPoint);
                }
                Name name;
                Octaword_fromText(&name, D_00700EF8);
                func_0036252C(&name, self->aimPoint, 64, 64, 0, 0, 0, 1.0f);
            } else {
                BulletEntity_006AEAB8_create(func_00221680(), D_00700F10, self->aimPoint, self->aimDirection, self->sightColour);
            }
        }
    }
    if (self->blink >= 0.0f && ((s32)(self->blink / D_00635488) & 2))
        func_0027651C(self, 0);

    void *source = func_003BAF48(D_0064943C[1]);
    Matrix view, head;
    func_00277D0C(self, Name(D_00700EB0), &head);
    func_00359F44(&view, source);
    Vec offset = sub(row(view.pos), row(head.pos));
    if (func_004748AC(offset, offset) < 100.0f) {
        func_0027651C(self, 0);
        if (func_001651E4(&self->handle)) {
            func_00165220(&self->handle);
            self->handleState = -1;
        }
    } else if (func_002EB150() == 2) {
        func_0054FD28(&self->effect, self, 2);
        func_00552E84(&self->effect, self->weapon, 2);
    } else if (func_002EB150() == 3) {
        func_0054FD28(&self->effect, self, 1);
        func_00552E84(&self->effect, self->weapon, 1);
    } else {
        func_0054FD28(&self->effect, self, 0);
        func_00552E84(&self->effect, self->weapon, 0);
    }
    self->stance = func_002EB150();
    func_002C5D6C(player->stage);
    if (self->flags & 0x800)
        func_002BFCC4(self->marker);
}
