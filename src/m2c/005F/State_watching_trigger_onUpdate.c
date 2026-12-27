#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

void *_Znwj(u32);
void **entities_find(const void *);
typedef struct { s128 a, b; } Name;
void Octaword_fromText(Name *, const char *);
void EntityState_changeTo(void *, void *);
void Timer_set(f32 *, f32);
void messagePipe_sendToEntity(void *, void *);
void State_spawn_item_construct(void *);
extern s128 D_0071B200; /* "Trigger" */
extern const char D_0071B3B8[];

void State_watching_trigger_onUpdate(void *arg0) {
    u8 sp[0x50] __attribute__((aligned(16)));
    void *source;
    void *object;
    void *target;
    f32 amount;
    Entity *entry;
    void *self;

    self = arg0;
    entry = entities_find(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), void **, 0x14) + 0x180);
    amount = ((TriggerPart *)entry->vtable->query(entry, D_0071B200))->value;
    amount *= 5.0f;
    target = M2C_FIELD(M2C_FIELD(self, void **, 0x14), void **, 0x14);
    Timer_set((f32 *)(sp + 0x40), amount);
    M2C_FIELD(target, f32 *, 0x650) = M2C_FIELD(sp, f32 *, 0x40);
    if (amount >= 5.0f) {
        source = M2C_FIELD(M2C_FIELD(self, void **, 0x14), void **, 0x14);
        *(Name *)sp = *(Name *)(source + 0x180);
        Octaword_fromText((Name *)(sp + 0x20), D_0071B3B8);
        messagePipe_sendToEntity(sp, sp + 0x20);
        object = _Znwj(0x60);
        State_spawn_item_construct(object);
        EntityState_changeTo(self, object);
    }
}
