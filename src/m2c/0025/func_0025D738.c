/* Release slot index: drop its handle, unregister its id, unlink its list entry and delete its object. */
#include "common.h"

typedef struct {
    u128 a;
    u128 b;
} Name25D738;

typedef struct {
    s32 ids[16];
    s32 links[16];
    void *objs[16];
} Slots25D738;

typedef struct {
    s32 key;
    s32 unk4;
    Slots25D738 slots;
} Self25D738;

typedef struct {
    u8 pad[16];
} Handle25D738;

extern Name25D738 D_006EBD40;
void _ZdlPv(void *ptr);
s32 func_00252CBC(void *mgr, s32 key, s32 id);
void *func_00252CD8(void *mgr, s32 key, s32 id);
void *func_00252E1C(void);
void func_0026E704(Handle25D738 *h, void *src);
void func_0026E7D8(Handle25D738 *h);
void func_0026EA7C(Handle25D738 *h);
void func_00275C90(void *obj);
void func_002801EC(void *list, s32 link);
void *func_00281870(void);
void *func_0028197C(void *table, Name25D738 *name);

/* matching device: slot addresses are formed as index * 4 + base in integer arithmetic, which gives
   the retail operand order of the address additions */
static inline s32 *Slots25D738_id(Slots25D738 *s, s32 i)
{
    return (s32 *)((u32)i * 4 + (u32)s);
}

static inline s32 *Slots25D738_link(Slots25D738 *s, s32 i)
{
    return (s32 *)((u32)i * 4 + (u32)s + 0x40);
}

static inline void **Slots25D738_obj(Slots25D738 *s, s32 i)
{
    return (void **)((u32)i * 4 + (u32)s + 0x80);
}

void func_0025D738(Self25D738 *self, s32 index)
{
    Slots25D738 *slots = &self->slots;
    void *mgr = func_00252E1C();
    void *obj;
    Name25D738 name;
    Handle25D738 h;

    if (*Slots25D738_id(slots, index) == -1) {
        return;
    }
    if (func_00252CD8(mgr, self->key, *Slots25D738_id(slots, index)) &&
        (*Slots25D738_link(slots, index) != 0 || *Slots25D738_obj(slots, index) != NULL)) {
        func_0026E704(&h, func_00252CD8(mgr, self->key, *Slots25D738_id(slots, index)));
        func_0026EA7C(&h);
        func_0026E7D8(&h);
    }
    func_00252CBC(mgr, self->key, *Slots25D738_id(slots, index));
    *Slots25D738_id(slots, index) = -1;
    if (*Slots25D738_link(slots, index) != 0) {
        void *table = func_00281870();

        name = D_006EBD40;
        func_002801EC(func_0028197C(table, &name), *Slots25D738_link(slots, index));
        *Slots25D738_link(slots, index) = 0;
    }
    obj = *Slots25D738_obj(slots, index);
    if (obj != NULL) {
        func_00275C90(obj);
        _ZdlPv(obj);
        *Slots25D738_obj(slots, index) = NULL;
    }
}
