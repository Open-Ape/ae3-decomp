#include "common.h"
#include "m2c_macros.h"

typedef int v4si __attribute__((vector_size(16)));
void *_Znwj(u32);
typedef struct { s128 a, b; } Name;
Name Octaword_fromText(const char *);
void EntityState_construct_base(void *, const Name *);
void EntityState_changeTo(void *, void *);
void cosineShake_getOffset(v4si *, f32, f32);
void Timer_set(f32 *, f32);
void Timer_advance(f32 *, f32);
s32 flags_getInStage(s32);
extern u8 Draggable_VWaitingIdle_vtable;
extern const char D_00717E20[];

/* matching device: max.s */
static inline f32 EE_fmaxx(f32 a, f32 b) { f32 r; __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
/* matching device: min.s */
static inline f32 EE_fminn(f32 a, f32 b) { f32 r; __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }

void VFix_onUpdate(void *arg0) {
    Name key;
    void **object;
    f32 progress;

    Timer_advance(arg0 + 0x40, 1.0f);
    progress = M2C_FIELD(arg0, f32 *, 0x40);
    cosineShake_getOffset(M2C_FIELD(arg0, void **, 0x14) + 0x270, progress,
                  EE_fminn(EE_fmaxx(1.0f - 2.0f * progress, 0.0f), 0.2f));
    if (flags_getInStage(M2C_FIELD(arg0, s32 *, 0x14) + 0x10) == 0) {
        if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), f32 *, 0x194) < 5.0f) {
            object = _Znwj(0x50);
            key = Octaword_fromText(D_00717E20);
            EntityState_construct_base(object, &key);
            *object = &Draggable_VWaitingIdle_vtable;
            Timer_set((f32 *)(object + 16), 0.0f);
            EntityState_changeTo(arg0, object);
        }
    }
}
