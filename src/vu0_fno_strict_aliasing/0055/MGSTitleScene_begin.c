/* matching device: -fno-strict-aliasing keeps the object load after the name stores. */
#include "common.h"
#include "game/mgs/MGSTitleScene.h"

/* matching device: -mvu0-use-vf1-vf31 enables the masked VU0 operations and constant. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
/* matching device: bind the architectural VU constant. */
register Vec zeroOne asm("vf0");

static inline Words pair(f32 lo, f32 hi)
{
    Words result;
    /* matching device: pack two scalar low words before combining the two halves. */
    asm("ppacw %0,%2,%1" : "=r"(result) : "r"(lo), "r"(hi));
    return result;
}

static inline Vec unitY(void)
{
    Vec axis;
    /* matching device: write XZW and Y separately before reading the completed axis. */
    asm("" : "=j"(axis));
    axis = __builtin_mips5900_vsub(13, zeroOne, zeroOne, axis);
    return __builtin_mips5900_vaddbc(2, zeroOne, zeroOne, 8, axis);
}

struct Name { u128 a, b; };

typedef struct Name Name;
void *_Znwj(u32);
void textFiles_add(Name, void *, void *);
void SceneCamera_setAngle(void *, f32);
void SceneCamera_lookAt(void *, u128, u128, u128, f32);
void StaticDataBuffer_load(s32, Name *, s32);
void stageFiles_loadDirectory(const char *);
void screenFade_toBlack(f32);
void stickInputs_initialize(void);
void PlayStatusBackup_construct(void *);
void Scene_addDefaultLights(void *);
void *getSceneManager(void);
void *SceneManager_create(void *, void *);
void *SceneManager_getFirst(void *);
_Bool spriteLayers_create(s32, s32, s32);
u8 *mgsHintScreen_create(s32, s32, s32);
void *mgsTasks_create(void);
s32 mgsCodecScreen_create(void *, Name *, s32);
u8 *mgsSaveScreen_create(s32, s32);
s32 mgsSpecialScreen_create(void *, s32);
u8 *mgsTitleScreen_create(s32);
Name Octaword_fromText(const char *);
#ifdef VERSION_SCPS_15096
void mgsSoundSlot_load(void);
#else
void mgsSounds_load(void);
#endif
void stageSounds_loadForArea(Name *);
void MemoryManager_pushGroup(const char *);
extern void *D_0064943C;
extern s32 playerDataBuffer;
extern const char D_00701270[], D_007012E0[], D_007012E8[], D_007012F8[];
extern const Name D_00701280, D_007012A0, D_007012C0;
extern void *D_0072D4D0;
extern s8 D_0072D4D8;

/* Builds the title screen: saves the state of the main game, loads files and texts, makes sprite layers, menus and
 * camera. */
void MGSTitleScene_begin(MGSTitleScene *self)
{
    Name name;
#ifdef VERSION_SCPS_15096
    mgsSoundSlot_load();
#else
    mgsSounds_load();
#endif
    name = Octaword_fromText(D_007012E0);
    stageSounds_loadForArea(&name);
    MemoryManager_pushGroup(D_007012E8);
    if (!D_0072D4D8) {
        D_0072D4D8 = 1;
        D_0072D4D0 = 0;
    }
    if (!D_0072D4D0) {
        void *p = _Znwj(8);
        PlayStatusBackup_construct(p);
        D_0072D4D0 = p;
    }

    stageFiles_loadDirectory(D_007012F8);
    /* matching device: read the handle before copying the name to the stack. */
    s32 handle = *(volatile s32 *)&playerDataBuffer;
    name = D_00701280;
    StaticDataBuffer_load(handle, &name, 0);
    name = Octaword_fromText(D_00701270);
    textFiles_add(name, 0, 0);
    name = D_007012A0;
    /* matching device: keep the returned group in v0 until a1 holds the name address. */
    register void *g asm("v0") = getSceneManager();
    /* matching device: pass the same name address in a1. */
    register Name *n asm("a1") = &name;
    /* matching device: keep the group and name live together before the call. */
    asm("" : "+r"(g) : "r"(n));
    SceneManager_create(g, n);
    screenFade_toBlack(0.0f);
    spriteLayers_create(27, 32, 64);
    spriteLayers_create(23, 8, 8);
    spriteLayers_create(33, 8, 64);
    stickInputs_initialize();
    self->object = mgsTasks_create();
    mgsTitleScreen_create((s32)self->object);
    self->unknown_14 = mgsHintScreen_create((s32)self->object, 0, 7);
    name = D_007012C0;
    self->id = mgsCodecScreen_create(self->object, &name, 0);
    self->unknown_18 = mgsSpecialScreen_create(self->object, 0);
    self->unknown_1C = mgsSaveScreen_create((s32)self->object, 0);
    Scene_addDefaultLights(SceneManager_getFirst(getSceneManager()));

    Vec y = unitY();
    Vec zero = __builtin_mips5900_vsub(15, zeroOne, zeroOne, zeroOne);
    Vec up = __builtin_mips5900_vsub(15, zero, y, zero);
    Words xy = pair(0.0f, 6.0f);
    Words eye = __builtin_mips5900_ppacw(pair(23.0f, 1.0f), xy);
    Words target = __builtin_mips5900_ppacw(pair(0.0f, 0.0f), xy);
    SceneCamera_lookAt(D_0064943C, (u128)eye, (u128)target, (u128)up, 0.0f);
    SceneCamera_setAngle(D_0064943C, 60.0f);
}
