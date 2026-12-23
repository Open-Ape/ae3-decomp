#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

namespace simd {
struct Octaword { s128 lo, hi; };
struct Vector { s128 q; };
}
typedef simd::Octaword Name;
/* matching device: load both halves of a name before storing them. */
struct WordPair {
    s128 a, b;
    void operator=(const WordPair &o)
    {
        s128 low = o.a, high = o.b;
        a = low;
        b = high;
    }
};

/* matching device: the same with the halves loaded in the other order. */
struct PairHL {
    s128 a, b;
    void operator=(const PairHL &o)
    {
        s128 high = o.b, low = o.a;
        a = low;
        b = high;
    }
};

struct Entity;
struct Matrix { s128 rows[4]; };

/* Layouts inferred from the model setup calls and the animation tables. */
struct Params {
    u8 pad[0x40];
    Name key;
    u8 pad60[0xC0];
    u8 first[0x20], second[0x10C];
    s32 duration;
    u8 pad250[8];
    s32 extra;
};

struct Table {
    u8 pad[0x38];
    u8 **entries;
    s32 count;
    u8 *get(s32 index) const { return index < count ? entries[index] : 0; }
};

struct Model {
    u8 pad[0x10];
    void *owner;
    u8 pad14[4];
    s32 target;
    u8 pad1C[4];
    s32 resource;
    u8 pad24[0x5C];
    s128 scale;
    bool flag90;
    u8 pad91[0x1B];
    bool flagAC;
    u8 padAD[3];
    f32 distance;
    u8 padB4[8];
    bool flagBC;
    u8 padBD[0x60];
    bool flag11D;
    u8 pad11E[0x58];
    bool flag176;
};

struct ClutAnimation {
    u8 data[0x58];
    void initialize(const char *, bool, bool);
};

struct Entry { const char *name; s32 field4; s32 value; s32 fieldC; };

struct Child;
struct Link { Child *child; };
struct Child {
    struct Ops {
        u8 pad[0x34];
        s32 (*bind)(Child *, Link *);
    } *ops;
};

struct File;
struct Reader;
struct List;

extern "C" {
Params *func_0018A028(const Name &) throw();
Table *func_0018A844(const Name *, u8) throw();
Table *func_0018AADC(const Name *) throw();
Model *_Znwj(u32) throw();
void Octaword_fromText(Name *, const char *) throw();
void func_00275460(Model *, Entity *, s128, s128, void *, const Name *) throw();
void func_00275DD8(Model *, void *) throw();
void func_00275E64(Model *, void *) throw();
void func_00275EB8(Model *, s32) throw();
void func_00275EA0(Model *, s32, f32, f32) throw();
s32 func_0018A818() throw();
Matrix *func_00275FF8(Model *) throw();
const Name *func_004A06CC() throw();
s32 func_00277C40(Model *, const Name *) throw();
void func_00276DF4(Model *, u8 *, s32, s32) throw();
void func_0017CFE8(ClutAnimation *, void *) throw();
void func_0027735C(Model *, s32) throw();
void func_0027738C(Model *, s32) throw();
void func_001A8C9C(void *) throw();
void *func_0021D898(void *, s128) throw();
void func_00186E3C(void *, void *, const s128 *) throw();
const char *func_0021B500(void *) throw();
s32 func_0018B020(const char *, s32 *) throw();
s32 func_0031A9D8(s32, s32) throw();
void func_0031A9EC(void *, s32, s32) throw();
void *func_0036EDAC(s32, const char *, const char *) throw();
s32 snprintf(char *, u32, const char *, ...) throw();
s32 strcmp(const char *, const char *) throw();
void *func_0028A31C() throw();
s32 func_0028A3D0(void *, const char *, void *, s32) throw();
s32 func_0028A508(void *, const char *) throw();
void *func_00281870() throw();
void *func_00281994(void *) throw();
void func_0027F834(void *, void *) throw();
void func_001AC578(void *, s32) throw();
s32 func_00276380(Model *, const Name *, s32) throw();
Matrix *func_002764AC(Model *) throw();
f32 func_00359E48(s128) throw();
s128 func_0035A17C(const char *) throw();
void func_001ACCC4(void *, Model *, s32, s32) throw();
void func_001ACB38(void *, Model *, s32, s32) throw();
void func_001ACB80(void *, s32) throw();
void func_0024DA28(File *) throw();
void func_0024DAC0(File *) throw();
s32 func_0024DBAC(File *) throw();
const char *func_0024DBEC(File *) throw();
void func_0024DC54(File *) throw();
s32 func_0024DC68(File *) throw();
void **func_00252E1C() throw();
s32 func_00252BC4(void **, File *, const char *, const char *) throw();
const char *func_002559A0() throw();
void func_0026DD4C(Reader *, s32) throw();
void func_0026DDC8(Reader *) throw();
void func_0026DF38(Reader *, const char *, List *) throw();
void func_0026D030(List *) throw();
void func_0026D0D0(List *) throw();
s32 func_0026D120(List *) throw();
Entry *func_0026D214(List *, s32) throw();
extern void *D_00647B84;
extern const s128 D_006D3B20[2];
extern const s128 D_006D3B40[2];
extern const Name D_006D3B00, D_006D3B60, D_00734130;
extern const char D_006D3A50[], D_006D3B80[], D_006D3B90[], D_006D3BA8[], D_006D3BC0[], D_006D3BD0[], D_006D3BD8[];
extern const char D_006D3BE0[], D_006D3BE8[], D_006D3BF8[], D_006D3C00[];
}

/* Iterator over the files matching a folder and an extension. */
struct File {
    void *entries;
    File() { func_0024DA28(this); }
    ~File() { func_0024DAC0(this); }
    File *self() { return this; }
    s32 done() { return func_0024DBAC(this); }
    void next() { func_0024DC54(this); }
    s32 data() { return func_0024DC68(this); }
    const char *name() { return func_0024DBEC(this); }
};

struct Reader {
    void *table;
    u8 pad[12];
    Reader(s32 data) { func_0026DD4C(this, data); }
    ~Reader() { func_0026DDC8(this); }
};

struct List {
    void *items;
    s32 index;
    u8 pad[8];
    List() { func_0026D030(this); index = 0; }
    ~List() { func_0026D0D0(this); }
    bool done() { return index >= func_0026D120(this); }
    Entry *get() { return func_0026D214(this, index); }
};

/* The vector with its w lane set to one. */
static inline s128 point(s128 v)
{
    s128 zw = m2c_ee_ppacw_bits(1.0f, v);
    return m2c_ee_pcpyld(m2c_ee_prot3w(zw), v);
}

static inline s128 scaled(s128 v, f32 t)
{
    Vec a = (Vec)v;
    return (s128)__builtin_mips5900_vmulf(15, a, t, a);
}

namespace enemy {
namespace zak_srb_nrm {

struct BaseProcess {
    void *vtable;
    Entity *parent;
    u8 pad8[0x2C];
    Params *params;
    Model *model;
    u8 pad3C[4];
    s128 start, position;
    s32 index;
    u8 pad64[0x4C];
    Table *clips, *palettes;
    u8 padB8[0x2E8];
    s32 route;
    u8 pad3A4[0xC];
    u8 attachment[0x60];
    void *base;
    u8 pad414[0xC];
    u8 origin[0x14];
    Model *m434;
    u8 pad438[0x8C];
    Model *m4C4;
    u8 pad4C8[0x3C];
    Model *m504;
    u8 pad508[0xAC];
    Model *m5B4;
    u8 pad5B8[0x8C];
    Model *m644;
    u8 data[0x48];
    Model *m690;
    u8 pad694[0x88];
    void *cursor;
    u8 pad720[8];
    u8 buffer[0x4C];
    u8 listener[0x34];
    void *pixels;
    s32 texture, material;
    u8 pad7B4[8];
    f32 duration;
    u8 pad7C0[4];
    bool flag7C4, flag7C5;
    u8 pad7C6[0xA];
    s32 unk7D0;
    f32 yaw, targetYaw;
    s32 unk7DC, unk7E0;
    s32 bone;
    u8 pad7E8[8];
    s128 home, direction;
    Matrix world, boneMatrix;
    s128 facing;
    s32 unk8A0, unk8A4;
    u8 pad8A8[8];
    s128 value;
    Name state;
    s32 unk8E0, unk8E4, unk8E8, unk8EC;
    u8 pad8F0[0xF0];
    ClutAnimation primary, secondary;
    u8 padA90[0x40];
    Link link;
    u8 padAD4[0xC];
    Child child;
    u8 padAE4[0xDFC];
    u8 effect18E0[0xB0], effect1990[0xB0];
    u8 surface[0x48], blend[0x48];

    void initialize(Entity *, const simd::Octaword &, const simd::Octaword &, const simd::Vector &, const simd::Vector &,
                    const simd::Vector &);
};

void BaseProcess::initialize(Entity *owner, const simd::Octaword &, const simd::Octaword &kind, const simd::Vector &a,
                             const simd::Vector &b, const simd::Vector &size)
{
    parent = owner;
    params = func_0018A028(kind);
    clips = func_0018A844(&params->key, 1);
    Name name = D_006D3B00;
    palettes = func_0018AADC(&name);
    Model *m = _Znwj(0x180);
    Octaword_fromText(&name, 0);
    func_00275460(m, owner, a.q, b.q, params->second, &name);
    model = m;
    m->flag11D = false;
    m->flagBC = true;
    m->scale = scaled(size.q, 1.5f);
    func_00275DD8(m, params->first);
    if (params->extra)
        func_00275E64(model, params->second);
    func_00275EB8(model, 1);
    func_00275EA0(model, 0, 0.0f, 1000.0f);
    model->resource = func_0018A818();
    Model *loaded = model;
    loaded->flagAC = true;
    loaded->distance = 20.0f;
    func_0027735C(loaded, 4);
    func_0027738C(model, 4);
    model->flag176 = false;
    world = *func_00275FF8(model);
    func_001A8C9C(this);
    position = start = point(a.q);
    facing = b.q;
    direction = b.q;
    home = a.q;
    s32 found = func_00277C40(model, func_004A06CC());
    index = found < 0 ? 0 : found;
    void *target = func_0021D898(D_00647B84, a.q);
    if (target) {
        s32 count;
        base = origin;
        func_00186E3C(attachment, target, &a.q);
        route = func_0018B020(func_0021B500(target), &count);
    }
    Model *shared = model;
    shared->owner = data;
    m434 = shared;
    m4C4 = shared;
    m504 = shared;
    m5B4 = shared;
    m644 = shared;
    m690 = shared;
    func_00276DF4(model, clips->get(0), 0, 1);
    primary.initialize(D_006D3B80, false, true);
    u8 *entry = palettes->get(2);
    func_0017CFE8(&primary, (void *)((u32)entry + 16));
    secondary.initialize(D_006D3B90, false, false);
    func_0017CFE8(&secondary, palettes->get(1));
    pixels = func_0036EDAC(func_0031A9D8(256, 256), D_006D3BA8, D_006D3A50);
    func_0031A9EC(pixels, 256, 256);
    snprintf((char *)&name, sizeof(name), D_006D3BC0, pixels);
    texture = func_0028A3D0(func_0028A31C(), (const char *)&name, pixels, 0);
    material = func_0028A508(func_0028A31C(), D_006D3BD0);
    func_0027F834(func_00281994(func_00281870()), listener);
    s32 frames = params->duration;
    s32 aim = model->target;
    duration = frames;
    func_001AC578(effect18E0, aim);
    func_001AC578(effect1990, model->target);
    link.child = &child;
    child.ops->bind(&child, &link);
    bone = func_00276380(model, &D_00734130, 0);
    Matrix *matrices = func_002764AC(model);
    boneMatrix = matrices[bone];
    yaw = func_00359E48(b.q);
    targetYaw = func_00359E48(b.q);
    unk7D0 = unk7E0 = unk7DC = 0;
    value = func_0035A17C(D_006D3BD8);
    /* matching device: the empty statements below only order the stores around the
     * two name copies. They emit no instruction. */
    Name bodyName;
    unk8A0 = 0;
    *(WordPair *)&state = *(const WordPair *)D_006D3B20;
    asm("" : "+m"(unk8E0) : "m"(unk8E0), "m"(((s128 *)&bodyName)[1]));
    asm("" : "+m"(model) : "m"(unk8A0), "m"(state), "m"(((s128 *)&bodyName)[1]), "m"(unk8E4), "m"(model));
    asm("" : "+m"(unk8E0) : "m"(unk8E0), "m"(unk8E4));
    unk8A4 = 0;
    asm("" : "+m"(model) : "m"(bodyName), "m"(unk8A0), "m"(state), "m"(unk8E4), "m"(model));
    *(PairHL *)&bodyName = *(const PairHL *)D_006D3B40;
    unk8E0 = 0;
    unk8E4 = 0;
    unk8E8 = 0;
    unk8EC = 0;
    flag7C4 = false;
    flag7C5 = false;
    s32 body = func_00277C40(model, &bodyName);
    Name blendName = D_006D3B60;
    s32 blendIndex = func_00277C40(model, &blendName);
    func_001ACCC4(blend, model, blendIndex, body);
    func_001ACB38(surface, model, material, texture);

    File files;
    void **manager = func_00252E1C();
    func_00252BC4(manager, &files, func_002559A0(), D_006D3BE0);
    for (; !files.done(); files.next()) {
        if (strcmp(D_006D3BE8, files.name()) == 0) {
            Reader reader(files.data());
            List list;
            func_0026DF38(&reader, D_006D3BF8, &list);
            for (; !list.done(); ++list.index) {
                if (strcmp(list.get()->name, D_006D3C00) == 0) {
                    func_001ACB80(surface, list.get()->value);
                    break;
                }
            }
            break;
        }
    }
    cursor = buffer;
}

}
}
