#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
typedef float v4sf __attribute__((vector_size(16)));

typedef struct {
    u128 *value;
    s32 axis;
} Component;

/* Layout inferred from the angle and target updates. */
typedef struct {
    u128 pos;
    u128 target;
    f32 angle;
    f32 height;
} Camera;

typedef struct {
    s32 unk0;
    bool active;
} State;

struct Counter {
    s32 group, slot, slot2, value;
    bool hidden;
};

extern "C" {
void characterSelect_fadeOut(void);
void BoySpecPanel_draw(void *);
void GirlSpecPanel_draw(void *);
void CharacterSelectModels_draw(void *);
void Layout_setFlags(s32, s32);
void Layout_setPictureTextureFrame(s32, s32, f32);
void Layout_clearPictureFlags(s32, s32, s32);
s32 screenFade_isBusy(void);
void playerVoice_useBoy(void);
void playerVoice_useGirl(void);
void fontFiles_onPlayModeChosen(s32);
void genieSongs_select(s32);
void bgm_setVolume(s32, f32);
extern f32 game_pictureTime;
extern void *D_006477FC, *D_00647804, *D_00647808;
extern Counter *D_00647800;
extern bool D_0073B244, D_0073B245;
extern s32 D_0073B248;
extern f32 D_0073B24C;
void screenFade_toBlack(f32);
void SceneCamera_setAngle(s32, f32);
void SceneCamera_lookAt(s32, u128, u128, u128, f32);
f32 fastSin(f32);
f32 fastCos(f32);
f32 simd_Vector_get(u128, s32);
u128 simd_Vector_with(u128, s32, f32);
void simd_VectorElement_construct(Component *, u128 *, s32);
extern State D_006477F0;
extern Camera *D_006477F8;
extern s32 D_0064943C;
}

#define GET(c) simd_Vector_get(*(c).value, (c).axis)
#define SET(c, f) do { \
    f32 f_ = (f); \
    u128 *p_ = (c).value; \
    *p_ = simd_Vector_with(*p_, (c).axis, f_); \
} while (0)

typedef long long Pair __attribute__((vector_size(16)));

static inline f32 readLane(const Component &c)
{
    /* matching device: reserve t6 until the lane has been extracted. */
    register Pair scratch asm("t6");
    asm volatile("" : "=r"(scratch));
    u128 bits;
    /* matching device: preserve the shift latency when extracting a word. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(bits) : "r"(c.axis * 4), "r"(*c.value), "r"(scratch));
    f32 f;
    /* matching device: transfer the low word to the scalar register. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(bits));
    return f;
}

static inline void writeLane(const Component &c, f32 value)
{
    Pair old = (Pair)*c.value;
    /* matching device: keep the mask in t6 and free t4 after scaling the index. */
    register Pair mask asm("t6");
    /* matching device: keep just the low word of the mask. */
    asm("por %0,$0,$0\n\tlui %0,0xffff\n\tdsrl32 %0,%0,0" : "=r"(mask) : "r"(16 - c.axis * 4) : "t4");
    Pair word;
    union { f32 f; s32 i; } v;
    v.f = value;
    /* matching device: isolate the low word before the variable shift. */
    asm("pand %0,%1,%2" : "=r"(word) : "r"(v.i), "r"(mask), "r"(old));
    /* matching device: rotate the value and mask by the same lane count. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
        : "+r"(word), "+r"(mask) : "r"(16 - c.axis * 4));
    mask = __builtin_mips5900_pnor(mask, (Pair)(u128)0);
    *c.value = (u128)__builtin_mips5900_por(__builtin_mips5900_pand(old, mask), word);
}

/* Last step of the choice: darkens the screen and the music within 0.3 seconds, loads the voices of the chosen
 * character and ends the scene. */
void characterSelect_fadeOut(void)
{
    Camera *cam;
    u128 *target;
    f32 s;
    f32 c;
    s32 obj;
    /* matching device: keep the up vector in vf1 and use the VU constant in vf0. */
    register v4sf up asm("vf1");
    v4sf down;
    register v4sf zero asm("vf0");
    Component d1, a1, d2, a2, d3, a3, d4, a4;

    if (!D_006477F0.active) {
        screenFade_toBlack(0.3f);
        D_0073B24C = 0.0f;
        D_006477F0.active = true;
    }
    Counter *counter = D_00647800;
    Layout_setFlags(counter->group, 8);
    Layout_setPictureTextureFrame(counter->group, counter->slot, (f32)counter->value);
    if (counter->hidden)
        Layout_clearPictureFlags(counter->group, counter->slot2, 8);
    BoySpecPanel_draw(D_00647804);
    GirlSpecPanel_draw(D_00647808);
    cam = D_006477F8;
    target = &cam->target;
    s = -fastSin(cam->angle);
    c = -fastCos(cam->angle);
    d1.value = target;
    d1.axis = 0;
    simd_VectorElement_construct(&a1, &cam->pos, 0);
    writeLane(d1, readLane(a1) - s);
    simd_VectorElement_construct(&d2, target, 1);
    simd_VectorElement_construct(&a2, &cam->pos, 1);
    SET(d2, GET(a2));
    simd_VectorElement_construct(&d3, target, 2);
    simd_VectorElement_construct(&a3, &cam->pos, 2);
    SET(d3, GET(a3) - c);
    simd_VectorElement_construct(&d4, target, 1);
    simd_VectorElement_construct(&a4, target, 1);
    SET(d4, GET(a4) + cam->height);
    u128 look = cam->target;
    u128 pos = cam->pos;
    up = __builtin_mips5900_vsub(13, zero, zero, up);
    down = __builtin_mips5900_vsub(15, zero, zero, down);
    obj = D_0064943C;
    up = __builtin_mips5900_vaddbc(2, zero, zero, 8, up);
    down = __builtin_mips5900_vsub(15, down, up, down);
    SceneCamera_lookAt(obj, pos, look, (u128)down, 0.0f);
    SceneCamera_setAngle(obj, 60.0f);
    CharacterSelectModels_draw(D_006477FC);
    if (D_0073B24C >= 0.3f && !screenFade_isBusy()) {
        if (D_0073B245) {
            playerVoice_useBoy();
            fontFiles_onPlayModeChosen(0);
        } else {
            playerVoice_useGirl();
            fontFiles_onPlayModeChosen(1);
        }
        genieSongs_select(0);
        D_0073B244 = true;
    } else {
        D_0073B24C += game_pictureTime;
        f32 lo = 0.0f;
        /* matching device: retain zero as the first operand of max.s. */
        asm("" : "+f"(lo));
        bgm_setVolume(D_0073B248, lo >? (1.0f - D_0073B24C * 3.5f));
    }
}
