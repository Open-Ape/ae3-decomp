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
Params *enemy_System_findProfileOrDefault(const Name &) throw();
Table *enemy_System_acquireAnimSequences(const Name *, u8) throw();
Table *enemy_System_acquireClutSequences(const Name *) throw();
Model *_Znwj(u32) throw();
void Octaword_fromText(Name *, const char *) throw();
void Puppet_construct(Model *, Entity *, s128, s128, void *, const Name *) throw();
void Puppet_addShapes(Model *, void *) throw();
void Puppet_addCollision(Model *, void *) throw();
void Puppet_setCulling(Model *, s32) throw();
void Puppet_setDetailRange(Model *, s32, f32, f32) throw();
s32 enemy_System_getAnimAttributeTable() throw();
Matrix *Puppet_getMatrix(Model *) throw();
const Name *enemy_getCenterMarkName() throw();
s32 Puppet_findMark(Model *, const Name *) throw();
void Puppet_play(Model *, u8 *, s32, s32) throw();
void ClutAnimation_setClip(ClutAnimation *, void *) throw();
void Puppet_reserveSounds(Model *, s32) throw();
void Puppet_reserveEffects(Model *, s32) throw();
void enemy_MonkeyRobot_bindLooseParts(void *) throw();
void *NavGraph_findTriangle(void *, s128) throw();
void NavMover_start(void *, void *, const s128 *) throw();
const char *NavTriangle_getAreaName(void *) throw();
s32 enemyPoints_acquireAreaTriangles(const char *, s32 *) throw();
s32 tim2_getSize(s32, s32) throw();
void tim2_writeHeader(void *, s32, s32) throw();
void *MemoryManager_allocate(s32, const char *, const char *) throw();
s32 snprintf(char *, u32, const char *, ...) throw();
s32 strcmp(const char *, const char *) throw();
void *getTexDb() throw();
s32 TexDb_add(void *, const char *, void *, s32) throw();
s32 TexDb_findText(void *, const char *) throw();
void *getSceneManager() throw();
void *SceneManager_getFirst(void *) throw();
void Scene_addSubScreen(void *, void *) throw();
void enemy_MonkeyRobotMagazine_initialize(void *, s32) throw();
s32 Puppet_findNode(Model *, const Name *, s32) throw();
Matrix *Puppet_getLocalMatrices(Model *) throw();
f32 angleOfDirection(s128) throw();
s128 quadword_fromText(const char *) throw();
void enemy_MonkeyRobotBeamEmitter_initialize(void *, Model *, s32, s32) throw();
void enemy_MonkeyRobotDisplay_initialize(void *, Model *, s32, s32) throw();
void enemy_MonkeyRobotDisplay_tryStartDecoding(void *, s32) throw();
void FileList_construct(File *) throw();
void FileList_destruct(File *) throw();
s32 FileList_atEnd(File *) throw();
const char *FileList_getName(File *) throw();
void FileList_next(File *) throw();
s32 FileList_getData(File *) throw();
void **fileReader() throw();
s32 FileReader_listDirectory(void **, File *, const char *, const char *) throw();
const char *stageFiles_getDirectory() throw();
void PackageReader_construct(Reader *, s32) throw();
void PackageReader_destruct(Reader *) throw();
void PackageReader_getSection(Reader *, const char *, List *) throw();
void PackageSection_construct(List *) throw();
void PackageSection_destruct(List *) throw();
s32 PackageSection_getCount(List *) throw();
Entry *PackageSection_getEntry(List *, s32) throw();
extern void *navGraph_enemies;
extern const s128 D_006D3B20[2];
extern const s128 D_006D3B40[2];
extern const Name D_006D3B00, D_006D3B60, D_00734130;
extern const char D_006D3A50[], D_006D3B80[], D_006D3B90[], D_006D3BA8[], D_006D3BC0[], D_006D3BD0[], D_006D3BD8[];
extern const char D_006D3BE0[], D_006D3BE8[], D_006D3BF8[], D_006D3C00[];
}

/* Iterator over the files matching a folder and an extension. */
struct File {
    void *entries;
    File() { FileList_construct(this); }
    ~File() { FileList_destruct(this); }
    File *self() { return this; }
    s32 done() { return FileList_atEnd(this); }
    void next() { FileList_next(this); }
    s32 data() { return FileList_getData(this); }
    const char *name() { return FileList_getName(this); }
};

struct Reader {
    void *table;
    u8 pad[12];
    Reader(s32 data) { PackageReader_construct(this, data); }
    ~Reader() { PackageReader_destruct(this); }
};

struct List {
    void *items;
    s32 index;
    u8 pad[8];
    List() { PackageSection_construct(this); index = 0; }
    ~List() { PackageSection_destruct(this); }
    bool done() { return index >= PackageSection_getCount(this); }
    Entry *get() { return PackageSection_getEntry(this, index); }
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
    params = enemy_System_findProfileOrDefault(kind);
    clips = enemy_System_acquireAnimSequences(&params->key, 1);
    Name name = D_006D3B00;
    palettes = enemy_System_acquireClutSequences(&name);
    Model *m = _Znwj(0x180);
    Octaword_fromText(&name, 0);
    Puppet_construct(m, owner, a.q, b.q, params->second, &name);
    model = m;
    m->flag11D = false;
    m->flagBC = true;
    m->scale = scaled(size.q, 1.5f);
    Puppet_addShapes(m, params->first);
    if (params->extra)
        Puppet_addCollision(model, params->second);
    Puppet_setCulling(model, 1);
    Puppet_setDetailRange(model, 0, 0.0f, 1000.0f);
    model->resource = enemy_System_getAnimAttributeTable();
    Model *loaded = model;
    loaded->flagAC = true;
    loaded->distance = 20.0f;
    Puppet_reserveSounds(loaded, 4);
    Puppet_reserveEffects(model, 4);
    model->flag176 = false;
    world = *Puppet_getMatrix(model);
    enemy_MonkeyRobot_bindLooseParts(this);
    position = start = point(a.q);
    facing = b.q;
    direction = b.q;
    home = a.q;
    s32 found = Puppet_findMark(model, enemy_getCenterMarkName());
    index = found < 0 ? 0 : found;
    void *target = NavGraph_findTriangle(navGraph_enemies, a.q);
    if (target) {
        s32 count;
        base = origin;
        NavMover_start(attachment, target, &a.q);
        route = enemyPoints_acquireAreaTriangles(NavTriangle_getAreaName(target), &count);
    }
    Model *shared = model;
    shared->owner = data;
    m434 = shared;
    m4C4 = shared;
    m504 = shared;
    m5B4 = shared;
    m644 = shared;
    m690 = shared;
    Puppet_play(model, clips->get(0), 0, 1);
    primary.initialize(D_006D3B80, false, true);
    u8 *entry = palettes->get(2);
    ClutAnimation_setClip(&primary, (void *)((u32)entry + 16));
    secondary.initialize(D_006D3B90, false, false);
    ClutAnimation_setClip(&secondary, palettes->get(1));
    pixels = MemoryManager_allocate(tim2_getSize(256, 256), D_006D3BA8, D_006D3A50);
    tim2_writeHeader(pixels, 256, 256);
    snprintf((char *)&name, sizeof(name), D_006D3BC0, pixels);
    texture = TexDb_add(getTexDb(), (const char *)&name, pixels, 0);
    material = TexDb_findText(getTexDb(), D_006D3BD0);
    Scene_addSubScreen(SceneManager_getFirst(getSceneManager()), listener);
    s32 frames = params->duration;
    s32 aim = model->target;
    duration = frames;
    enemy_MonkeyRobotMagazine_initialize(effect18E0, aim);
    enemy_MonkeyRobotMagazine_initialize(effect1990, model->target);
    link.child = &child;
    child.ops->bind(&child, &link);
    bone = Puppet_findNode(model, &D_00734130, 0);
    Matrix *matrices = Puppet_getLocalMatrices(model);
    boneMatrix = matrices[bone];
    yaw = angleOfDirection(b.q);
    targetYaw = angleOfDirection(b.q);
    unk7D0 = unk7E0 = unk7DC = 0;
    value = quadword_fromText(D_006D3BD8);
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
    s32 body = Puppet_findMark(model, &bodyName);
    Name blendName = D_006D3B60;
    s32 blendIndex = Puppet_findMark(model, &blendName);
    enemy_MonkeyRobotBeamEmitter_initialize(blend, model, blendIndex, body);
    enemy_MonkeyRobotDisplay_initialize(surface, model, material, texture);

    File files;
    void **manager = fileReader();
    FileReader_listDirectory(manager, &files, stageFiles_getDirectory(), D_006D3BE0);
    for (; !files.done(); files.next()) {
        if (strcmp(D_006D3BE8, files.name()) == 0) {
            Reader reader(files.data());
            List list;
            PackageReader_getSection(&reader, D_006D3BF8, &list);
            for (; !list.done(); ++list.index) {
                if (strcmp(list.get()->name, D_006D3C00) == 0) {
                    enemy_MonkeyRobotDisplay_tryStartDecoding(surface, list.get()->value);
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
