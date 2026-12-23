#include "m2c_ee_packed.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

void **entities_find_0020B130(const void *);
void func_0027EFE4(void *, const void *);
void *func_00280190(void *, const void *);
void *func_00281870(void);
void *func_0028197C(void *, const void *);
QuadwordPair Octaword_fromText(const char *);
s32 func_0037CB20(s32, const void *, void *);
void **func_0037D348(void);
s32 MessagePipe_takeText(s32, const char *);
void func_005D9B64(void *);
void func_005DA948(void *, void *, void *, void *, f32);
extern f32 D_00635488;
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
void FogHandlerEntity_update(void *self)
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
    void **lookup;
    void *entry;
    void *row;

    state = M2C_FIELD(self, u8 *, 0x350);
    if (state == 0) {
        if (MessagePipe_takeText(M2C_FIELD(M2C_FIELD(self, void **, 0), s32 (**)(void *, s128), 8)(self, D_00718330), D_00718350) != 0) {
            M2C_FIELD(self, _Bool *, 0x350) = 1U;
            return;
        }
        i = 0;
        if (state < (u32) M2C_FIELD(self, u32 *, 0x340)) {
            row = self + 0x90;
            do {
                table = func_00281870();
                key = Octaword_fromText(D_00718310);
                entry = func_00280190(func_0028197C(table, &key), row);
                if (entry != NULL) {
                    M2C_FIELD(entry, s8 *, 0x34) = (s8) (M2C_FIELD(self, u8 *, 0x5C) == 0);
                }
                row += 0x20;
                i += 1;
            } while (i < (u32) M2C_FIELD(self, u32 *, 0x340));
        }

        left = entities_find_0020B130(self + 0x290);
        right = entities_find_0020B130(self + 0x2D0);
        if (!left || !right) {
            return;
        }

        property = D_00718300;
        leftValue = M2C_FIELD(M2C_FIELD(*left, void *(**)(void **, s128), 8)(left, property), f32 *, 0x10);
        limit = maximum((f32) M2C_FIELD(M2C_FIELD(*right, void *(**)(void **, s128), 8)(right, property), f32 *, 0x10), leftValue);

        func_005D9B64(start);
        func_005D9B64(end);
        firstLookup = func_0037D348();
        service = D_00718340;
        s32 slot0 = M2C_FIELD(*firstLookup, s32 (**)(void **, s128), 8)(firstLookup, service);
        key = M2C_FIELD(self, QuadwordPair *, 0x2B0);
        haveLeft = func_0037CB20(slot0, &key, start);
        secondLookup = func_0037D348();
        s32 slot1 = M2C_FIELD(*secondLookup, s32 (**)(void **, s128), 8)(secondLookup, service);
        key = M2C_FIELD(self, QuadwordPair *, 0x2F0);
        haveRight = func_0037CB20(slot1, &key, end);
        if (!haveLeft || !haveRight) {
            return;
        }

        func_005DA948(&result, self, start, end, limit);
        source = func_00281870();
        key = Octaword_fromText(D_00718310);
        func_0027EFE4(func_0028197C(source, &key), &result);
        z = lowWord(m2c_ee_pcpyud(result.xyz, 0));
        rotated = m2c_ee_prot3w(result.xyz);
        M2C_FIELD(self, s32 *, 0x380) = lowWord(result.xyz);
        y = lowWord(rotated);
        M2C_FIELD(self, s32 *, 0x384) = y;
        M2C_FIELD(self, s32 *, 0x388) = z;
        M2C_FIELD(self, f32 *, 0x38C) = result.values[0];
        M2C_FIELD(self, f32 *, 0x394) = result.values[1];
        M2C_FIELD(self, f32 *, 0x390) = result.values[2];
        M2C_FIELD(self, f32 *, 0x398) = result.values[3];
    } else if (state == 1) {
        func_005D9B64(end);
        lookup = func_0037D348();
        s32 slot2 = M2C_FIELD(*lookup, s32 (**)(void **, s128), 8)(lookup, D_00718340);
        key = M2C_FIELD(self, QuadwordPair *, 0x310);
        func_0037CB20(slot2, &key, end);
        elapsed = M2C_FIELD(self, f32 *, 0x3A0) + D_00635488;
        M2C_FIELD(self, f32 *, 0x3A0) = elapsed;
        func_005DA948(&result, self, self + 0x360, end, minimum((f32) (elapsed / M2C_FIELD(self, f32 *, 0x330)), 1.0f));
        target = func_00281870();
        key = Octaword_fromText(D_00718310);
        func_0027EFE4(func_0028197C(target, &key), &result);
    }
}
