#include "common.h"

/* Layout inferred from the stores and the search over 256 pointer slots. */
typedef struct {
    u128 low, high;
} Name;

typedef struct {
    void *vtable;
    u8 pad04[12];
    Name name;
    u8 pad30[16];
    void *field40;
    void *field44;
    s32 field48;
    s32 state;
    u8 flag;
    s32 references;
} Entity;

typedef struct {
    u8 pad00[8];
    s32 slots[256];
} Table;

extern Table *D_00647A58;
extern u8 Entity_vtable[];
extern s32 *find_EntityPointer(s32 *, s32 *, const s32 *, s32);

void Entity_construct(Entity *obj, void *field40, void *field44, const Name *name, s32 field48)
{
    Table *table = D_00647A58;
    s32 zero = 0;
    /* matching device: keep the table pointer live through the key store. */
    asm("" : "+r"(table) : "m"(zero));

    obj->vtable = Entity_vtable;
    obj->field44 = field44;
    obj->name = *name;
    /* matching device: preserve the first pointer in t5 through the name copy. */
    register void *value asm("t5") = field40;
    /* matching device: retain the argument move before the field store. */
    asm("" : "+r"(value));
    obj->field40 = value;
    obj->field48 = field48;
    obj->state = 0;
    obj->flag = 0;
    obj->references = 0;
    *find_EntityPointer(table->slots, table->slots + 256, &zero, 0) = (s32)obj;
}
