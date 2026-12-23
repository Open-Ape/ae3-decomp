#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables vector arithmetic. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((mode(V4SI)));
typedef short Halves __attribute__((mode(V8HI)));
typedef long Pair __attribute__((mode(V2DI)));

static inline s32 Equal(s128 a, s128 b)
{
    Words eq = __builtin_mips5900_pceqw((Words)a, (Words)b);
    s128 mask = (s128)__builtin_mips5900_ppach((Halves)(s128)0, (Halves)eq);
    s64 difference = ~(s64)mask;
    s32 flag;
    /* matching device: keep the flag as a separate register value. */
    asm("sltiu %0,%1,1" : "=r"(flag) : "r"(difference));
    return flag;
}

/* A wrapped quadword: its loads and stores are independent of those of the names. */
struct Vector { s128 q; };
struct Name {
    s128 lo, hi;
};

struct Table {
    u8 pad[0x38];
    u8 **entries;
    s32 count;
    u8 *get(s32 index) const { return index < count ? entries[index] : 0; }
};

struct ClutAnimation {
    u8 data[0x58];
    void initialize(const char *, bool, bool);
};

/* Offsets inferred from the copies into the actor and the table lookups. */
struct Settings {
    u8 pad[0x40];
    Name clips;
    /* matching device: the union makes this name's load wait for the preceding store. */
    union { Name extraClips; char extraText[32]; };
    u8 pad80[0x20];
    Name palettes, texture;
    u8 padE0[0x60];
    Name model;
    char movement[4];
    bool noExtraClips() const { return Equal(extraClips.lo, 0) && Equal(extraClips.hi, 0); }
    bool noPalettes() const { return Equal(palettes.lo, 0) && Equal(palettes.hi, 0); }
    bool noTexture() const { return Equal(texture.lo, 0) && Equal(texture.hi, 0); }
};

struct Actor {
    void *vtable;
    u8 pad04[0x2C];
    Vector position;
    u8 pad40[0x18];
    u8 state[8];
    void *vtable60;
    Actor *owner64;
    void *vtable68;
    Actor *owner6C;
    void *vtable70;
    Actor *owner74;
    u8 pad78[8];
    Name name;
    Name model;
    Vector direction;
    u8 core[0x6C];
    s32 movement;
    u8 pad140[0x10];
    u8 height[4];
    f32 current, fitHeight, step;
    bool moving;
    u8 pad161[0x25];
    bool flying;
    u8 pad187[0x19];
    Name leader, root;
    u8 pad1E0[0x40];
    s32 hasRoot, hasLeader;
    u8 pad228[4];
    s32 link;
    u8 handle[0x100];
    Vector scale;
    u8 pad340[8];
    ClutAnimation texture, palette;
    u8 pad3F8[0x5A8];
    bool ownsSettings, hasPath;
    u8 pad9A2[0xE];
    u8 field9B0[0x150];
    bool active;
    u8 padB01[3];
    void *vtableB04;
    void *fieldB08;
};

extern "C" {
extern char D_006CF330[], D_006CF498[], EnemyEntity_vtable[], D_006A7C00[], EnemyEntity_default_vtable[], D_006A8050[], D_006A8038[], D_006A8020[];
extern s32 D_0063DA98;
/* matching device: the name is not const, so its copy stores after both loads. */
extern Name D_006CF460;
extern const char *D_006A7C08[], *D_006A7C0C;
void Entity_construct_base(Actor *, const char *, s32, const Name &, s32) throw();
void func_004A9160(u8 *) throw();
void *func_004A7418() throw();
void func_004A7074(void *, Actor *) throw();
void func_0017907C(u8 *) throw();
void func_004A9280(u8 *) throw();
void func_0018A620() throw();
Name Octaword_fromText(const char *) throw();
void *func_00189FB4(const Name &) throw();
Settings *func_0018A028(const Name *) throw();
s32 strncmp(const char *, const char *, u32) throw();
s128 func_00180E2C(const Vector *) throw();
void EntityHandle_assign(u8 *, s32) throw();
Table *func_0018A844(const Name *, u8) throw();
void func_0018A9DC(Table *, const Name *) throw();
Table *func_0018AADC(const Name *) throw();
void func_001793E4(u8 *, Actor *, void *, void *, Settings *, s32, Table *, Table *, s32, s32, s32, s32) throw();
void func_0017CFE8(ClutAnimation *, void *) throw();
}

static inline f32 GetY(s128 v)
{
    f32 y;
    /* matching device: extract the rotated Y lane as a float. */
    asm("sll %0,%1,0" : "=r"(y) : "r"((s128)__builtin_mips5900_prot3w((Words)v)));
    return y;
}

static inline s128 WithW(s128 v, f32 w)
{
    Words zw;
    /* matching device: pair the new W with Z. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(v));
    return (s128)__builtin_mips5900_pcpyld((Pair)__builtin_mips5900_prot3w(zw), (Pair)v);
}

static inline s128 Sub(s128 a, s128 b)
{
    return (s128)__builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)b);
}

extern "C" void EnemyEntity_default_construct(Actor *self, const Name &name, const char *type, Vector position, Vector direction, Vector scale)
{
    Name *slot = &self->name;
    Entity_construct_base(self, D_006CF330, 0xB10, name, 4);
    self->vtable = EnemyEntity_vtable;
    func_004A9160(self->state);
    self->owner64 = self;
    self->vtable60 = D_006A7C00;
    func_004A7074(func_004A7418(), self);
    self->owner6C = self;
    D_0063DA98++;
    self->owner74 = self;
    self->vtable = EnemyEntity_default_vtable;
    self->vtable68 = D_006A8050;
    self->vtable70 = D_006A8038;
    func_0017907C(self->core);
    self->ownsSettings = false;
    self->hasPath = false;
    func_004A9280(self->field9B0);
    self->active = true;
    self->fieldB08 = self->height;
    self->vtableB04 = D_006A8020;
    func_0018A620();
    self->name = Octaword_fromText(type);
    self->direction = direction;
    void *shared = func_00189FB4(Name(D_006CF460));
    Settings *settings = func_0018A028(slot);
    /* The first three bytes of the settings text select the kind of movement. */
    for (s32 i = 0; i < 3; ++i) {
        if (!strncmp(settings->movement, D_006A7C08[i], 3)) {
            self->movement = i;
            break;
        }
    }
    if (!strncmp(settings->movement, D_006A7C0C, 3)) {
        self->flying = true;
        self->fitHeight = GetY(Sub((s128)position.q, func_00180E2C(&position)));
        if (self->fitHeight == 0.0f)
            self->fitHeight = 20.0f;
    } else {
        self->flying = false;
        self->fitHeight = 0.0f;
    }
    self->current = self->fitHeight;
    self->moving = 1;
    self->step = 15.0f;
    self->position = position;
    EntityHandle_assign(self->handle, 0);
    self->link = 0;
    Table *clips;
    const Name *extra = &settings->extraClips;
    if (settings->noExtraClips()) {
        clips = func_0018A844(&settings->clips, 1);
    } else {
        clips = func_0018A844(extra, 0);
        func_0018A9DC(clips, &settings->clips);
        func_0018A9DC(clips, extra);
    }
    Table *palettes = 0;
    const Name *paletteName = &settings->palettes;
    if (!settings->noPalettes())
        palettes = func_0018AADC(paletteName);
    self->model = settings->model;
    Vector full = { WithW(scale.q, 1.0f) };
    self->scale = full;
    func_001793E4(self->core, self, &self->vtable68, shared, settings, 0, clips, palettes, 0, 0, 0, 0);
    if (palettes) {
        self->palette.initialize(D_006CF498, false, true);
        func_0017CFE8(&self->palette, palettes->get(2) + 0x10);
    }
    const Name *textureName = &settings->texture;
    if (!settings->noTexture()) {
        self->texture.initialize((const char *)textureName, false, false);
        func_0017CFE8(&self->texture, palettes->get(0));
    }
    self->leader = Octaword_fromText(0);
    self->hasRoot = 0;
    self->root = Octaword_fromText(0);
    self->hasLeader = 0;
}
