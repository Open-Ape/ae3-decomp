#include "game/enemies/enemy_MonkeyRobot.h"
typedef struct { char bytes[0xB0]; } Entry;
typedef struct { int words[2]; } Small;
typedef struct { char pad[0x18]; void *list; } Owner;

#define PTR(offset) (*(void **)((char *)p + (offset)))
extern char enemy_MonkeyRobot_vtable[], D_0063F430[], zak_srb_nrm_Process_vtable[], enemy_Action_vtable[], hit_level_Process_vtable[], Trigger_vtable[];
extern void *getSceneManager(void);
extern void *SceneManager_getFirst(void *);
extern void *getTexDb(void);
extern void TexDb_removeAt(void *, void *, int);
extern void Scene_deleteModel(void *, void *);
extern void Scene_removeSubScreen(void *, void *);
extern void _ZdaPv(void *);
extern void IpicStream_close(void *);
extern void MemoryManager_free(void *);
extern void enemyPoints_releaseAreaTriangles(void *);
extern void Puppet_destruct(void *);
extern void enemy_System_releaseAnimSequences(void *);
extern void enemy_System_releaseClutSequences(void *);
extern void enemy_MonkeyRobotDisplay_destruct(void *);
extern void enemy_MonkeyRobotMagazine_destruct(void *);
extern void enemy_MonkeyRobotCartridge_destruct(void *);
extern void enemy_MonkeyRider_destruct(void *);
extern void ClutAnimation_destruct(void *);
extern void EntityHandle_destruct(void *);
extern void _ZdlPv(void *);

static inline __attribute__((always_inline)) void destroy(enemy_MonkeyRobot *self, int deleting)
{
    /* The retail build keeps the object in s0 across the reverse walks. */
    register enemy_MonkeyRobot *p __asm__("s0") = self;
    Owner *owner;
    Entry *end;
    Small *small;
    int i;
    void *item;

    self->vtable = enemy_MonkeyRobot_vtable;
    IpicStream_close(D_0063F430);
    if (p->storage)
        _ZdaPv(p->storage);
    for (i = 0; i < p->unknown_8E0; i++) {
        item = ((void **)p->objects)[i];
        Scene_deleteModel(((Owner *)p->model)->list, item);
    }
    if (p->objects)
        _ZdaPv(p->objects);
    if (p->segments)
        _ZdaPv(p->segments);
    Scene_removeSubScreen(SceneManager_getFirst(getSceneManager()), (char *)p + 0x774);
    if (PTR(0x7A8)) {
        TexDb_removeAt(getTexDb(), PTR(0x7AC), 0);
        MemoryManager_free(PTR(0x7A8));
    }
    if (PTR(0x3A0))
        enemyPoints_releaseAreaTriangles(PTR(0x3A0));
    if ((owner = p->model)) {
        Puppet_destruct(owner);
        _ZdlPv(owner);
    }
    if (PTR(0xB0))
        enemy_System_releaseAnimSequences(PTR(0xB0));
    if (PTR(0xB4))
        enemy_System_releaseClutSequences(PTR(0xB4));
    enemy_MonkeyRobotDisplay_destruct((char *)&p->body1A40[0]);
    if ((Entry *)p->motions18E0) {
        end = (Entry *)p->motions18E0 + 2;
        for (;;) {
            if ((Entry *)p->motions18E0 == end)
                break;
            enemy_MonkeyRobotMagazine_destruct(--end);
        }
    }
    if ((Entry *)p->motions) {
        end = (Entry *)p->motions + 16;
        for (;;) {
            if ((Entry *)p->motions == end)
                break;
            enemy_MonkeyRobotCartridge_destruct(--end);
        }
    }
    enemy_MonkeyRider_destruct((char *)p + 0xAE0);
    ClutAnimation_destruct((char *)p + 0xA38);
    ClutAnimation_destruct((char *)p + 0x9E0);
    if ((Small *)p->pairs) {
        small = (Small *)p->pairs + 2;
        for (;;) {
            if ((Small *)p->pairs == small)
                break;
            EntityHandle_destruct(--small);
        }
    }
    EntityHandle_destruct((Small *)&p->single);
    EntityHandle_destruct((char *)p + 0x77C);
    if (!deleting)
        p->vtable = zak_srb_nrm_Process_vtable;
    PTR(0x728) = hit_level_Process_vtable;
    PTR(0x10) = Trigger_vtable;
    PTR(0x6E8) = enemy_Action_vtable;
    PTR(0x6BC) = enemy_Action_vtable;
    PTR(0x68C) = enemy_Action_vtable;
    PTR(0x640) = enemy_Action_vtable;
    PTR(0x5B0) = enemy_Action_vtable;
    PTR(0x500) = enemy_Action_vtable;
    PTR(0x4C0) = enemy_Action_vtable;
    PTR(0x430) = enemy_Action_vtable;
    if (deleting) {
        p->vtable = zak_srb_nrm_Process_vtable;
        _ZdlPv(p);
    }
}

/* Releases robot models, scene resources, handles and embedded components while leaving storage to the derived object. */
void enemy_MonkeyRobot_destruct_base(enemy_MonkeyRobot *p)
{
    destroy(p, 0);
}

/* Closes the picture stream and the small screen of the big robot, deletes its extra models and its own and gives back
 * animations and palettes. */
void enemy_MonkeyRobot_destruct(enemy_MonkeyRobot *p)
{
    destroy(p, 0);
}

/* Releases the robot and its scene resources, then frees the object. */
void enemy_MonkeyRobot_delete(enemy_MonkeyRobot *p)
{
    destroy(p, 1);
}
