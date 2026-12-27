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
extern "C" void Matrix_construct(Matrix *);
/* matching device: a type of its own for the returned rows keeps each row load behind the previous store. */
struct Rows { s128 r[4]; };

struct Matrix {
    s128 x, y, z, pos;

    Matrix() { Matrix_construct(this); }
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
/* The nontrivial copy returns it through a hidden pointer, the first parameter in the definition of effects_playAt. */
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
extern f32 game_pictureTime;
extern void **D_0064943C;
extern bool D_00693E80;
extern const Name D_00700CF0, D_00700D10, D_00700D30, D_00700D50, D_00700D70, D_00700D90, D_00700DB0, D_00700DD0;
extern const Name D_00700DF0, D_00700E10, D_00700E30, D_00700E50, D_00700E70, D_00700E90, D_00700EB0;
extern const char D_00700ED0[], D_00700EE0[], D_00700EF8[], D_00700F10[];
/* matching device: names are passed by value and matrices, hits and handles are returned by value. The callees take
 * their addresses, which is the same call. */
s32 EffectHandle_isAlive(void *);
void EffectHandle_remove(void *);
Handle effects_playAt(const Name *, Vec);
void *slingshot_getName();
void Bullet_create(void *, const char *, Vec, Vec, s32);
s32 LocatorSet_getMatrixByName(void *, const Name *, Matrix *);
void *Model_getMarks(void *);
void Puppet_setPosition(Body *, const Vec *);
void Puppet_show(Body *, s32);
void Puppet_setDirection(Body *, Vec);
s32 Puppet_getMarkMatrixByName(Body *, const Name &, Matrix *);
Matrix Puppet_markMatrixByName(Body *, const Name &);
void Puppet_update(Body *);
void Puppet_updateSimulations(Body *);
Hit LineHit_constructAnyRadius(Vec, Vec, s32, f32, s32, s32);
void mgsPlayer_updateNormalCamera(Body *, Name);
void mgsPlayer_updatePreViewCamera(Body *, Name);
void mgsPlayer_updateViewCamera(Body *, Name);
void mgsPlayer_updatePreIntrudeCamera(Body *, Name);
void mgsPlayer_updateIntrudeCamera(Body *, Name);
void mgsPlayer_updateBehindCamera(Body *, Name);
void mgsCamera_updateZones(const Vec *);
Camera *mgsCamera_findView(Name);
void laserSightApi_scrollTexture(void *);
void MGSGrenadeEntity_create(void *, const char *, Player *, const Matrix *, Vec, f32);
void mgsTasks_update(s32);
void MGSPlayerBody_turnUpperBodyToAim(Body *, f32);
void mgsPlayer_poseFirstPersonArms(void *, Body *, Camera *, s32);
void mgsPlayer_poseBoxModel(void *, Body *, Vec, void *, f32);
void MGSPlayerBody_steer(Body *);
void MGSPlayerBody_collideWithWalls(Body *, s32);
s32 MGSPlayerBody_collideWithGround(Body *, s32, s32);
s32 mgsStage_getAlertState();
const Rows *Matrix_fromQuaternion(Matrix *, s128);
void Matrix_invert(Matrix *, void *);
s128 Quaternion_slerp(const s128 *, const Words *, f32);
void Octaword_fromText(Name *, const char *);
s32 sound_playAt(const Name *, Vec, s32, s32, s32, s32, s32, f32);
f32 fastSin(f32);
f32 fastCos(f32);
void *I3dPreparedCamera_getWorldToView(void *);
s128 simd_Vector_make(f32, f32, f32, f32);
f32 simd_getX(Vec);
f32 simd_getY(Vec);
f32 simd_getZ(Vec);
s128 simd_withW(Vec, f32);
s128 simd_multiplyQuaternions(s128, s128);
f32 Vector_dot(Vec, Vec);
void MGSPlayerLamp_setColor(Effect *, Body *, s32);
void MGSPlayerLamp_setBoxModelColor(Effect *, void *, s32);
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
    return simd_withW(sized, fastCos(half));
}

static inline Matrix rotation(Vec angles)
{
    s128 x = axisTurn(simd_Vector_make(1.0f, 0.0f, 0.0f, 0.0f), simd_getX(angles) * 0.5f);
    s128 y = axisTurn(simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f), simd_getY(angles) * 0.5f);
    s128 z = axisTurn(simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f), simd_getZ(angles) * 0.5f);
    s128 q = simd_multiplyQuaternions(simd_multiplyQuaternions(z, y), x);
    Matrix m;
    return *Matrix_fromQuaternion(&m, q);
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
    if (MGSPlayerBody_collideWithGround(self, !(self->flags & 0x20000), 1))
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
    LocatorSet_getMatrixByName(model, &name, &m);
    return m;
}

extern "C" void MGSPlayerEntity_endUpdate(Player *player)
{
    Body *self = &player->body;
    if ((self->flags & 0x2000) && D_00693E80)
        self->request = 14;
    else if (!mgsStage_getAlertState())
        self->request = 1;

    if (!(self->flags & 0x20))
        MGSPlayerBody_steer(self);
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
        MGSPlayerBody_collideWithWalls(self, 1);
    if (!(self->flags & 0x200) && !self->landed && getY(self->velocity) < 0.0f)
        updateJump(self);
    self->position = add(self->position, self->velocity);
    self->landed = false;
    if (Vector_dot(self->angles, self->angles) > 0.0f) {
        Matrix turn = rotation(self->angles);
        self->direction = transform(turn, self->direction);
    }
    {
        Vec offset = (Vec)vector(0.0f, self->height, 0.0f, 0.0f);
        Vec place = add(self->position, offset);
        Puppet_setPosition(self, &place);
    }
    Puppet_setDirection(self, self->direction);
    if ((self->flags & 0x2000) || (self->flags & 0x100000))
        Puppet_show(self, 0);
    else
        Puppet_show(self, 1);
    if (self->flags & 0x1008)
        self->model->visible = true;
    else
        self->model->visible = false;
    if (self->flags & 0x2000) {
        self->weapon->visible = true;
        mgsPlayer_poseBoxModel(self->weapon, self, self->look, self->chain, self->chainScale);
    } else {
        self->weapon->visible = false;
    }
    Puppet_update(self);
    if (self->flags & 0x8000) {
        Matrix foot;
        foot = Puppet_markMatrixByName(self, Name(D_00700CF0));
        self->position = add(self->position, sub(self->position, row(foot.pos)));
        Puppet_setPosition(self, &self->position);
    }
    if (self->flags & 4) {
        MGSPlayerBody_turnUpperBodyToAim(self, self->headAngle);
    } else {
        self->lean = lerp(self->lean, (Vec)vector(0.0f, 0.0f, 0.0f, 0.0f), 0.2f);
        Words identity = vector(0.0f, 0.0f, 0.0f, 1.0f);
        self->turn = Quaternion_slerp(&self->turn, &identity, 0.2f);
    }
    Puppet_updateSimulations(self);
    mgsCamera_updateZones(&self->position);
    if (self->flags & 0x800000)
        mgsPlayer_updateViewCamera(self, D_00700D10);
    mgsPlayer_updatePreViewCamera(self, D_00700D30);
    if ((bool)(self->flags & 1))
        mgsPlayer_updateBehindCamera(self, D_00700D50);
    if (self->flags & 0x1000000) {
        mgsPlayer_updatePreIntrudeCamera(self, D_00700D70);
        mgsPlayer_updateIntrudeCamera(self, D_00700D90);
    }
    mgsPlayer_updateNormalCamera(self, D_00700DB0);
    if (self->flags & 8) {
        Camera *camera = mgsCamera_findView(D_00700DD0);
        if (!(self->flags & 0x800000))
            camera = mgsCamera_findView(D_00700DF0);
        s32 still = self->mode == 3;
        if (self->flags & 0x400000)
            still |= 2;
        mgsPlayer_poseFirstPersonArms(self->model, self, camera, still);
    }
    if ((self->flags & 0x400) && !(self->flags & 0x20000)) {
        if (self->mode == 2) {
            Matrix target, muzzle;
            Vec direction = self->aimDirection;
            f32 range = getW(self->aimPoint);
            target = Puppet_markMatrixByName(self, Name(D_00700E10));
            target.pos = bits(setW(self->aimPoint, 1.0f));
            if (self->flags & 0x800000) {
                Camera *camera = mgsCamera_findView(D_00700E30);
                direction = normalize(add(normalize(sub(camera->target, camera->eye)), self->aimDirection));
            }
            tick(self->sight);
            muzzle = Puppet_markMatrixByName(self, Name(D_00700E50));
            Hit hit = LineHit_constructAnyRadius(row(muzzle.pos), row(target.pos), 0, 0.0f, 3, 0);
            if (hit.hit)
                target.pos = bits(setW(add(row(hit.point), row(hit.normal)), 1.0f));
            void *effects = slingshot_getName();
            MGSGrenadeEntity_create(effects, D_00700ED0, player, &target, scale(direction, range), -1.0f);
        } else if (self->mode == 1) {
            Matrix muzzle;
            if ((self->flags & 0x800000) || (self->flags & 0x1000000)) {
                void *model = Model_getMarks(self->model);
                muzzle = joint(model, D_00700E70);
                self->aimPoint = row(muzzle.pos);
                self->aimDirection = normalize(row(muzzle.z));
            }
            tick(self->aim);
            muzzle = Puppet_markMatrixByName(self, Name(D_00700E90));
            Hit hit = LineHit_constructAnyRadius(row(muzzle.pos), self->aimPoint, 0, 0.0f, 3, 0);
            if (hit.hit) {
                {
                    Name name;
                    Octaword_fromText(&name, D_00700EE0);
                    effects_playAt(&name, self->aimPoint);
                }
                Name name;
                Octaword_fromText(&name, D_00700EF8);
                sound_playAt(&name, self->aimPoint, 64, 64, 0, 0, 0, 1.0f);
            } else {
                Bullet_create(slingshot_getName(), D_00700F10, self->aimPoint, self->aimDirection, self->sightColour);
            }
        }
    }
    if (self->blink >= 0.0f && ((s32)(self->blink / game_pictureTime) & 2))
        Puppet_show(self, 0);

    void *source = I3dPreparedCamera_getWorldToView(D_0064943C[1]);
    Matrix view, head;
    Puppet_getMarkMatrixByName(self, Name(D_00700EB0), &head);
    Matrix_invert(&view, source);
    Vec offset = sub(row(view.pos), row(head.pos));
    if (Vector_dot(offset, offset) < 100.0f) {
        Puppet_show(self, 0);
        if (EffectHandle_isAlive(&self->handle)) {
            EffectHandle_remove(&self->handle);
            self->handleState = -1;
        }
    } else if (mgsStage_getAlertState() == 2) {
        MGSPlayerLamp_setColor(&self->effect, self, 2);
        MGSPlayerLamp_setBoxModelColor(&self->effect, self->weapon, 2);
    } else if (mgsStage_getAlertState() == 3) {
        MGSPlayerLamp_setColor(&self->effect, self, 1);
        MGSPlayerLamp_setBoxModelColor(&self->effect, self->weapon, 1);
    } else {
        MGSPlayerLamp_setColor(&self->effect, self, 0);
        MGSPlayerLamp_setBoxModelColor(&self->effect, self->weapon, 0);
    }
    self->stance = mgsStage_getAlertState();
    mgsTasks_update(player->stage);
    if (self->flags & 0x800)
        laserSightApi_scrollTexture(self->marker);
}
