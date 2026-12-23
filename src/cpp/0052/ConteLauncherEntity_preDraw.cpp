#include "game/entity/ConteLauncherEntity.h"

typedef int v4si __attribute__((vector_size(16)));

typedef simd::Octaword Name;

static inline s32 Same(s128 a, s128 b)
{
    v4si eq = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    s32 r;
    /* matching device: 128-bit compare tail */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(eq));
    return r;
}
static inline bool operator==(const Name &a, const Name &b) { return Same(a.lo, b.lo) && Same(a.hi, b.hi); }

struct Part;
struct PartVtable {
    void *unk0;
    s32 (*state)(Part *);
};
struct Part { PartVtable *vt; s32 state() { return vt->state(this); } };
struct Info { u8 pad[0x3B8]; s32 course; };
struct Args { Name kind, target, motion; };
struct ConteCommand {
    u8 pad[0x54];
    s32 count;
    s32 unk58;
    Args *args;
};
struct ConteModel { u8 pad[0x121]; bool looping; };
struct Trigger { u8 pad[4]; bool on; };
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
extern Status D_00649910;
extern const Name D_006EFAD0, D_006EFB00, D_006EFB30;
extern const s128 D_006EFAF0, D_006EFB20;
Entity *entities_find_0020B130(const Name *);
Info *func_003177D0(const Name *);
s32 func_00276B68(ConteModel *, const Name *, s32, s32, f32);
void func_002767F4(ConteModel *);
f32 func_002773D4(ConteModel *, s32, s32);
void func_00207F90(ConteArea *);
void func_0027651C(ConteModel *, s32);
void func_00278014(ConteModel *);
}

static inline void *find(Entity *object, s128 name) { return object->query(name); }

extern "C" void ConteLauncherEntity_preDraw(ConteLauncherEntity *self)
{
    if (!self->trigger) {
        Name name = D_006EFAD0;
        Entity *object = entities_find_0020B130(&name);
        if (object)
            self->trigger = find(object, D_006EFAF0);
    } else {
        if (!self->triggered) {
            if (((Trigger *)self->trigger)->on) {
                self->enabled = true;
                self->finished = false;
                for (s32 i = 0; i < self->commandCount; ++i) {
                    if (self->commands[i]->count && isReady(self, i, D_006EFB00)) {
                        if (D_00649910.cleared[func_003177D0(&self->commands[i]->args->target)->course]) {
                            self->enabled = false;
                            break;
                        }
                        Entity *object = entities_find_0020B130(&self->commands[i]->args->target);
                        if (!object) {
                            self->enabled = false;
                            break;
                        }
                        Part *part = (Part *)find(object, D_006EFB20);
                        if (!part) {
                            self->enabled = false;
                            break;
                        }
                        if (part->state() == 2) {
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
                        if (func_00276B68(model, &self->commands[i]->args->motion, 1, 0, 0.0f))
                            func_002767F4(model);
                        func_002773D4(model, 0, 0);
                        ++used;
                    }
                }
                self->area.enabled = self->enabled;
                self->area.finished = self->finished;
                *(s128 *)&self->area.matrix[0] = *(s128 *)&self->matrix[0];
                *(s128 *)&self->area.matrix[1] = *(s128 *)&self->matrix[1];
                *(s128 *)&self->area.matrix[2] = *(s128 *)&self->matrix[2];
                *(s128 *)&self->area.matrix[3] = *(s128 *)&self->matrix[3];
                func_00207F90(&self->area);
            }
        }
        self->triggered = ((Trigger *)self->trigger)->on;
    }
    if (self->scene.running && self->enabled && !self->finished) {
        for (s32 i = 0; i < self->modelCount; ++i) {
            func_0027651C(self->models[i], 1);
            func_00278014(self->models[i]);
        }
    }
    self->scene.wasRunning = self->scene.running;
    ((SceneVtable *)self->scene.methods)->update(&self->scene);
}
