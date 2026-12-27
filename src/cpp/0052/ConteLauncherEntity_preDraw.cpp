#include "game/entity/ConteLauncherEntity.h"
#include "name_compare.h"
#include "game/entity/parts.h"

typedef simd::Octaword Name;

static inline bool operator==(const Name &a, const Name &b) { return sameName(a.lo, b.lo) && sameName(a.hi, b.hi); }

struct Info { u8 pad[0x3B8]; s32 course; };
struct Args { Name kind, target, motion; };
struct ConteCommand {
    u8 pad[0x54];
    s32 count;
    s32 unk58;
    Args *args;
};
struct ConteModel { u8 pad[0x121]; bool looping; };
struct SceneVtable { void *unk0, *unk4; void (*update)(ConteScene *); };
struct Status { u8 pad[0xCC]; bool cleared[1]; };

static inline bool isReady(ConteLauncherEntity *self, s32 i, Name name)
{
    bool ready = false;
    if (self->commands[i]->args->kind == name) {
        /* matching device: the volatile read loads the command again, and the empty asm keeps the branch. */
        if ((*(ConteCommand *volatile *)&self->commands[i])->count < 3)
            __asm__("");
        else
            ready = true;
    }
    return ready;
}

extern "C" {
extern Status playerStatus;
extern const Name D_006EFAD0, D_006EFB00, D_006EFB30;
extern const s128 D_006EFAF0, D_006EFB20;
Entity *entities_find(const Name *);
Info *monkeyProfile_find(const Name *);
s32 Puppet_setMotion(ConteModel *, const Name *, s32, s32, f32);
void Puppet_applyMotions(ConteModel *);
f32 Puppet_getMotionLength(ConteModel *, s32, s32);
void stageCommand_beginModelEvent(ConteArea *);
void Puppet_show(ConteModel *, s32);
void Puppet_preDraw(ConteModel *);
}

static inline void *find(Entity *object, s128 name) { return object->query(name); }

extern "C" void ConteLauncherEntity_preDraw(ConteLauncherEntity *self)
{
    if (!self->trigger) {
        Name name = D_006EFAD0;
        Entity *object = entities_find(&name);
        if (object)
            self->trigger = find(object, D_006EFAF0);
    } else {
        if (!self->triggered) {
            if (((TriggerPart *)self->trigger)->on) {
                self->enabled = true;
                self->finished = false;
                for (s32 i = 0; i < self->commandCount; ++i) {
                    if (self->commands[i]->count && isReady(self, i, D_006EFB00)) {
                        if (playerStatus.cleared[monkeyProfile_find(&self->commands[i]->args->target)->course]) {
                            self->enabled = false;
                            break;
                        }
                        Entity *object = entities_find(&self->commands[i]->args->target);
                        if (!object) {
                            self->enabled = false;
                            break;
                        }
                        MonkeyPart *monkey = (MonkeyPart *)find(object, D_006EFB20);
                        if (!monkey) {
                            self->enabled = false;
                            break;
                        }
                        if (monkey->alert() == 2) {
                            self->finished = true;
                            break;
                        }
                    }
                }
                s32 used = 0;
                for (s32 i = 0; i < self->commandCount; ++i) {
                    if (self->commands[i]->count && isReady(self, i, D_006EFB30)) {
                        ConteModel *model = self->models[used];
                        model->looping = false;
                        if (Puppet_setMotion(model, &self->commands[i]->args->motion, 1, 0, 0.0f))
                            Puppet_applyMotions(model);
                        Puppet_getMotionLength(model, 0, 0);
                        ++used;
                    }
                }
                self->area.enabled = self->enabled;
                self->area.finished = self->finished;
                self->area.matrix[0] = self->matrix[0];
                self->area.matrix[1] = self->matrix[1];
                self->area.matrix[2] = self->matrix[2];
                self->area.matrix[3] = self->matrix[3];
                stageCommand_beginModelEvent(&self->area);
            }
        }
        self->triggered = ((TriggerPart *)self->trigger)->on;
    }
    if (self->scene.running && self->enabled && !self->finished) {
        for (s32 i = 0; i < self->modelCount; ++i) {
            Puppet_show(self->models[i], 1);
            Puppet_preDraw(self->models[i]);
        }
    }
    self->scene.wasRunning = self->scene.running;
    ((SceneVtable *)self->scene.methods)->update(&self->scene);
}
