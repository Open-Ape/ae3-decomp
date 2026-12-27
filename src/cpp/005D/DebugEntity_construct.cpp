#include "game/entity/DebugEntity.h"
#include "name_compare.h"
typedef int v4si __attribute__((vector_size(16)));

struct Name {
    v4si q[2];
    Name() { q[0] = (v4si)(__int128_t)0; q[1] = (v4si)(__int128_t)0; }
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};

static inline bool isModel(DebugEntitySettings *p, const Name &k)
{
    return sameNameAsm2((u128)k.q[0], (u128)((const v4si &)p->model.lo)) && sameNameAsm2((u128)k.q[1], (u128)((const v4si &)p->model.hi));
}
static inline bool isAnimation(DebugEntitySettings *p, const Name &k)
{
    return sameNameAsm2((u128)((const v4si &)p->animation.lo), (u128)k.q[0]) && sameNameAsm2((u128)((const v4si &)p->animation.hi), (u128)k.q[1]);
}
static inline bool isType(DebugEntity *self, const Name &k)
{
    return sameNameAsm2((u128)((const v4si &)self->settings.type.lo), (u128)k.q[0]) && sameNameAsm2((u128)((const v4si &)self->settings.type.hi), (u128)k.q[1]);
}
static inline bool isName(DebugEntity *self, const Name &k)
{
    return sameNameAsm2((u128)((const v4si &)self->settings.name.lo), (u128)k.q[0]) && sameNameAsm2((u128)((const v4si &)self->settings.name.hi), (u128)k.q[1]);
}

struct Blk { v4si a, b; };
inline void *operator new(unsigned int, void *p) throw() { return p; }

struct Sub110 { u8 pad[0x70]; };

struct Model { u8 pad[0xFC]; s32 fFC; };
struct Res { u8 pad[0x14]; s32 f14; };

extern "C" {
extern char D_00717C40[];
extern char D_00717C48[];
extern char D_00717C50[];
extern char D_00717C60[];
extern char D_00717C70[];
extern char D_00717C78[];
extern char D_00717C88[];
extern char D_00717CA8[];
extern char D_00717CB0[];
extern char D_00717CB8[];
extern char D_00717CD0[];
extern char D_00717CD8[];
extern char D_00717CE8[];
extern char D_00717CF8[];
extern char D_00717D10[];
extern char D_00717D20[];
extern char D_00717D30[];
extern char D_00717D38[];
extern char D_00717D48[];
extern char D_00717D60[];
extern Name D_00717C20;
extern void *DebugEntity_vtable[];
extern void *DebugTrigger_vtable[];

void Entity_construct_base(void *, const char *, u32, void *, s32);
void EntityTransform_constructFromName(Sub110 *, Name, s32) throw();
void ***getSceneManager(void) throw();
s32 SceneManager_find(void ***, const Name &) throw();
s32 EntityTransform_makeMatrix(Sub110 *) throw();
Model *Scene_createModelWithFar(s32, Name *, const Name &, s32, s32) throw();
Model *Scene_createModel(s32, Name *, s32, s32) throw();
void Animator_setMotionByName(s32, Name *) throw();
void **getShapeFiles(void) throw();
void ShapeFiles_applyTo(void **, Name *, Model *) throw();
void **getCollisionMeshes(void) throw();
void CollisionMeshes_attachTo(s32 *, Name *, Model *) throw();
void **fileReader(void) throw();
s32 FileReader_getDefaultAllocator(char *) throw();
s32 FileReader_openChunkFile(s32 *, const char *, s32, s32, s32, s32) throw();
void FileReader_updateChunkFiles(void **, s32) throw();
u8 *FileReader_getChunkFileHead(s32 *, s32) throw();
void FileReader_setChunkSize(s32 *, s32, s32, s32, s32) throw();
void Model_attach(Model *, const Name &) throw();
s32 *Model_getOverrides(void *) throw();
void ModelOverrides_replaceTexture(void *, const Name &, const Name &, s32) throw();
Name Octaword_fromText(const char *s) throw();
void DebugEntity_construct(DebugEntity *self, DebugEntitySettings *p);
}


static inline void Check3(const Name &, const Name &, const Name &) {}

void DebugEntity_construct(DebugEntity *self, DebugEntitySettings *p)
{
    Entity_construct_base(self, D_00717C40, 0x1A0, p, 5);
    *(void **)self = DebugEntity_vtable;
    self->trigger.on = 0;
    self->trigger.f0C = 9;
    self->trigger.f08 = 9;
    self->trigger.value = 0;
    self->trigger.next = 0;
    self->trigger.vtable = (const TriggerPartMethods *)DebugTrigger_vtable;
    self->settings = *p;
    {
        // Retail leaves a 32-byte slot unwritten before the by-value copy.
        Blk unused;
        EntityTransform_constructFromName((Sub110 *)&self->transform, *(Name *)&p->place, 1);
    }
    self->touched = 0;
    self->hit = 0;
    self->plays = 0;
    self->f187 = 0;
    self->angle = 0;
    {
        Name *model = (Name *)&p->model;
        s32 h = SceneManager_find(getSceneManager(), Octaword_fromText(D_00717C48));
        if (isModel(p, Octaword_fromText(D_00717C50))) {
            s32 x = EntityTransform_makeMatrix((Sub110 *)&self->transform);
            self->model = Scene_createModelWithFar(h, model, Octaword_fromText(D_00717C60), x, 0);
        } else {
            self->model = Scene_createModel(h, model, EntityTransform_makeMatrix((Sub110 *)&self->transform), 0);
        }
    }
    if (!isAnimation(p, Name())) {
        Animator_setMotionByName(((Model *)self->model)->fFC, (Name *)&p->animation);
    }
    ShapeFiles_applyTo(getShapeFiles(), (Name *)&p->model, (Model *)self->model);
    CollisionMeshes_attachTo((s32 *)getCollisionMeshes(), (Name *)&p->model, (Model *)self->model);
    Octaword_fromText(D_00717C70);
    if (isType(self, Octaword_fromText(D_00717C78))) {
        void **m = fileReader();
        self->texture = FileReader_openChunkFile((s32 *)m, D_00717C88, FileReader_getDefaultAllocator((char *)fileReader()), 0x40, -1, -1);
        FileReader_updateChunkFiles(m, 1);
        FileReader_setChunkSize((s32 *)m, self->texture, ((Res *)FileReader_getChunkFileHead((s32 *)m, self->texture))->f14, 2, 0);
        self->f190 = -1;
        self->f194 = -1;
        self->f198 = 0;
        Check3(Octaword_fromText(D_00717CA8), Octaword_fromText(D_00717CB0), Octaword_fromText(D_00717CB8));
    }
    {
        Name d = D_00717C20;
        // Retail constructs the new name in the slot holding the copied global.
        new (&d) Name(Octaword_fromText(D_00717CD0));
        if (isType(self, d)) {
            Model_attach((Model *)self->model, Octaword_fromText(D_00717CD8));
            Model_attach((Model *)self->model, Octaword_fromText(D_00717CE8));
            Model_attach((Model *)self->model, Octaword_fromText(D_00717CF8));
            Model_attach((Model *)self->model, Octaword_fromText(D_00717D10));
            Model_attach((Model *)self->model, Octaword_fromText(D_00717D20));
            if (isName(self, Octaword_fromText(D_00717D30))) {
                ModelOverrides_replaceTexture(Model_getOverrides(self->model), Octaword_fromText(D_00717D38), Octaword_fromText(D_00717D48), 0);
            } else {
                ModelOverrides_replaceTexture(Model_getOverrides(self->model), Octaword_fromText(D_00717D38), Octaword_fromText(D_00717D60), 0);
            }
        }
    }
}
