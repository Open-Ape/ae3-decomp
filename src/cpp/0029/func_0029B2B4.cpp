// Updates the gallery menu: runs its open dialog, moves the highlighted entry and confirms or leaves.
#include "common.h"

struct Name { u128 a, b; };

struct Dialog;
struct DialogOps {
    void *unused0;
    void (*destroy)(Dialog *);
    void (*update)(Dialog *);
};
struct Dialog {
    DialogOps *ops;
    u8 pad4[0xC];
    bool done;
};

struct Effect;
struct EffectOps {
    void *unused[2];
    void (*show)(Effect *, s32);
    void (*place)(Effect *, void *);
};
struct Effect { EffectOps *ops; };
struct Object;
struct ObjectOps {
    void *unused[2];
    Effect *(*lookup)(Object *, u128);
};
struct Object { ObjectOps *ops; };

struct Clip { f32 pad[2], length; };
struct Track {
    u8 pad[0x2C];
    f32 start, duration;
    u8 pad34[0x54];
    Clip **clip;
};
struct Entry { const char *name; u8 pad4[0x14]; };
struct Menu {
    void *vtable;
    Entry *entries;
    s32 count;
    u8 padC[0xA4];
    s32 index, shown;
    u8 padB8[8];
    u8 place[0x40];
    u8 enabled[0x10];
    u8 busy, leaving, back;
    u8 pad113;
    void *root;
    u8 pad118[0x2C];
    Dialog *dialog;
    u8 pad148[8];
    Name moveSound, confirmSound;
};

extern "C" {
extern u8 D_00699D38[];
extern const u128 D_006F11B0;
extern const char D_006F11C0[], D_006F0A70[];
s32 func_0038AA78(void *, s32);
Name Octaword_fromText(const char *);
Object *entities_find_0020B130(const Name &);
void func_0020BD78(const Name &, s32, f32);
void *func_002A8F60(void *, const Name &);
void func_002A8930(void *, s32);
Track *func_002A8FFC(void *, const char *);
void func_002A9084(void *, s32);
void func_0052A51C(Menu *);
void func_00362178(const Name &);
}

extern "C" void func_0029B2B4(Menu *m)
{
    if (m->dialog) {
        m->dialog->ops->update(m->dialog);
        if (m->dialog->done) {
            if (m->dialog)
                m->dialog->ops->destroy(m->dialog);
            m->dialog = 0;
            void *item = func_002A8F60(m->root, Octaword_fromText(D_006F11C0));
            if (item)
                func_002A8930(item, 1);
            func_0052A51C(m);
            Track *track = func_002A8FFC(m->root, D_006F0A70);
            if (track) {
                f32 duration = (*track->clip)->length - 1.0f;
                track->start = 1.0f;
                track->duration = duration;
            }
        }
        return;
    }
    /* The two flags are tested apart; both end the update as busy. */
    if (m->leaving) {
        m->busy = 1;
        return;
    }
    if (m->busy) {
        m->busy = 1;
        return;
    }
    u8 *pad = D_00699D38;
    s32 step = 0;
    s32 key = func_0038AA78(pad, 2);
    if (key == 4 || key == 8)
        step = 1;
    else if (key == 3 || key == 7)
        step = -1;
    do {
        m->index += step;
        if (m->index < 0)
            m->index = m->count - 1;
        if (m->index >= m->count)
            m->index = 0;
    } while (!m->enabled[m->index]);
    if (m->shown != m->index) {
        if (m->shown >= 0) {
            Object *object = entities_find_0020B130(Octaword_fromText(m->entries[m->shown].name));
            if (object) {
                Effect *effect = object->ops->lookup(object, D_006F11B0);
                if (effect)
                    effect->ops->show(effect, 0);
            }
            func_00362178(m->moveSound);
        }
        func_0020BD78(Octaword_fromText(m->entries[m->index].name), 0, 0.5f);
        func_0052A51C(m);
        m->shown = m->index;
        Object *object = entities_find_0020B130(Octaword_fromText(m->entries[m->index].name));
        if (object) {
            Effect *effect = object->ops->lookup(object, D_006F11B0);
            if (effect) {
                effect->ops->show(effect, 1);
                effect->ops->place(effect, m->place);
            }
        }
    }
    if (func_0038AA78(pad, 0) == 5) {
        m->back = 1;
    } else if (func_0038AA78(pad, 0) == 6) {
        Object *object = entities_find_0020B130(Octaword_fromText(m->entries[m->index].name));
        if (object) {
            Effect *effect = object->ops->lookup(object, D_006F11B0);
            if (effect)
                effect->ops->show(effect, 0);
        }
        func_002A9084(m->root, 0);
        func_00362178(m->confirmSound);
        m->leaving = 1;
    }
}
