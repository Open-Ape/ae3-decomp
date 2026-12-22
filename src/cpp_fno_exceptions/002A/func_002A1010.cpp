#include "common.h"
/* matching device: -fno-exceptions keeps the last float save in the first call delay slot. */

/* Layouts inferred from the group loads, menu allocations and track updates. */
struct Header { u8 pad[8]; f32 frames; };
struct Group {
    Header *header;
    s32 fields[6];
    Group() {
        header = 0;
        fields[1] = 0;
        fields[0] = 0;
        fields[2] = 0;
        fields[3] = 0;
        fields[4] = 0;
    }
};
struct Loader {};
struct Main { Group *group; s32 id; bool hidden; };
struct Label {
    Group *group;
    bool enabled;
    f32 x, scale, y;
    bool show, run;
    s32 index;
};
struct MenuTrack {
    Group *group;
    f32 duration, time;
    bool active, hidden;
    f32 start, speed;
    bool visible, end;
};
struct Range { MenuTrack track; s32 first, last, value; };
struct Cursor { u8 data[0x60]; };
struct Options { Cursor *cursor; u8 pad[0x1EC]; };

extern "C" {
extern Loader *D_006A3320;
extern char D_006925C8[];
extern void *D_006925EC, *D_006925F0, *D_006925F4, *D_006925F8, *D_00692600, *D_006925E8;
extern Cursor *D_006925D4;
extern Options *D_0069260C;
extern Main *D_00692604;
extern Label *D_00692608, *D_006925FC;
extern MenuTrack *D_006925DC, *D_006925E0;
extern Range *D_006925E4;
extern const char D_006F3938[], D_006F3940[], D_006F3950[], D_006F3960[], D_006F3970[];
extern const char D_006F3980[], D_006F3990[], D_006F39A0[], D_006F39A8[];

u8 func_00207F84();
void func_002D99EC();
void func_002A0FEC();
void func_0038BE4C(void *, void (*)());
void func_00537B48(void *);
void func_00537E90(void *);
void func_005383EC(void *);
void func_0053894C(void *);
void func_0053937C(void *);
s32 func_0038FCC4(Loader *, const char *, const char *, const char *);
Loader *func_004D259C();
void func_0038D2DC(Group *, s32);
void func_0038D610(Group *, s32);
void func_0038DA5C(Group *, s32);
void func_0038E0F4(Group *, s32);
s32 func_0038E4BC(Group *, const char *);
void func_0038E2E8(Group *, f32, f32);
void func_002A2438(Options *);
void func_00537140(void *);
void func_0038C16C(Cursor *);
#ifdef VERSION_SCPS_15096
void func_0038C1A0(Cursor *, s32);
#else
void func_0038C1A0(Cursor *, s32, const char *, const char *);
#endif
void func_0038C44C(Cursor *, f32, f32, f32);
void func_0038C444(Cursor *, s32);
void func_0038C618(Cursor *, f32, f32);
}

/* matching device: keep each allocation next to its direct initializer call. */
template <void (*init)(void *)>
static inline void *create(u32 size)
{
    void *object = ::operator new(size);
    init(object);
    return object;
}

static inline void loadGroup(Group *&slot, const char *name, s32 layer = 1)
{
    Group *g = new Group;
    slot = g;
    Loader *loader;
    if (layer == 6) {
        if (!D_006A3320)
            D_006A3320 = new Loader;
        loader = D_006A3320;
    } else {
        loader = func_004D259C();
    }
    func_0038D2DC(g, func_0038FCC4(loader, name, D_006F3938, D_006F3940));
    func_0038D610(g, layer);
    func_0038DA5C(slot, 12);
    func_0038E0F4(slot, 5);
}

static inline Label *createLabel(const char *name)
{
    Label *label = new Label;
    loadGroup(label->group, name);
    func_0038E2E8(label->group, 0.0f, 0.5f);
    label->enabled = true;
    label->scale = 1.0f;
    label->x = label->y = 0.0f;
    label->show = true;
    label->run = true;
    label->index = -1;
    return label;
}

static inline void initTrack(MenuTrack *track, const char *name)
{
    loadGroup(track->group, name);
    track->duration = track->group->header->frames - 1.0f;
    track->time = 0.0f;
    track->active = track->hidden = false;
    track->start = 0.0f;
    track->speed = 0.2f;
    track->visible = track->end = false;
}

extern "C" void func_002A1010()
{
    if (func_00207F84()) {
        func_002D99EC();
        return;
    }
    func_0038BE4C(D_006925C8, func_002A0FEC);
    D_006925EC = create<func_00537B48>(0x88);
    D_006925F0 = create<func_00537E90>(0x24);
    D_006925F4 = create<func_005383EC>(0x24);
    D_006925F8 = create<func_0053894C>(0x50);
    D_00692600 = create<func_0053937C>(0x180);

    Main *panel = new Main;
    loadGroup(panel->group, D_006F3950, 6);
    panel->id = func_0038E4BC(panel->group, D_006F3960);
    panel->hidden = false;
    D_00692604 = panel;

    Options *options = new Options;
    func_002A2438(options);
    D_0069260C = options;
    D_00692608 = createLabel(D_006F3970);
    D_006925FC = createLabel(D_006F3980);

    Range *range = new Range;
    initTrack(&range->track, D_006F3990);
    range->first = range->last = -1;
    range->value = 0;
    D_006925E4 = range;
    MenuTrack *left = new MenuTrack;
    initTrack(left, D_006F39A0);
    D_006925DC = left;
    MenuTrack *right = new MenuTrack;
    initTrack(right, D_006F39A8);
    D_006925E0 = right;

    D_006925E8 = create<func_00537140>(0x90);
    Cursor *cursor = new Cursor;
    func_0038C16C(cursor);
    D_006925D4 = cursor;
    D_0069260C->cursor = cursor;
#ifdef VERSION_SCPS_15096
    func_0038C1A0(cursor, 1);
#else
    func_0038C1A0(cursor, 1, D_006F3938, D_006F3940);
#endif
    func_0038C44C(D_006925D4, 0.0f, 0.0f, 0.0f);
    func_0038C444(D_006925D4, 1);
    func_0038C618(D_006925D4, 1.0f, 1.0f);
}
