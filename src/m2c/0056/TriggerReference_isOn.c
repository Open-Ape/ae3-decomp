#include "common.h"
#include "name_compare.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

typedef struct Key Key;
typedef struct Entry Entry;
Entry *entities_find(const Key *);
void *EntityHandle_assign(void *, void *);
int EntityHandle_get(char *);
s32 EntityHandle_isValid(void *);
extern s128 D_00707740; /* Tells whether the trigger of the named object is on; finds the object again if it does not exist yet, and answers no
 * without one. */
/* "Trigger" */

s32 TriggerReference_isOn(void *self)
{
    void *slot;
    s32 empty;
    /* matching device: hold the byte result in t6 through the exit paths. */
    register s32 result asm("t6");
    Entity *entry;
    TriggerPart *field;

    empty = 0;
    slot = self + 0x20;
    s32 first = emptyNameAsm4(M2C_FIELD(self, s128 *, 0));
    /* matching device: set up the first handle argument between the two key tests. */
    register void *handle asm("a0") = slot;
    if (first != 0)
        empty = emptyNameAsm4(M2C_FIELD(self, s128 *, 0x10)) != 0;

    result = 0;
    if (!(empty & 0xFF)) {
        /* matching device: retain the argument in a0 until the handle check. */
        __asm__("" : "+r"(handle));
        if (!EntityHandle_isValid(handle)) {
            EntityHandle_assign(slot, entities_find(self));
            if (!EntityHandle_isValid(slot))
                return 0;
        }
        entry = (Entity *)EntityHandle_get(slot);
        field = entry->vtable->query(entry, D_00707740);
        result = 0;
        if (field != NULL)
            result = field->on;
    }
    return result;
}
