#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/enemy_Thief.h"

typedef struct { s32 *vtable; void *owner; } Callback;
typedef struct { void **object; u32 id; } Entry;
typedef struct { Entry *entries; s32 count; u8 active; } List;
typedef void (*Visit)(void **, s32, s32, u32, s128);

s32 chipItems_getKind(void *, u32);
void Puppet_visitEvents(void *, s32);
s32 Puppet_getMarkMatrixByName(void *, const void *, s128 *);
void FoundObjects_constructInSphere(void *, s128, f32, void *, u8);
void Matrix_construct(void *);
void EntityHitList_destruct(s32 *);
s32 *enemy_getCenterMarkName(void);
extern s32 enemy_Thief_ImpactReceiver_vtable;

/* matching device: --param max-pending-list-length=7 keeps the callback and virtual call in order. */
/* The local callback and list layouts follow the stack accesses. */
s32 enemy_Thief_interact(enemy_Thief *self)
{
    Callback callback;
    s128 matrix[4];
    List list;
    s32 i;

    callback.vtable = &enemy_Thief_ImpactReceiver_vtable;
    callback.owner = self;
    Puppet_visitEvents(self->body, (s32)&callback);
    Matrix_construct(matrix);
    if (self->unknown_751 &&
        Puppet_getMarkMatrixByName(self->body, enemy_getCenterMarkName(), matrix)) {
        FoundObjects_constructInSphere(&list, matrix[3], 5.0f, self->owner, 1);
        for (i = 0; i < list.count; i++) {
            void **object = list.entries[i].object;
            s32 type = chipItems_getKind(object, list.entries[i].id);
            s32 visit = 0;
            switch (type) {
            case 0:
                visit = self->kind == 0;
                break;
            case 10:
                visit = self->kind == 1;
                break;
            case 9:
                visit = self->kind == 2;
                break;
            }
            if (visit) {
                s32 owner = (s32)self->owner;
                u32 id = list.entries[i].id;
                M2C_FIELD(*object, Visit *, 0x14)(object, owner, 0, id, matrix[3]);
            }
        }
        EntityHitList_destruct((s32 *)&list);
    }
    return 0;
}
