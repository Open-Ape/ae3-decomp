#include "common.h"

/* Layouts inferred from the request stride, the state tests and the scene fields. */
struct Name { s128 lo, hi; };
struct Buffer;
struct Request {
    void *vt;
    s32 state, index, id, result;
    Name name;
    Buffer *buffer;

    bool loaded() const { return state != 1; }
};
struct Sound { u8 pad[0x6C]; s32 first; u8 pad70[0x14]; s32 second; };
struct Model { u8 pad[0x48]; u8 looping; s32 frame; };
struct Scene {
    u8 pad[0x68];
    Sound *sound;
    Model *model;
    u8 pad70[8];
    u8 table[0x114];
    s32 selected;
    u8 pad190[0xD];
    bool field19D, field19E, field19F;
};
struct Button { u8 data[0x60]; };
struct Loader {
    Scene *scene;
    Request requests[2];
    s32 padB0;
    s32 current;
    Button left, right, back;
    bool pending;
    u8 pad1D9[7];
    u8 options;

    Buffer *buffer() const { return requests[current].buffer; }
    Request *active() { return &requests[current]; }
};

extern "C" {
extern u8 D_00699D38[];
extern const Name D_006F2C10;
/* matching device: declare the table test as bool, so its inversion is a one-bit exclusive or. */
bool func_0025D878(void *, s32, u8);
/* matching device: read the pressed button as an integer; the definition returns a pointer type. */
s32 func_0038AA78(void *, s32);
s32 func_0029C260(s32, u8);
s32 func_00362178(const Name &);
s32 func_005355A4(Request *, s32);
void func_00535E1C(Loader *, s32);
void func_00535B14(Scene *, Buffer *, s32);
void func_005347D8(Scene *);
/* matching device: declare the two tests as bool, so their results are stored without a conversion. */
bool func_0029C104(s32);
bool func_0029C084(s32);
void func_00532F50(Request *, bool);
void func_002B5508(Button *);
}

static inline bool locked(Scene *scene)
{
    bool result = false;
    if (scene->selected >= 0)
        result = !func_0025D878(scene->table, scene->selected, 0);
    return result;
}

static inline bool playing(const Sound *sound)
{
    return sound->first >= 0 || sound->second >= 0;
}

static inline bool busy(Scene *scene)
{
    bool wait = locked(scene);
    bool result = false;
    if (wait || playing(scene->sound))
        result = true;
    return result;
}

/* Steps the previewed entry with the pad, starts its request and updates the scene. */
extern "C" void func_00534F68(Loader *self)
{
    s32 id = self->active()->id;
    s32 delta = 0;
    void *pad = D_00699D38;

    if (!busy(self->scene)) {
        if (func_0038AA78(pad, 4) == 3 || func_0038AA78(pad, 4) == 7)
            delta = func_0029C260(id, 0) - id;
        if (func_0038AA78(pad, 4) == 4 || func_0038AA78(pad, 4) == 8)
            delta = func_0029C260(id, 1) - id;
    }
    if (delta) {
        id += delta;
        Name sound;
        sound = D_006F2C10;
        func_00362178(sound);
        s32 next = self->current;
        next++;
        if (!(next < 2))
            next = 0;
        if (func_005355A4(&self->requests[next], id)) {
            self->current = next;
            func_00535E1C(self, id);
            func_00535B14(self->scene, 0, 0);
#ifdef VERSION_SCPS_15096
            Model *model = self->scene->model;
            model->looping = 0;
            model->frame = 0x80000000;
#else
            Scene *scene = self->scene;
            Model *model = scene->model;
            model->frame = 0x80000000;
            model->looping = 0;
            func_005347D8(scene);
#endif
            self->pending = true;
        }
    }
    self->scene->field19D = func_0029C104(self->active()->id);
    self->scene->field19F = func_0029C084(self->active()->id);
    if (self->pending) {
        if (self->requests[self->current].loaded()) {
            func_00535B14(self->scene, self->buffer(), self->options);
            self->pending = false;
        }
    }
    for (s32 i = 0; i < 2; i++)
        func_00532F50(&self->requests[i], false);
    func_002B5508(&self->left);
    func_002B5508(&self->right);
    func_002B5508(&self->back);
}
