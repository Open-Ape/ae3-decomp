#include "common.h"

/* matching device: enable VU0 operations with -mvu0-use-vf1-vf31. */
typedef float v4sf __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

struct Vec4;

/* A reference to one lane of a vector. */
struct Lane {
    Vec4 *const vector;
    const s32 index;
    Lane(Vec4 *v, s32 i) : vector(v), index(i) {}
    operator f32() const;
    f32 shared() const;
    void set(f32 value) const;
    void operator=(f32 value) const;
};

struct Vec4 {
    u128 q;
    Vec4() {}
    explicit Vec4(u128 v) { q = v; }
    Lane operator[](s32 i) { return Lane(this, i); }
};

struct Matrix { Vec4 x, y, z, w; };

struct Actor {
    u8 pad0[0x23C];
    f32 scale;
    u8 pad240[0x20];
    Vec4 position;
};

struct Event { virtual ~Event(); };

struct Hit {
    u8 pad0[0x2C];
    bool hit;
    u8 pad2D[3];
};

/* A camera that keeps the current actor in view and tries the other one when the view is blocked. */
struct FollowCamera {
    u8 pad0[0xC50];
    Vec4 eye, target;
    s32 current;
    u8 padC74[0xC];
    Vec4 eyeOffset, targetOffset;
    u8 padCA0[0x10];
    Actor *actor[2];
    u8 padCB8[0x18];
    Matrix world;
};

extern "C" {
extern void *D_0064943C;
s32 Task_getStep(Event *);
f32 ApeFistChar_getOpponentDistance(Actor *);
f32 simd_Vector_get(u128, s32);
u128 simd_Vector_with(u128, s32, f32);
void LineHit_constructAnyRadius(Hit *, u128, u128, void *, f32, s32, s32);
void SceneCamera_lookAt(void *, u128, u128, u128, f32);
}

inline Lane::operator f32() const
{
    u128 t;
    /* matching device: keep the shift latency before extracting a lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(vector->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

/* The first lane update is expanded in place; the others, and the plain copies, call the shared code. */
inline f32 Lane::shared() const { return simd_Vector_get(vector->q, index); }
inline void Lane::operator=(f32 value) const { vector->q = simd_Vector_with(vector->q, index, value); }

inline u128 setLane(u128 q, s32 index, f32 value)
{
    index *= 4;
    s32 shift = 16 - index;
    Pair mask = (Pair)(u128)0xFFFFFFFF;
    Pair word;
    /* matching device: isolate the low word of the scalar. */
    asm("pand %0,%1,%2" : "=r"(word) : "r"(value), "r"(mask));
    /* matching device: keep the shift latency and rotate the word and the mask into the lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
        : "+r"(word), "+r"(mask) : "r"(shift));
    mask = __builtin_mips5900_pnor(mask, (Pair)(u128)0);
    return (u128)__builtin_mips5900_por(__builtin_mips5900_pand((Pair)q, mask), word);
}

inline void Lane::set(f32 value) const { vector->q = setLane(vector->q, index, value); }

static inline Vec4 operator+(const Vec4 &a, const Vec4 &b)
{
    v4sf o;
    o = __builtin_mips5900_vadd(15, (v4sf)a.q, (v4sf)b.q, o);
    return Vec4((u128)o);
}

/* Takes a point from the space of the camera to the world. */
static inline u128 toWorld(FollowCamera *self, Vec4 p)
{
    v4sf t, o;
    t = __builtin_mips5900_vmulbc(15, (v4sf)self->world.x.q, (v4sf)p.q, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, (v4sf)self->world.y.q, (v4sf)p.q, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (v4sf)self->world.z.q, (v4sf)p.q, 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, (v4sf)self->world.w.q, (v4sf)p.q, 8, o);
    return (u128)o;
}

/* Updates the camera and sends the view. The event kind selects the first placement, the follow step or the
   release of the event object. */
extern "C" void ApeFistGameMain_runCamera(FollowCamera *self, Event *event)
{
    switch (Task_getStep(event)) {
    case 0: {
        Vec4 pos = self->actor[0]->position;
        f32 height = ApeFistChar_getOpponentDistance(self->actor[0]) - 16.0f;
        self->eye[0].set(pos[0] + self->eyeOffset[0] + ApeFistChar_getOpponentDistance(self->actor[0]) * 0.5f);
        height *= 0.8f;
        height += 30.0f;
        self->eye[1] = self->targetOffset[1] + height * self->eyeOffset[1];
        self->eye[2] = self->targetOffset[2] + height * self->eyeOffset[2];
        self->target[0] = pos[0] + self->targetOffset[0] + ApeFistChar_getOpponentDistance(self->actor[0]) * 0.5f;
        self->target[1] = self->targetOffset[1].shared();
        self->target[2] = self->targetOffset[2].shared();
        break;
    }
    case 1: {
        Vec4 pos = self->actor[self->current]->position;
        self->eye[0] = pos[0] + self->eyeOffset[0] * self->actor[self->current]->scale;
        self->eye[1] = self->eyeOffset[1].shared();
        self->eye[2] = pos[2] + self->eyeOffset[2] * self->actor[self->current]->scale;
        pos = self->actor[self->current]->position + self->targetOffset;
        self->target[0] = pos[0] + ApeFistChar_getOpponentDistance(self->actor[self->current]) * self->actor[self->current]->scale * 0.5f
                        + self->targetOffset[0] * self->actor[self->current]->scale;
        self->target[1] = self->targetOffset[1].shared();
        self->target[2] = pos[2] + self->targetOffset[2] * self->actor[self->current]->scale;

        Hit hit;
        LineHit_constructAnyRadius(&hit, toWorld(self, self->target), toWorld(self, self->eye), 0, 0.0f, 0, 0);
        if (hit.hit) {
            s32 other = 1 - self->current;
            pos = self->actor[other]->position;
            self->eye[0] = pos[0] + self->eyeOffset[0] * self->actor[other]->scale;
            self->eye[1] = self->eyeOffset[1].shared();
            self->eye[2] = pos[2] + self->eyeOffset[2] * self->actor[other]->scale;
            pos = self->actor[other]->position + self->targetOffset;
            self->target[0] = pos[0] + ApeFistChar_getOpponentDistance(self->actor[other]) * self->actor[other]->scale * 0.5f
                            + self->targetOffset[0] * self->actor[other]->scale;
            self->target[1] = self->targetOffset[1].shared();
            self->target[2] = pos[2] + self->targetOffset[2] * self->actor[other]->scale;
        }
        break;
    }
    case 2:
        delete event;
        break;
    }

    /* matching device: construct negative Y from the vf0 constant. */
    register v4sf zero asm("vf0");
    void *camera = D_0064943C;
    v4sf up, down;
    up = __builtin_mips5900_vsub(13, zero, zero, up);
    down = __builtin_mips5900_vsub(15, zero, zero, down);
    up = __builtin_mips5900_vaddbc(2, zero, zero, 8, up);
    down = __builtin_mips5900_vsub(15, down, up, down);
    SceneCamera_lookAt(camera, toWorld(self, self->eye), toWorld(self, self->target), (u128)down, 0.0f);
}
