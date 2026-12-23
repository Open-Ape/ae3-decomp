#include "common.h"
#include "m2c_macros.h"
/* matching device: packed EE comparison of the two halves of a name. */
#include "mmi.h"
void entities_setRunningKinds(s32);
void entities_clearRunsAlways(void);
void **getPlayer(void);
void *func_002721C4(void *, void *);
/* The wrapper forwards the second argument to the name lookup. */
void *func_0027240C(void *, const void *);
void *func_00359F44(void *, void *);
void Octaword_fromText(void *, const void *);
s32 func_00362178(const void *);
void func_0037744C(void);
void func_00388780(s32 **);
s32 func_00388858(s32 *);
void func_00441F40(void *);
void *func_00441F70(void *, void *, void *);
/* matching device: preserve the receiver in a0 at this call. */
void func_00618FF0(void *);
extern void *D_00649D60;
extern s128 D_0071DAB0;
extern s128 D_0071DDD0;
extern s128 D_0071DDE0;
extern M2C_UNK D_0071DDF0;

static inline void **player(void **obj) {
    return M2C_FIELD(*obj, void **(**)(void **, s128), 8)(obj, D_0071DAB0);
}
s32 func_006185C8(void *arg0) {
    u8 sp[0x120] __attribute__((aligned(16)));
    void *matrix;
    void *handle;
    void *item;
    void **playerObject;
    void **context;
    void **targetContext;
    void **target;
    void **firstContext, **secondContext;
    void *owner;

    handle = arg0 + 0x40;
    func_0037744C();
    M2C_FIELD(arg0, u64 *, 0x10) = (u64) (M2C_FIELD(arg0, u64 *, 0x10) + 1);
    if (func_00388858(handle)) {
        func_00388780(handle);
        return 1;
    }
    if (!M2C_FIELD(arg0, _Bool *, 0xC) && !M2C_FIELD(arg0, _Bool *, 0xD)) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 8), _Bool *, 5) = 1;
        M2C_FIELD(arg0, _Bool *, 0xC) = 1;
        return 1;
    }
    if (!M2C_FIELD(arg0, _Bool *, 0xD) && M2C_FIELD(M2C_FIELD(arg0, void **, 8), _Bool *, 5)) {
        firstContext = getPlayer();
        playerObject = player(firstContext);
        M2C_FIELD(*playerObject, void (**)(void **, s32, s32), 8)(playerObject, 1, 0);
        func_0037744C();
        return 1;
    }
    if (M2C_FIELD(arg0, u64 *, 0x10) < 2) {
        return 1;
    }
    entities_setRunningKinds(-1);
    entities_clearRunsAlways();
    secondContext = getPlayer();
    playerObject = player(secondContext);
    M2C_FIELD(*playerObject, void (**)(void **, s32, s32), 8)(playerObject, 0, 0);
    func_00618FF0(arg0);
    owner = M2C_FIELD(arg0, void **, 4);
    void *key = owner + 0xD0;
    u32 empty = 0;
    if (EQ128_ZERO(M2C_FIELD(owner, u128 *, 0xd0))) {
        empty = EQ128_ZERO(M2C_FIELD(owner, u128 *, 0xe0)) != 0;
    }
    u32 invert = empty ^ 1;
    /* matching device: retain the inverted flag before testing the key. */
    __asm__("" : "+r"(invert));
    if (invert) {
        item = func_0027240C(D_00649D60, key);
        if (item != 0) {
            func_002721C4(sp, item);
            func_00441F40((sp + 0x40));
            context = getPlayer();
            M2C_FIELD(*context, M2C_UNK (**)(void **, s128, void *), 0xC)(context, D_0071DDD0, (sp + 0x40));
            func_00441F40((sp + 0x80));
            matrix = func_00359F44((sp + 0x80), (sp + 0x40));
            func_00441F40((sp + 0xC0));
            func_00441F70((sp + 0xC0), sp, matrix);
            targetContext = getPlayer();
            target = M2C_FIELD(*targetContext, void **(**)(void **, s128), 8)(targetContext, D_0071DDE0);
            M2C_FIELD(*target, void (**)(void **, void *, s32), 8)(target, (sp + 0xC0), -1);
        }
    }
    if (M2C_FIELD(arg0, u8 *, 0xE) != 0) {
        Octaword_fromText((sp + 0x100), &D_0071DDF0);
        func_00362178((sp + 0x100));
    }
    return 0;
}
