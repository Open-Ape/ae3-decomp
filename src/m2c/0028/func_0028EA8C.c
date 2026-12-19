/* Free the object in slot idx: clear every other slot that shares it, destroy it and empty the slot.
   A slot that is empty or still has an id is only reset. */
#include "common.h"

typedef struct {
    void *objs[32];
    u8 pad80[0x100];
    s32 ids[32];
} Slots28EA8C;

typedef struct {
    s32 unk0;
    Slots28EA8C slots;
} Mgr28EA8C;

void func_0038D4FC(void *obj);
void _ZdlPv(void *ptr);

/* matching device: slot addresses are formed as index * 4 + base in integer arithmetic, which gives
   the retail operand order of the address additions */
static inline void **Slots28EA8C_obj(Slots28EA8C *s, s32 i)
{
    return (void **)((u32)i * 4 + (u32)s);
}

static inline s32 *Slots28EA8C_id(Slots28EA8C *s, s32 i)
{
    return (s32 *)((u32)i * 4 + (u32)s + 0x180); /* 0x180: offset of ids */
}

void func_0028EA8C(Mgr28EA8C *self, s32 idx)
{
    s32 i;
    void *obj;

    if (*Slots28EA8C_obj(&self->slots, idx) != NULL && *Slots28EA8C_id(&self->slots, idx) == -1) {
        Slots28EA8C *s = &self->slots;

        for (i = 0; i < 32; i++) {
            if (idx != i && s->objs[i] == *Slots28EA8C_obj(&self->slots, idx)) {
                s->objs[i] = NULL;
            }
        }
        func_0038D4FC(*Slots28EA8C_obj(&self->slots, idx));
        obj = *Slots28EA8C_obj(&self->slots, idx);
        if (obj != NULL) {
            func_0038D4FC(obj);
            _ZdlPv(obj);
        }
        *Slots28EA8C_obj(&self->slots, idx) = NULL;
    } else {
        *Slots28EA8C_id(&self->slots, idx) = -1;
        *Slots28EA8C_obj(&self->slots, idx) = NULL;
    }
}
