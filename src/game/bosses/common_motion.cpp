/*
 * What all bosses share, part 3: motions that play without a model, the camera that follows one (boss::Util::MotionCamera),
 * and three small parts that move a number, a position or a boss for some time.
 */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/boss_common.h"
#include "game/bosses/boss_vu.h"
#include "m2c_ee_packed.h"

/* The data of a motion, with one track for each bone or camera. */
struct MotionData {
    virtual ~MotionData();
    virtual void unknown_08();
    virtual s32 getTrackCount();                            /* 0x0C */
    virtual s32 findTrack(const simd::Octaword &name);      /* 0x10 */
    virtual void unknown_14();
    virtual f32 getLength();                                /* 0x18: seconds */
    virtual void sample(f32 time, boss_MotionKey *keys, s32 parts); /* 0x1C: 0x111 gives position, rotation and scale */
};

struct MotionHandle {
    MotionData *data;
    ~MotionHandle() { delete data; }
};

extern "C" {
extern f32 game_pictureTime;                      /* seconds per frame */
extern const void *boss_Util_MotionCamera_vtable[];

simd::Octaword Octaword_fromText(const char *text) throw();
void *getSceneManager(void);                  /* the scenes that are loaded */
void *SceneManager_getFirst(void *scenes);          /* the first one */
void *Scene_findModel(void *scene, const simd::Octaword *object); /* an object by its name */

void *getMotionTable(void) throw();          /* the table of all motions of the stage */
void *MotionTable_find(void *table, const boss_Motion *motion) throw(); /* the entry with the name of the motion */
void I3dMotionHandle_construct(MotionHandle *handle, void *entry) throw(); /* makes the data */
void *Matrix_fromQuaternion(void *out, u128 quaternion); /* its matrix */

void Entity_construct_base(void *self, const char *className, s32 size, const simd::Octaword &name, s32 kind);
void Entity_kill(void *entity);

/* what the camera of the stage does in this frame */
void boss_ControlCamera_setEye(u128 position) throw(); /* where it is */
void boss_ControlCamera_setTarget(u128 target) throw(); /* what it looks at */
void boss_ControlCamera_setViewAngle(f32 zoom) throw(); /* its zoom */
}


/* The caller deletes it. */
static inline MotionHandle *openMotion(const boss_Motion *motion)
{
    void *entry = MotionTable_find(getMotionTable(), motion);
    MotionHandle *handle = (MotionHandle *)operator new(sizeof(MotionHandle));
    I3dMotionHandle_construct(handle, entry);
    return handle;
}

extern "C" {

/* An object of the first scene by its name. */
void *boss_findSceneObject(const char *object)
{
    void *scene = SceneManager_getFirst(getSceneManager());
    simd::Octaword name = Octaword_fromText(object);
    return Scene_findModel(scene, &name);
}

static inline void setMotion(boss_Motion *self, const char *name)
{
    self->name = Octaword_fromText(name);
    self->time = 0.0f;
    self->ended = false;
}

void boss_Motion_construct_base(boss_Motion *self, const char *name)
{
    setMotion(self, name);
}

void boss_Motion_construct(boss_Motion *self, const char *name)
{
    setMotion(self, name);
}

void boss_Motion_constructEmpty_base(boss_Motion *self)
{
    setMotion(self, "");
}

void boss_Motion_constructEmpty(boss_Motion *self)
{
    setMotion(self, "");
}

/* Begins another motion. */
void boss_Motion_set(boss_Motion *self, const char *name)
{
    setMotion(self, name);
}

/* Makes the data and deletes them again. Nobody calls it. */
void boss_Motion_createAndDelete(boss_Motion *self)
{
    delete openMotion(self);
}

/* Moves the time on by one frame and returns it. At the end it is 0 again and ended is set for one frame. */
f32 boss_Motion_advance(boss_Motion *self)
{
    self->ended = false;
    MotionHandle *handle = openMotion(self);
    f32 length = handle->data->getLength();
    delete handle;
    self->time += game_pictureTime;
    if (length <= self->time) {
        self->time = 0.0f;
        self->ended = true;
    }
    return self->time;
}

s32 boss_Motion_getTrackCount(boss_Motion *self)
{
    MotionHandle *handle = openMotion(self);
    s32 count = handle->data->getTrackCount();
    delete handle;
    return count;
}

/* In seconds. */
f32 boss_Motion_getLength(boss_Motion *self)
{
    MotionHandle *handle = openMotion(self);
    f32 length = handle->data->getLength();
    delete handle;
    return length;
}

/* Where a track is now. */
u128 boss_Motion_getPosition(boss_Motion *self, s32 track)
{
    boss_MotionKey key;
    /* matching device: keep the returned vector copy on the stack. */
    volatile u128 result;
    boss_Motion_sample(self, track, &key);
    u128 value = key.position;
    result = value;
    return value;
}

WorldMatrix boss_Motion_getRotation(boss_Motion *self, s32 track)
{
    boss_MotionKey key;
    /* matching device: keep the stack copy in the delay slot of the constructor. */
    volatile u128 copy;
    WorldMatrix matrix;

    boss_Motion_sample(self, track, &key);
    u128 rotation = key.rotation;
    copy = rotation;
    Matrix_construct(&matrix);
    return *(WorldMatrix *)Matrix_fromQuaternion(&matrix, rotation);
}

u128 boss_Motion_getScale(boss_Motion *self, s32 track)
{
    boss_MotionKey key;
    /* matching device: keep the returned vector copy on the stack. */
    volatile u128 result;
    boss_Motion_sample(self, track, &key);
    u128 value = key.scale;
    result = value;
    return value;
}

static inline WorldMatrix quaternionMatrix(u128 q)
{
    WorldMatrix m;
    Matrix_construct(&m);
    return WorldMatrix(*(WorldMatrix *)Matrix_fromQuaternion(&m, q));
}

/* Position, rotation and scale of a track as one matrix. */
WorldMatrix boss_Motion_getMatrix(boss_Motion *self, s32 track)
{
    boss_MotionKey key;
    boss_Motion_sample(self, track, &key);
    u128 position = key.position;
    u128 rotation = key.rotation;
    /* matching device: preserve the scale across the calls. */
    register u128 scale asm("s1") = key.scale;
    boss_MotionKey copy;
    copy.position = position;
    copy.rotation = rotation;
    copy.scale = scale;
    return translationOf(position) * quaternionMatrix(rotation) * scaleMatrix(scale);
}

/* The number of a track by its name, for the functions above. */
s32 boss_Motion_findTrack(boss_Motion *self, const char *track)
{
    MotionHandle *handle = openMotion(self);
    s32 number = handle->data->findTrack(Octaword_fromText(track));
    delete handle;
    return number;
}

/* The place of a track at the present time. It computes all tracks of the motion for it. */
void boss_Motion_sample(boss_Motion *self, s32 track, boss_MotionKey *out)
{
    MotionHandle *handle = openMotion(self);
    boss_MotionKey *keys = new boss_MotionKey[handle->data->getTrackCount()];
    handle->data->sample(self->time, keys, 0x111);
    *out = keys[track];
    delete handle;
    delete keys;
}

static inline void constructWithMotion(boss_Util_MotionCamera *self, const char *motion, const char *track)
{
    simd::Octaword name = Octaword_fromText("MotionCamera");
    Entity_construct_base(self, "boss::Util::MotionCamera", 0xF0, name, ENTITY_SYSTEM);
    *(const void ***)self = boss_Util_MotionCamera_vtable;
    boss_Motion_construct(&self->motion, motion);
    Matrix_construct(&self->place);
    self->track = boss_Motion_findTrack(&self->motion, track);
    self->usesZoom = false;
    self->motions = 0;
    self->count = 0;
    self->index = 0;
    self->ended = false;
    self->advanced = false;
    IdentityMatrix identity = identityMatrix();
    (VuWords &)self->place.row[0] = identity.x;
    (VuWords &)self->place.row[1] = identity.y;
    (VuWords &)self->place.row[2] = identity.z;
    (VuWords &)self->place.row[3] = identity.w;
}

/* A camera that follows one track of one motion, again and again. */
void boss_Util_MotionCamera_constructOne_base(boss_Util_MotionCamera *self, const char *motion, const char *track)
{
    constructWithMotion(self, motion, track);
}

void boss_Util_MotionCamera_constructOne(boss_Util_MotionCamera *self, const char *motion, const char *track)
{
    constructWithMotion(self, motion, track);
}

static inline void constructWithList(boss_Util_MotionCamera *self, const char **motions, s32 count, const char *track)
{
    simd::Octaword name = Octaword_fromText("MotionCamera");
    Entity_construct_base(self, "boss::Util::MotionCamera", 0xF0, name, ENTITY_SYSTEM);
    *(const void ***)self = boss_Util_MotionCamera_vtable;
    boss_Motion_constructEmpty(&self->motion);
    Matrix_construct(&self->place);
    self->motions = motions;
    self->count = count;
    self->index = 0;
    self->ended = false;
    self->advanced = false;
    boss_Motion_set(&self->motion, *self->motions);
    self->track = boss_Motion_findTrack(&self->motion, track);
    self->usesZoom = false;
    IdentityMatrix identity = identityMatrix();
    (VuWords &)self->place.row[0] = identity.x;
    (VuWords &)self->place.row[1] = identity.y;
    (VuWords &)self->place.row[2] = identity.z;
    (VuWords &)self->place.row[3] = identity.w;
}

/* A camera that follows several motions one after the other. The track is looked up in the first one only: it needs the
 * same number in all of them. */
void boss_Util_MotionCamera_construct_base(boss_Util_MotionCamera *self, const char **motions, s32 count, const char *track)
{
    constructWithList(self, motions, count, track);
}

void boss_Util_MotionCamera_construct(boss_Util_MotionCamera *self, const char **motions, s32 count, const char *track)
{
    constructWithList(self, motions, count, track);
}

void boss_Util_MotionCamera_setUsesZoom(boss_Util_MotionCamera *self, s32 usesZoom)
{
    (u8 &)self->usesZoom = usesZoom;
}

/* One lane of a vector: the vector's address and the lane number. */
struct Lane {
    const u128 *const vector;
    const s32 lane;
    Lane(const u128 *v, s32 i) : vector(v), lane(i) {}
    operator f32() const;
};

inline Lane::operator f32() const
{
    u128 t;
    /* matching device: extract the selected lane with mtsab and qfsrv. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(lane * 4), "r"(*vector));
    return lowFloat(floats(t));
}

static inline Lane at(const u128 &v, s32 i) { return Lane(&v, i); }

}

static inline WorldMatrix operator*(const WorldMatrix &a, const WorldMatrix &b) { return multiplyMatrices(a, b); }

static inline VuFloats operator*(const WorldMatrix &m, VuFloats p)
{
    VuFloats t = p;
    t = __builtin_mips5900_vmulbc(15, floats(m.row[0].q), p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, floats(m.row[1].q), p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, floats(m.row[2].q), p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, floats(m.row[3].q), p, 8, t);
}

extern "C" {

/* Puts the camera where the track is; it looks along the negative Z axis of the track. At the end of a motion the next one
 * of the list begins. After the last one ended is set for one frame, and it begins again. */
void boss_Util_MotionCamera_update(boss_Util_MotionCamera *self)
{
    f32 zoom = 0.0f;
    s32 lane = 0;
    self->ended = false;
    self->advanced = false;
    WorldMatrix view = self->place * boss_Motion_getMatrix(&self->motion, self->track);
    u128 position = view.row[3].q;
    u128 target = bits(view * floats(bits(packVector(0.0f, 0.0f, -20.0f, 1.0f))));
    if (self->usesZoom) {
        u128 scale = boss_Motion_getScale(&self->motion, self->track);
        zoom = at(scale, lane);
    }
    boss_Motion_advance(&self->motion);
    boss_ControlCamera_setEye(position);
    boss_ControlCamera_setTarget(target);
    if (self->usesZoom)
        boss_ControlCamera_setViewAngle(zoom);
    self->ended = self->motion.ended;
    if (self->ended == true && self->motions != 0 && self->index < self->count - 1) {
        self->index++;
        boss_Motion_set(&self->motion, self->motions[self->index]);
        self->advanced = true;
        self->ended = false;
    }
}

/* The camera of the game takes over again. */
void boss_Util_MotionCamera_remove(boss_Util_MotionCamera *self)
{
    Entity_kill(self);
}

/* Begins the present motion again. */
void boss_Util_MotionCamera_rewind(boss_Util_MotionCamera *self)
{
    self->motion.time = 0.0f;
}

/* Where the motion stands in the world: at a boss that moved, for example. */
void boss_Util_MotionCamera_setPlace(boss_Util_MotionCamera *self, WorldMatrix place)
{
    self->place = place;
}

struct BitMatrix {
    s128 x, y, z, w;
};

/* matching device: the explicit copy keeps the working matrix and its result in separate places of the stack. */
static inline BitMatrix bitIdentity()
{
    BitMatrix m;
    Matrix_construct(&m);
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)vuUnitW));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.w = w;
    m.x = x;
    m.y = y;
    m.z = z;
    return BitMatrix(m);
}

static inline s128 scaled(s128 v, f32 factor)
{
    VuFloats r = __builtin_mips5900_vmulf(15, (VuFloats)v, factor, (VuFloats)v);
    return (s128)r;
}

/* Computes the way of this frame and slows down so that the speed is about 0 when the time is over. */
void boss_Push_update(boss_Push *self)
{
    if (self->time <= 0.0f) {
        self->time = 0.0f;
        (s128 &)self->step = 0;
        (BitMatrix &)self->turn = bitIdentity();
    } else {
        f32 frame = game_pictureTime;
        (s128 &)self->step = scaled(scaled((s128 &)self->direction, self->speed), frame);
        self->speed -= self->speed * frame / self->time;
        self->time -= frame;
    }
}

void boss_FloatSlide_update(boss_FloatSlide *self)
{
    if (self->time == 0.0f)
        return;
    self->value += self->speed * game_pictureTime;
    self->time -= game_pictureTime;
    if (self->time <= 0.0f) {
        self->time = 0.0f;
        self->speed = 0.0f;
        self->value = self->target;
    }
}

void boss_VectorSlide_update(boss_VectorSlide *self)
{
    f32 time = self->time;
    if (time != 0.0f) {
        f32 frame = game_pictureTime;
        VuFloats way;
        way = __builtin_mips5900_vmulf(15, self->speed, frame, way);
        f32 left = time - frame;
        self->time = left;
        self->value = __builtin_mips5900_vadd(15, self->value, way, self->value);
        if (left <= 0.0f) {
            (u128 &)self->speed = 0;
            self->time = 0.0f;
            (u128 &)self->value = (u128 &)self->target;
        }
    }
}

}
