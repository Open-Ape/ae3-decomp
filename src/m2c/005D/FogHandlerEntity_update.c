#include "m2c_ee_packed.h"
#include "m2c_macros.h"
#include "quadword_pair.h"
#include "game/entity/parts.h"
#include "game/entity/FogHandlerEntity.h"

void **entities_find(const void *);
void Scene_setFog(void *, const void *);
void *Scene_findModel(void *, const void *);
void *getSceneManager(void);
void *SceneManager_find(void *, const void *);
QuadwordPair Octaword_fromText(const char *);
s32 FogParamHolder_find(s32, const void *, void *);
void **getTrapSingle(void);
s32 MessagePipe_takeText(s32, const char *);
void FogParam_construct(void *);
void FogHandlerEntity_blendFog(void *, void *, void *, void *, f32);
extern f32 game_pictureTime;
extern s128 D_00718300, D_00718330, D_00718340;
extern char D_00718310[], D_00718350[];

static inline f32 maximum(f32 a, f32 b)
{
    f32 r;
    /* matching device: combine the two values with the EE scalar maximum. */
    __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 minimum(f32 a, f32 b)
{
    f32 r;
    /* matching device: clamp the interpolation with the EE scalar minimum. */
    __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline s32 lowWord(s128 a)
{
    s32 r;
    /* matching device: copy the low word of the packed vector. */
    __asm__("sll %0,%1,0" : "=r"(r) : "r"(a));
    return r;
}

/* Inferred from three key lookups and the seven fields copied from the result. */
void FogHandlerEntity_update(FogHandlerEntity *self)
{
    QuadwordPair key;
    s128 start[4], end[4];
    struct { s128 xyz; f32 values[4]; } result;
    f32 elapsed;
    f32 leftValue;
    f32 limit;
    s128 property;
    s128 service;
    s128 rotated;
    void *table;
    void *source;
    void *target;
    s32 haveLeft;
    s32 z;
    s32 y;
    s32 haveRight;
    u32 i;
    u8 state;
    void **left;
    void **right;
    void **firstLookup;
    void **secondLookup;
    Entity *lookup;
    void *entry;
    void *row;

    state = *(u8 *)&self->cleared;
    if (state == 0) {
        if (MessagePipe_takeText(M2C_FIELD(*(void **)&self->vtable, s32 (**)(void *, s128), 8)(self, D_00718330), D_00718350) != 0) {
            *(_Bool *)&self->cleared = 1U;
            return;
        }
        i = 0;
        if (state < (u32) *(u32 *)&self->partCount) {
            row = &self->settings.parts[0];
            do {
                table = getSceneManager();
                key = Octaword_fromText(D_00718310);
                entry = Scene_findModel(SceneManager_find(table, &key), row);
                if (entry != NULL) {
                    M2C_FIELD(entry, s8 *, 0x34) = (s8) (M2C_FIELD(self, u8 *, 0x5C) == 0);
                }
                row += 0x20;
                i += 1;
            } while (i < (u32) *(u32 *)&self->partCount);
        }

        left = entities_find(&self->settings.firstTrigger);
        right = entities_find(&self->settings.secondTrigger);
        if (!left || !right) {
            return;
        }

        property = D_00718300;
        leftValue = M2C_FIELD(M2C_FIELD(*left, void *(**)(void **, s128), 8)(left, property), f32 *, 0x10);
        limit = maximum((f32) M2C_FIELD(M2C_FIELD(*right, void *(**)(void **, s128), 8)(right, property), f32 *, 0x10), leftValue);

        FogParam_construct(start);
        FogParam_construct(end);
        firstLookup = getTrapSingle();
        service = D_00718340;
        s32 slot0 = M2C_FIELD(*firstLookup, s32 (**)(void **, s128), 8)(firstLookup, service);
        key = *(QuadwordPair *)&self->settings.firstFog;
        haveLeft = FogParamHolder_find(slot0, &key, start);
        secondLookup = getTrapSingle();
        s32 slot1 = M2C_FIELD(*secondLookup, s32 (**)(void **, s128), 8)(secondLookup, service);
        key = *(QuadwordPair *)&self->settings.secondFog;
        haveRight = FogParamHolder_find(slot1, &key, end);
        if (!haveLeft || !haveRight) {
            return;
        }

        FogHandlerEntity_blendFog(&result, self, start, end, limit);
        source = getSceneManager();
        key = Octaword_fromText(D_00718310);
        Scene_setFog(SceneManager_find(source, &key), &result);
        z = lowWord(m2c_ee_pcpyud(result.xyz, 0));
        rotated = m2c_ee_prot3w(result.xyz);
        *(s32 *)&self->fog.f20 = lowWord(result.xyz);
        y = lowWord(rotated);
        *(s32 *)&self->fog.f24 = y;
        *(s32 *)&self->fog.f28 = z;
        self->fog.f2C = result.values[0];
        self->fog.f34 = result.values[1];
        self->fog.f30 = result.values[2];
        self->fog.f38 = result.values[3];
    } else if (state == 1) {
        FogParam_construct(end);
        lookup = getTrapSingle();
        s32 slot2 = lookup->vtable->query(lookup, D_00718340);
        key = *(QuadwordPair *)&self->settings.clearFog;
        FogParamHolder_find(slot2, &key, end);
        elapsed = self->clearTime + game_pictureTime;
        self->clearTime = elapsed;
        FogHandlerEntity_blendFog(&result, self, &self->fog.name, end, minimum((f32) (elapsed / self->settings.clearTime), 1.0f));
        target = getSceneManager();
        key = Octaword_fromText(D_00718310);
        Scene_setFog(SceneManager_find(target, &key), &result);
    }
}
