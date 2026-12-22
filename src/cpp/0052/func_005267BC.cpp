#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* Field names are inferred from use. */
struct Name { s128 lo, hi; };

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
struct Object;
struct ObjectVtable {
    void *unk0, *unk4;
    Part *(*find)(Object *, s128);
};
struct Object { ObjectVtable *vt; Part *find(s128 kind) { return vt->find(this, kind); } };
struct Info { u8 pad[0x3B8]; s32 course; };
struct Args { Name kind, target, motion; };
struct Command {
    u8 pad[0x54];
    s32 count;
    s32 unk58;
    Args *args;
};
struct Model { u8 pad[0x121]; bool looping; };
struct Area {
    u8 pad[9];
    bool enabled, finished;
    u8 padB[5];
    s128 row[4];
};
struct Trigger { u8 pad[4]; bool on; };
struct Child;
struct ChildVtable { void *unk0, *unk4; void (*update)(Child *); };
struct Child { ChildVtable *vt; bool previous, current; };
struct Status { u8 pad[0xCC]; bool cleared[1]; };
struct Self {
    u8 pad[0x60];
    Child child;
    u8 pad68[0x248];
    Area area;
    u8 pad300[0x2A0];
    bool triggered;
    s32 commandCount;
    Command **commands;
    u8 pad5AC[8];
    s32 modelCount;
    Model **models;
    u8 pad5BC[4];
    bool enabled, finished;
    s128 row[4];
    Trigger *trigger;
    bool isReady(s32 i, Name name)
    {
        bool ready = false;
        if (commands[i]->args->kind == name) {
            /* matching device: the volatile read loads the command again, and the empty asm keeps the branch. */
            if ((*(Command *volatile *)&commands[i])->count < 3)
                __asm__("");
            else
                ready = true;
        }
        return ready;
    }
};

extern "C" {
extern Status D_00649910;
extern const Name D_006EFAD0, D_006EFB00, D_006EFB30;
extern const s128 D_006EFAF0, D_006EFB20;
Object *func_0020B130(const Name *);
Info *func_003177D0(const Name *);
s32 func_00276B68(Model *, const Name *, s32, s32, f32);
void func_002767F4(Model *);
f32 func_002773D4(Model *, s32, s32);
void func_00207F90(Area *);
void func_0027651C(Model *, s32);
void func_00278014(Model *);
}

extern "C" void func_005267BC(Self *self)
{
    if (!self->trigger) {
        Name name = D_006EFAD0;
        Object *object = func_0020B130(&name);
        if (object)
            self->trigger = (Trigger *)object->find(D_006EFAF0);
    } else {
        if (!self->triggered) {
            if (self->trigger->on) {
                self->enabled = true;
                self->finished = false;
                for (s32 i = 0; i < self->commandCount; ++i) {
                    if (self->commands[i]->count && self->isReady(i, D_006EFB00)) {
                        if (D_00649910.cleared[func_003177D0(&self->commands[i]->args->target)->course]) {
                            self->enabled = false;
                            break;
                        }
                        Object *object = func_0020B130(&self->commands[i]->args->target);
                        if (!object) {
                            self->enabled = false;
                            break;
                        }
                        Part *part = object->find(D_006EFB20);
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
                    if (self->commands[i]->count && self->isReady(i, D_006EFB30)) {
                        Model *model = self->models[used];
                        model->looping = false;
                        if (func_00276B68(model, &self->commands[i]->args->motion, 1, 0, 0.0f))
                            func_002767F4(model);
                        func_002773D4(model, 0, 0);
                        ++used;
                    }
                }
                self->area.enabled = self->enabled;
                self->area.finished = self->finished;
                self->area.row[0] = self->row[0];
                self->area.row[1] = self->row[1];
                self->area.row[2] = self->row[2];
                self->area.row[3] = self->row[3];
                func_00207F90(&self->area);
            }
        }
        self->triggered = self->trigger->on;
    }
    if (self->child.current && self->enabled && !self->finished) {
        for (s32 i = 0; i < self->modelCount; ++i) {
            func_0027651C(self->models[i], 1);
            func_00278014(self->models[i]);
        }
    }
    self->child.previous = self->child.current;
    self->child.vt->update(&self->child);
}
