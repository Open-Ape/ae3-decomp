/* matching device: -mvu0-use-vf1-vf31 enables the vector reductions. */
#include "common.h"
#include "m2c_macros.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
/* matching device: the hardware unit vector is constant. */
register v4sf vz asm("vf0");

/* Layout inferred from the name constructor and track sample call. */
typedef struct { s128 a, b; } Name;
typedef void (*Sample)(void **, s128 *, s32, f32);

void _ZdlPv(void *);
void *_Znwj(u32);
void I3dMotionHandle_construct(void ***, s32);
Name Octaword_fromText(const char *);
void EntityState_construct_base(void *, const Name *);
void EntityState_changeTo(void *, void *);
void *EntityTransform_makeMatrix(void *);
void cosineShake_getOffset(v4si *, f32, f32);
void Timer_set(f32 *, f32);
f32 Timer_get(f32 *);
void Timer_advance(f32 *, f32);
u8 RequestFlag_take(u8 *);
void playSoundIfNamed(const Name *);
void I3dMotionHandle_destruct(void ***);
s128 DraggableEntity_getPathPosition(void *, f32);
extern void *VDragging_vtable, *Draggable_VFalling_vtable;
extern const Name D_00717E50;
extern const char D_00717E70[], D_00717E80[];

static inline f32 clampWeight(f32 v)
{
    /* matching device: use the EE scalar maximum and minimum. */
    __asm__("max.s %0,%1,%2" : "=f"(v) : "f"(v), "f"(0.0f));
    /* matching device: clamp the upper bound without branching. */
    __asm__("min.s %0,%1,%2" : "=f"(v) : "f"(v), "f"(0.2f));
    return v;
}

static inline v4sf sumXYZ(v4sf v)
{
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    return __builtin_mips5900_vaddbc(15, v, v, 4, v);
}

static inline f32 inverseLength(v4sf squared)
{
    return __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, squared, 1));
}

static inline f32 getX(v4sf v)
{
    union { s32 i; f32 f; } x;
    /* matching device: extract the low word before moving it to the FPU. */
    __asm__("sll %0,%1,0" : "=r"(x.i) : "r"((s128)v));
    return x.f;
}

/* Waits for the player to push along the path: rocks the object, then starts to move it after 0.3 seconds; lets it
 * fall if it hangs above the ground, except with the setting halloween. */
void Draggable_VWaitingIdle_onUpdate(void *self)
{
    /* matching device: retain the state in s3 over the virtual call. */
    register u8 *state asm("s3") = self;
    Name name;
    s128 frame[3];
    /* matching device: preserve the sampled position copy in the stack frame. */
    volatile s128 saved;
    f32 sampleTime, startTime, reset;
    /* matching device: save all four lanes of the direction across calls. */
    register s128 direction asm("s2");

    u8 *initial = M2C_FIELD(self, u8 **, 0x14);
    /* matching device: keep the state live after reading the body. */
    __asm__("" : "+r"(state));
    if (!initial[0x144] && M2C_FIELD(initial, f32 *, 0x338) > 0.0f) {
        void **node = _Znwj(0x40);
        name = Octaword_fromText(D_00717E70);
        EntityState_construct_base(node, &name);
        *node = &Draggable_VFalling_vtable;
        EntityState_changeTo(state, node);
        return;
    }
    if (RequestFlag_take(initial + 0x260)) {
        u8 *body = M2C_FIELD(state, u8 **, 0x14);
        v4sf target = (v4sf)M2C_FIELD(body, s128 *, 0x2F0);
        v4sf origin = (v4sf)M2C_FIELD(body, s128 *, 0x30);
        v4sf diff = __builtin_mips5900_vsub(15, target, origin, target);
        v4sf sum = sumXYZ(__builtin_mips5900_vmul(15, diff, diff, diff));
        direction = (s128)__builtin_mips5900_vmulf(15, diff, inverseLength(sum), diff);

        Timer_set(&sampleTime, 0.5f);
        void ***handle = _Znwj(4);
        I3dMotionHandle_construct(handle, M2C_FIELD(body, s32 *, 0x190));
        void **track = *handle;
        M2C_FIELD(*track, Sample *, 0x1C)(track, frame, 0x111, sampleTime);
        I3dMotionHandle_destruct(handle);
        _ZdlPv(handle);
        /* matching device: carry the whole position in s0 across the second sample. */
        register s128 pos asm("s0") = frame[0];
        saved = pos;
        Timer_set(&startTime, 0.0f);
        s128 other = DraggableEntity_getPathPosition(body, startTime);
        /* matching device: defer the transfer of the saved position until the call returns. */
        __asm__("" : "+r"(pos));
        /* matching device: transfer the second sample to vf1 first. */
        register v4sf sampled asm("vf1") = (v4sf)other;
        /* matching device: use vf2 for the saved position. */
        register v4sf start asm("vf2") = (v4sf)pos;
        v4sf delta = __builtin_mips5900_vsub(15, start, sampled, sampled);
        /* matching device: reserve vf3 for the unmodified displacement. */
        register v4sf keep asm("vf3");
        /* matching device: preserve all lanes before squaring them. */
        __asm__("vmove.xyzw %0,%1" : "=j"(keep) : "j"(delta));
        v4sf squared = sumXYZ(__builtin_mips5900_vmul(15, delta, delta, delta));
        f32 inv = inverseLength(squared);
        /* matching device: reuse vf1 for the normalized displacement. */
        register v4sf unit asm("vf1") = __builtin_mips5900_vmulf(15, keep, inv, squared);
        v4sf scale = (v4sf)direction;
        /* matching device: keep vf2 and vf3 live so the saved direction enters vf4. */
        __asm__("" : "+j"(scale) : "j"(unit), "j"(start), "j"(keep));
        f32 dot = getX(sumXYZ(__builtin_mips5900_vmul(15, scale, unit, unit)));
        f32 magnitude;
        /* matching device: take the absolute value before loading the threshold. */
        __asm__("abs.s %0,%1" : "=f"(magnitude) : "f"(dot));
        if (magnitude > 0.70710677f) {
            f32 *timer = (f32 *)(state + 0x40);
            Timer_advance(timer, 1.0f);
            f32 weight = clampWeight(1.0f - 2.0f * Timer_get(timer));
            v4si *out = (v4si *)(M2C_FIELD(state, u8 **, 0x14) + 0x270);
            cosineShake_getOffset(out, Timer_get(timer), weight);
            EntityTransform_makeMatrix(M2C_FIELD(state, u8 **, 0x14) + 0x270);
            if (Timer_get(timer) > 0.3f) {
                s8 positive = 1;
                name = D_00717E50;
                playSoundIfNamed(&name);
                void **node = _Znwj(0x50);
                if (!(dot > 0.0f))
                    positive = 0;
                name = Octaword_fromText(D_00717E80);
                EntityState_construct_base(node, &name);
                M2C_FIELD(node, s8 *, 0x40) = positive;
                *node = &VDragging_vtable;
                EntityState_changeTo(state, node);
            }
        }
    } else {
        Timer_set(&reset, 0.0f);
        M2C_FIELD(state, f32 *, 0x40) = reset;
    }
}
