/* matching device: -fno-delete-null-pointer-checks retains the two guarded releases. */
/* Timer and state names are inferred from the clamp and transition calls. */
#include "common.h"
#include "m2c_macros.h"
void _ZdlPv(void *);
void *_Znwj(u32);
void func_0025F5DC(void ***, s32);
typedef struct { s128 a, b; } Name;
Name func_0035AB88(const char *);
void func_00378100(void *, const Name *);
void func_003781D0(void *, void *);
void func_0037A6DC(f32 *, f32);
f32 func_0037A6E4(f32 *);
void func_0037A6EC(f32 *, f32);
void func_0037A738(f32 *, f32);
f32 func_0037A75C(f32 *, f32, f32);
void func_005D4F14(void ***);
s128 func_005D59A4(void *, f32);
extern f32 D_00635488;
extern void *D_006B4CE8;
extern void *D_006B4D20;
extern const char D_00717E18[];
extern const char D_00717E20[];

void func_005D61BC(void *self) {
    Name name;
    f32 value;
    f32 resetValue;
    f32 limit;
    f32 updatedLimit;
    f32 otherLimit;
    f32 current;
    s32 atLimit;
    s32 equal;
    s32 finished;
    void ***handle;
    void ***secondHandle;
    void ***otherHandle;
    void ***next;
    void **object;
    void **owned;
    void **secondObject;
    void **otherObject;
    void **otherOwned;
    void *state;
    void *otherState;
    void *owner;
    void *timer;
    void *otherTimer;

    atLimit = 0;
    if (M2C_FIELD(self, u8 *, 0x40) == 0) {
        state = M2C_FIELD(self, void **, 0x14);
        timer = state + 0x300;
        func_0037A738(timer, 1.0f);
        func_0037A738(state + 0x304, 1.0f);
        handle = _Znwj(4);
        func_0025F5DC(handle, M2C_FIELD(state, s32 *, 0x310));
        object = *handle;
        limit = M2C_FIELD(*object, f32 (**)(void **), 0x18)(object);
        if (handle != NULL) {
            owned = *handle;
            if (owned != NULL) {
                M2C_FIELD(*owned, void (**)(void **), 4)(owned);
            }
            _ZdlPv(handle);
        }
        func_0037A75C(timer, 0.0f, limit);
        current = func_0037A6E4(timer);
        secondHandle = _Znwj(4);
        func_0025F5DC(secondHandle, M2C_FIELD(timer, s32 *, 0x10));
        secondObject = *secondHandle;
        updatedLimit = M2C_FIELD(*secondObject, f32 (**)(void **), 0x18)(secondObject);
        func_005D4F14(secondHandle);
        _ZdlPv(secondHandle);
        equal = 1;
        if (current != updatedLimit) {
            equal = 0;
        }
        atLimit = equal & 0xFF;
    } else {
        otherState = M2C_FIELD(self, void **, 0x14);
        otherTimer = otherState + 0x300;
        func_0037A6EC(otherTimer, D_00635488);
        func_0037A738(otherState + 0x304, 1.0f);
        otherHandle = _Znwj(4);
        func_0025F5DC(otherHandle, M2C_FIELD(otherState, s32 *, 0x310));
        otherObject = *otherHandle;
        otherLimit = M2C_FIELD(*otherObject, f32 (**)(void **), 0x18)(otherObject);
        if (otherHandle != NULL) {
            otherOwned = *otherHandle;
            if (otherOwned != NULL) {
                M2C_FIELD(*otherOwned, void (**)(void **), 4)(otherOwned);
            }
            _ZdlPv(otherHandle);
        }
        func_0037A75C(otherTimer, 0.0f, otherLimit);
    }
    func_0037A6DC(&value, func_0037A6E4(M2C_FIELD(self, void **, 0x14) + 0x300));
    func_005D59A4(M2C_FIELD(self, void **, 0x14), value);
    f32 progress = func_0037A6E4(M2C_FIELD(self, void **, 0x14) + 0x304);
    finished = 1;
    if (!(progress >= 1.0f)) {
        finished = 0;
    }
    if (finished & 0xFF) {
        owner = M2C_FIELD(self, void **, 0x14);
        M2C_FIELD(owner, u8 *, 0x30C) = 0;
        func_0037A6DC(&resetValue, func_0037A6E4(owner + 0x308));
        M2C_FIELD(owner, f32 *, 0x300) = resetValue;
        next = _Znwj(0x50);
        name = func_0035AB88(D_00717E20);
        func_00378100(next, &name);
        *next = &D_006B4CE8;
        func_0037A6DC((void *)next + 0x40, 0.0f);
        func_003781D0(self, next);
    } else if (atLimit != 0) {
        next = _Znwj(0x50);
        name = func_0035AB88(D_00717E18);
        func_00378100(next, &name);
        *next = &D_006B4D20;
        func_0037A6DC((void *)next + 0x40, 0.0f);
        func_003781D0(self, next);
    }
}
