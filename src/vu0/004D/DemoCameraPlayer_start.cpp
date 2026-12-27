#include "m2c_ee_packed.h"
#include "name_compare.h"

/* matching device: -mvu0-use-vf1-vf31 enables vf0 for the child transform and its initial offset. */
typedef float Vec __attribute__((vector_size(16)));
register Vec basis asm("vf0");

/* Inferred from the name lookups and the two linked transforms. */
struct Name {
    s128 lo, hi;
    bool empty() const { return emptyName(lo) && emptyName(hi); }
};
struct Settings {
    Name group, names[3];
    f32 x, y;
    u8 flags[2];
};
struct Pose {
    s128 pos;
    struct Tail { s128 data[6]; } rest;
};
struct Link { const char *vt; Pose pose; };
struct Child {
    const char *vt;
    u8 pad[0x2C];
    s128 pos;
    Vec dir;
    u8 pad50[0x3C];
    Link *link;
    u8 pad90[0x10];
    Pose pose;
    Vec origin;
};
struct Self {
    s32 index, ids[16], count;
    u8 valid;
    Child *child;
    Link *link;
    u8 pad54[0xC];
    Settings settings;

    s32 hasName() const { return !empty(); }
    bool empty() const { return emptyName(settings.names[0].lo) && emptyName(settings.names[0].hi); }
};
struct Resource {
    virtual void slot0();
    virtual void release();
};
struct String { char *text; } __attribute__((aligned(16)));
struct Alloc { char pad; } __attribute__((aligned(16)));
struct Work {
    Name key;
    char buffer[64];
    Name value, name;
    String label;
    Alloc alloc;
    String number;
    Pose pose;
};
extern "C" {
extern const char D_006DFE68[], D_006DFE70[], D_006DFE78[], DemoLauncherCamera_vtable[], DemoLauncherCameraTarget_vtable[];
extern s32 D_006ADBF8;
void luaParam_setNamespaceFromName(const Name &);
int sprintf(char *, const char *, ...);
u32 strlen(const char *);
void luaParam_getName(Name *, const char *, const char *);
void *getMotionTable();
s32 MotionTable_find(void *, const Name *);
void I3dMotionHandle_construct(Resource **, s32);
void string_constructWithCString(String *, const char *, const Alloc *);
String *numberToReversedText(String *, s32);
String *string_append(String *, const String *);
void string_destruct(String *);
const char *string_c_str(String *);
void Octaword_fromText(Name *, const char *);
void Camera_construct_base(Child *, const Name &);
void EntityTransform_construct(Pose *);
void cameras_add(Child *);
void cameras_changeByName(Name *, s32, f32);

/* Collects up to 16 camera motions, makes a camera with a unique name for them and changes to it with a blend. */
void DemoCameraPlayer_start(Self *self, const Settings *settings)
{
    Work w;
    self->count = 0;
    self->valid = 1;
    self->index = 0;
    self->settings = *settings;
    for (u32 i = 0; i < 16; ++i)
        self->ids[i] = -1;

    w.key = self->settings.group;
    luaParam_setNamespaceFromName(w.key);
    for (s32 i = 0; i < 16; ++i) {
        w.key.hi = w.key.lo = 0;
        sprintf(w.buffer, D_006DFE68, i + 1);
        luaParam_getName(&w.value, w.buffer, D_006DFE70);
        if (strlen((const char *)&w.value)) {
            w.key.lo = w.value.lo;
            w.key.hi = w.value.hi;
        } else {
            if (i == 0)
                w.name = self->settings.names[0];
            else if (i == 1)
                w.name = self->settings.names[1];
            else if (i == 2)
                w.name = self->settings.names[2];
            else
                w.name.hi = w.name.lo = 0;
            w.key.lo = w.name.lo;
            w.key.hi = w.name.hi;
        }
        if (w.key.empty())
            break;
        self->ids[i] = MotionTable_find(getMotionTable(), &w.key);
        if (self->ids[i] == -1) {
            self->valid = 0;
            return;
        }
        Resource **handle = (Resource **)::operator new(sizeof(Resource *));
        I3dMotionHandle_construct(handle, self->ids[i]);
        if (handle) {
            if (*handle)
                (*handle)->release();
            ::operator delete(handle);
        }
    }

    string_constructWithCString(&w.label, D_006DFE78, &w.alloc);
    numberToReversedText(&w.number, D_006ADBF8++);
    string_append(&w.label, &w.number);
    string_destruct(&w.number);
    Octaword_fromText(&w.name, string_c_str(&w.label));
    string_destruct(&w.label);

    Child *child = (Child *)::operator new(sizeof(Child));
    w.value.lo = w.name.lo;
    w.value.hi = w.name.hi;
    Camera_construct_base(child, w.value);
    child->vt = DemoLauncherCamera_vtable;
    EntityTransform_construct(&child->pose);
    self->child = child;
    child->pos = (s128)basis;
    /* matching device: pack the offset from four float bit patterns. */
    Vec offset = (Vec)m2c_ee_vec4_bits(100.0f, 0.0f, 0.0f, 1.0f);
    child->origin = child->dir = __builtin_mips5900_vadd(15, basis, offset, basis);
    cameras_add(child);

    Link *link = (Link *)::operator new(sizeof(Link));
    link->vt = DemoLauncherCameraTarget_vtable;
    EntityTransform_construct(&link->pose);
    self->link = link;
    EntityTransform_construct(&w.pose);
    w.pose.pos = (s128)basis;
    Link *target = self->link;
    target->pose.pos = w.pose.pos;
    self->child->link = target;

    target->pose.rest = w.pose.rest;
    if (self->hasName())
        cameras_changeByName(&w.name, 0, settings->y);
}
}
