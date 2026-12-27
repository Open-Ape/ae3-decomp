/* matching device: -fno-delete-null-pointer-checks retains the two guarded releases. */
/* Timer and state names are inferred from the clamp and transition calls. */
#include "common.h"
#include "m2c_macros.h"
void _ZdlPv(void *);
void *_Znwj(u32);
void I3dMotionHandle_construct(void ***, s32);
typedef struct { s128 a, b; } Name;
Name Octaword_fromText(const char *);
void EntityState_construct_base(void *, const Name *);
void EntityState_changeTo(void *, void *);
void Timer_set(f32 *, f32);
f32 Timer_get(f32 *);
void Timer_subtract(f32 *, f32);
void Timer_advance(f32 *, f32);
f32 Timer_clamp(f32 *, f32, f32);
void I3dMotionHandle_destruct(void ***);
s128 DraggableEntity_placeOnPath(void *, f32);
extern f32 game_pictureTime;
extern void *Draggable_VWaitingIdle_vtable;
extern void *VFix_vtable;
extern const char D_00717E18[];
extern const char D_00717E20[];

void VDragging_onUpdate(void *self) {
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
        Timer_advance(timer, 1.0f);
        Timer_advance(state + 0x304, 1.0f);
        handle = _Znwj(4);
        I3dMotionHandle_construct(handle, M2C_FIELD(state, s32 *, 0x310));
        object = *handle;
        limit = M2C_FIELD(*object, f32 (**)(void **), 0x18)(object);
        if (handle != NULL) {
            owned = *handle;
            if (owned != NULL) {
                M2C_FIELD(*owned, void (**)(void **), 4)(owned);
            }
            _ZdlPv(handle);
        }
        Timer_clamp(timer, 0.0f, limit);
        current = Timer_get(timer);
        secondHandle = _Znwj(4);
        I3dMotionHandle_construct(secondHandle, M2C_FIELD(timer, s32 *, 0x10));
        secondObject = *secondHandle;
        updatedLimit = M2C_FIELD(*secondObject, f32 (**)(void **), 0x18)(secondObject);
        I3dMotionHandle_destruct(secondHandle);
        _ZdlPv(secondHandle);
        equal = 1;
        if (current != updatedLimit) {
            equal = 0;
        }
        atLimit = equal & 0xFF;
    } else {
        otherState = M2C_FIELD(self, void **, 0x14);
        otherTimer = otherState + 0x300;
        Timer_subtract(otherTimer, game_pictureTime);
        Timer_advance(otherState + 0x304, 1.0f);
        otherHandle = _Znwj(4);
        I3dMotionHandle_construct(otherHandle, M2C_FIELD(otherState, s32 *, 0x310));
        otherObject = *otherHandle;
        otherLimit = M2C_FIELD(*otherObject, f32 (**)(void **), 0x18)(otherObject);
        if (otherHandle != NULL) {
            otherOwned = *otherHandle;
            if (otherOwned != NULL) {
                M2C_FIELD(*otherOwned, void (**)(void **), 4)(otherOwned);
            }
            _ZdlPv(otherHandle);
        }
        Timer_clamp(otherTimer, 0.0f, otherLimit);
    }
    Timer_set(&value, Timer_get(M2C_FIELD(self, void **, 0x14) + 0x300));
    DraggableEntity_placeOnPath(M2C_FIELD(self, void **, 0x14), value);
    f32 progress = Timer_get(M2C_FIELD(self, void **, 0x14) + 0x304);
    finished = 1;
    if (!(progress >= 1.0f)) {
        finished = 0;
    }
    if (finished & 0xFF) {
        owner = M2C_FIELD(self, void **, 0x14);
        M2C_FIELD(owner, u8 *, 0x30C) = 0;
        Timer_set(&resetValue, Timer_get(owner + 0x308));
        M2C_FIELD(owner, f32 *, 0x300) = resetValue;
        next = _Znwj(0x50);
        name = Octaword_fromText(D_00717E20);
        EntityState_construct_base(next, &name);
        *next = &Draggable_VWaitingIdle_vtable;
        Timer_set((void *)next + 0x40, 0.0f);
        EntityState_changeTo(self, next);
    } else if (atLimit != 0) {
        next = _Znwj(0x50);
        name = Octaword_fromText(D_00717E18);
        EntityState_construct_base(next, &name);
        *next = &VFix_vtable;
        Timer_set((void *)next + 0x40, 0.0f);
        EntityState_changeTo(self, next);
    }
}
