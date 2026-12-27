#include "common.h"
#include "m2c_macros.h"
#include "game/entity/MGSBombEntity.h"

typedef struct { s128 a, b; } Name;
s32 ExdbGrenadeParam_findRow(u8 **, Name);
int ExdbGrenadeParam_getTypeName(void);
void Entity_construct_base(void *, const char *, s32, const Name *, s32);
s32 configPool_findTable(void *, s32);
void *Scene_createModel(s32, const Name *, void *, s32);
void ***getSceneManager(void);
s32 SceneManager_find(void ***, const s128 *);
Name Octaword_fromText(const char *);
s32 sound_playAt(const Name *, s128, s32, s32, u8, s32, u8, f32);
extern void *D_006939CC;
extern s32 D_006939D0;
extern s64 D_006A2F28;
extern char MGSBombEntity_vtable, D_006F98E0, D_006F98F0, D_006F9900;
extern const Name D_006F98C0;

/* The object fields and name buffer are inferred from accesses in this constructor. */
void MGSBombEntity_construct(MGSBombEntity *self, const Name *arg1, const char *key, s32 flags, void *source)
{
    Name name;
    s32 id;
    f32 scale = 1.0f;
    Entity_construct_base(self, &D_006F98E0, 0x90, arg1, 5);
    *(void **)self = &MGSBombEntity_vtable;
    s64 prev = D_006A2F28++;
    self->serial = prev;
    id = configPool_findTable(&D_006F98F0, ExdbGrenadeParam_getTypeName());
    name = Octaword_fromText(key);
    *(s32 *)&self->record = ExdbGrenadeParam_findRow((u8 **)id, name);
    name = D_006F98C0;
    s32 second = SceneManager_find(getSceneManager(), &name.a);
    name = Octaword_fromText(((char *)*(s32 *)&self->record) + 0x100);
    self->model = Scene_createModel(second, &name, source, 0);
    *(s128 *)&self->place = M2C_FIELD(source, s128 *, 0x30);
    *(s32 *)&self->owner = flags;
    self->timer = scale;
    self->flags = 0;
    name = Octaword_fromText(&D_006F9900);
    sound_playAt(&name, *(s128 *)&self->place, 64, 64, 0, 0, 0, scale);
    *(void **)&self->next = D_006939CC;
    D_006939CC = self;
    D_006939D0++;
}
