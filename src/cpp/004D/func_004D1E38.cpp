#include "common.h"

/* Panel types inferred from the allocation sizes, name lookups and frame reads. */
struct Name { s128 lo, hi; };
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
struct PairPanel { Group *group; s32 first, second, index; bool done; };
struct Track { Group *group; bool active; f32 speed, frame, last; bool done; s32 id; };
struct ListPanel { Group *group; s32 index, ids[4]; bool done; };
struct Loader {};

extern "C" {
extern Loader *D_006A3320;
extern Name D_006DE4D0;
extern char D_006DE4F0[], D_006DE500[], D_006DE510[], D_006DE520[], D_006DE530[];
extern char D_006DE538[], D_006DE540[], D_006DE550[], D_006DE560[], D_006DE570[];
extern char D_006DE580[], D_006DE590[], D_006DE5A0[], D_006DE5B0[], D_006DE5C0[];
extern char D_006DE5D0[], D_006DE5E0[], D_006DE5E8[];
extern char D_006477F0[];
extern PairPanel *D_00647800;
extern Track *D_00647804, *D_00647808;
extern ListPanel *D_0064780C;
extern void *D_006477F8, *D_006477FC;
extern bool D_0073B244;
extern s32 D_0073B248;

Name Octaword_fromText(const char *);
void func_003648AC(Name *);
void func_0036EDFC(const char *);
void *func_00281870();
s32 func_002818B8(void *, Name *);
void func_00255718(const char *);
void func_00290630(s32);
void *func_002559A0();
void func_0026706C(void *);
void func_00286EA4(s32);
void func_00288498(s32, s32, s32);
void func_0038BE4C(void *, void (*)());
void func_00207098();
s32 func_0038FCC4(Loader *, const char *, const char *, const char *);
Loader *func_004D259C();
void func_0038D2DC(Group *, s32);
void func_0038D610(Group *, s32);
void func_0038DA5C(Group *, s32);
void func_0038D280(Group *);
s32 func_0038E4BC(Group *, const char *);
void func_004D25D8(void *);
void func_004D2744(void *);
s32 func_00362A4C(const char *, s32);
void func_00362C94(s32);
void func_002559AC(const char *);
}

static inline void loadGroup(Group *&slot, const char *name, bool first = false)
{
    Group *g = new Group;
    slot = g;
    Loader *loader;
    if (first) {
        if (!D_006A3320)
            D_006A3320 = new Loader;
        loader = D_006A3320;
    } else {
        loader = func_004D259C();
    }
    func_0038D2DC(g, func_0038FCC4(loader, name, D_006DE510, D_006DE530));
    func_0038D610(g, 18);
    func_0038DA5C(slot, 12);
    func_0038D280(slot);
}

static inline Track *createTrack(const char *name, const char *part, bool clearBeforeLookup)
{
    Track *track = new Track;
    loadGroup(track->group, name);
    /* matching device: reuse the lookup argument for the frame read. */
    register Group *group asm("a0") = track->group;
    track->active = true;
    track->speed = 0.5f;
    track->frame = 0;
    track->last = group->header->frames - 1.0f;
    if (clearBeforeLookup)
        track->done = false;
    track->id = func_0038E4BC(group, part);
    return track;
}

extern "C" void func_004D1E38()
{
    Name name = Octaword_fromText(D_006DE4F0);
    func_003648AC(&name);
    func_0036EDFC(D_006DE500);
    name.hi = D_006DE4D0.hi;
    name.lo = D_006DE4D0.lo;
    func_002818B8(func_00281870(), &name);
    func_00255718(D_006DE510);
    func_00290630(0);
    func_0026706C(func_002559A0());
    func_00286EA4(1);
    func_00288498(33, 64, 64);
    func_00288498(18, 64, 64);
    func_0038BE4C(D_006477F0, func_00207098);

    PairPanel *pair = new PairPanel;
    loadGroup(pair->group, D_006DE520, true);
    pair->index = 0;
    pair->first = func_0038E4BC(pair->group, D_006DE538);
    pair->second = func_0038E4BC(pair->group, D_006DE540);
    pair->done = false;
    D_00647800 = pair;

    D_00647804 = createTrack(D_006DE550, D_006DE560, true);
    Track *other = createTrack(D_006DE570, D_006DE580, false);
    other->done = false;
    D_00647808 = other;

    ListPanel *list = new ListPanel;
    loadGroup(list->group, D_006DE590);
    list->index = 0;
    list->ids[0] = func_0038E4BC(list->group, D_006DE5A0);
    list->ids[1] = func_0038E4BC(list->group, D_006DE5B0);
    list->ids[2] = func_0038E4BC(list->group, D_006DE5C0);
    list->ids[3] = func_0038E4BC(list->group, D_006DE5D0);
    list->done = false;
    D_0064780C = list;

    void *p = ::operator new(0x30);
    func_004D25D8(p);
    D_006477F8 = p;
    p = ::operator new(0x50);
    func_004D2744(p);
    D_006477FC = p;
    D_0073B244 = false;
    D_0073B248 = func_00362A4C(D_006DE5E0, 1);
    func_00362C94(D_0073B248);
    func_002559AC(D_006DE5E8);
}
