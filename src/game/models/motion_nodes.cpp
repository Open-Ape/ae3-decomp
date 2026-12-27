/*
 * The table of all motions, the sounds and effects that belong to them, and the packs of monkeys for menus and mini games
 * (motion_nodes.h). The file has its name from MotNodeStruct, the names of the nodes that a motion moves.
 */
#include "game/models/motion_nodes.h"
#include "game/models/animator.h"
#include "game/models/puppet.h"
#include "game/models/remora_object.h"
#include "game/models/scene.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef simd::Floats Floats;

/* matching device: the constant register of the vector unit, (0, 0, 0, 1) */
register Floats unit asm("vf0");

inline void *operator new(u32, void *place) throw() { return place; }

struct PackLoaders;             /* all loaders of files that consist of packs */
struct SoundPlayer;
struct EffectObject;

/* What a loader knows of its file once the file is open. */
struct PackFileInfo {
    u8 unknown_00[0x14];
    s32 largestPack;            /* 0x14: bytes */
    s32 packedPlace;            /* 0x18: probably greater than 0 if the packs are compressed */
};

/* A file in a pack. */
struct ArchiveFile {
    simd::Octaword name;        /* 0x00 */
    void *data;                 /* 0x20 */
    s32 size;                   /* 0x24 */
    s32 unknown_28[2];
};                              /* 0x30 */

struct ArchiveReader;

extern "C" {
void *memmove(void *, const void *, u32) throw();
void *malloc(u32);
void free(void *);
s32 strncmp(const char *, const char *, u32);
char *strcpy(char *, const char *);
s32 atoi(const char *);
f32 atoff(const char *);
void operator_delete(void *memory) throw();           /* operator delete */
void *malloc_alloc_oom_malloc(u32 size);                      /* malloc without memory: asks for more or stops */
void _ZdlPv(void *);
void Puppet_destruct(Puppet *self);
simd::Octaword Octaword_fromText(const char *text) throw();
void simd_fromText(simd::Octaword *out, const char *text) throw() asm("Octaword_fromText");

/* Loaders. A loader keeps some packs of one file in memory and reads the next ones in the background. */
PackLoaders *fileReader() throw();
s32 FileReader_getDefaultAllocator(PackLoaders *self) throw();       /* the memory that they share */
s32 FileReader_openChunkFile(PackLoaders *self, const char *file, s32 memory, s32 headerSize, s32 packSize, s32 packs) throw(); /* a new one */
s32 FileReader_closeChunkFile(PackLoaders *self, s32 loader) throw();                       /* ends one */
void FileReader_requestChunk(PackLoaders *self, s32 loader, s32 pack) throw();            /* asks for a pack */
s32 FileReader_releaseChunk(PackLoaders *self, s32 loader, s32 pack) throw();             /* gives a pack back */
void *FileReader_getChunk(PackLoaders *self, s32 loader, s32 pack) throw();           /* the pack in memory, 0 while it is not there */
s32 FileReader_updateChunkFiles(PackLoaders *self, u8 waits) throw();                         /* goes on loading; waits: until all is there */
PackFileInfo *FileReader_getChunkFileHead(PackLoaders *self, s32 loader) throw();
void FileReader_setChunkSize(PackLoaders *self, s32 loader, s32 packSize, s32 packs, s32 packedPlace) throw(); /* takes the memory */

/* The files in a pack */
void ArchiveReader_construct(ArchiveReader *self, void *pack) throw();
void ArchiveReader_destruct(ArchiveReader *self) throw();
void ArchiveReader_addResources(ArchiveReader *self) throw();       /* makes its models, textures and motions known to the game */
void ArchiveReader_removeResources(ArchiveReader *self) throw();
s32 ArchiveReader_getModelCount(ArchiveReader *self) throw();
ArchiveFile *ArchiveReader_getModel(ArchiveReader *self, s32 index) throw();
s32 ArchiveReader_getMotionCount(ArchiveReader *self) throw();
ArchiveFile *ArchiveReader_getMotion(ArchiveReader *self, s32 index) throw();
void *ArchiveReader_getIpcData(ArchiveReader *self, s32 index) throw();
void *ArchiveReader_getXmlData(ArchiveReader *self, s32 index) throw();
s32 ArchiveReader_getXmlSize(ArchiveReader *self, s32 index) throw();

/* Sounds */
s32 sound_playAt(const simd::Octaword *name, u128 position, s32, s32, u8 lasts, s32, u8, f32 volume); /* starts one: its handle */
s32 SHandle_isAlive(s32 sound) throw();               /* whether it still plays, in the lower 8 bits */
SoundPlayer *SHandle_h2p(s32 sound) throw();
void SoundEffect_keepAlive(SoundPlayer *self) throw();      /* it goes on; without this call it stops after two frames */

/* Effects */
s32 EffectHandle_isAlive(const EffectHandle *self) throw();        /* whether it is still there */
s32 *EffectHandle_following(EffectHandle *self) throw();             /* its countdown and the values behind it */

/* Marks of a model */
s32 LocatorSet_find(ModelMarks *self, const simd::Octaword *mark) throw();    /* the number of a mark, or -1 */
s32 LocatorSet_getMatrix(ModelMarks *self, s32 mark, Matrix *out) throw();         /* its matrix in the world */

/* Pools and the hash table of names */
void MemoryPool_construct(MotionPool *self, s32 size, s32 countInBlock, s32) throw();
void *MemoryPool_allocate(MotionPool *self) throw();
void MemoryPool_free(MotionPool *self, void *thing) throw();
void NameMap_construct(void **names) throw();
MotionMap::Entry *NameMap_find(void **names, const simd::Octaword *name) throw();
void NameMap_add(void **names, const simd::Octaword *name, MotionMap::Entry *entry) throw();
void NameMap_remove(void **names, const simd::Octaword *name) throw();

/* Motion files: tracks of keys, each for the node with its name. The files are used where they were loaded. */
s32 I3dMotionData_offsetsToPointers(void *data) throw();                      /* prepares a file; not 0: it is none */
s32 I3dMotionData_getTrackCount(void *data) throw();                      /* how many tracks */
const char *I3dMotionData_getTrackName(void *data, u16 track) throw();   /* the name of a track */
s32 I3dMotionData_findTrack(void *data, const char *name) throw();    /* the track with this name or -1 */
f32 I3dMotionData_getLength(void *data) throw();                      /* the length in seconds */
void I3dMotionData_sample(void *data, I3mPosture_s *out, s32 parts, f32 time) throw();
void I3dMotionData_blendInto(void *data, I3mPosture_s *out, s32 parts, f32 time, f32 share) throw();
/* Motion streams, by their number */
I3dMotion *motStream_createActorMotion(s32 stream) throw();               /* a new view of it */
s32 motStream_countActorNodes(s32 stream) throw();                      /* how many tracks */
const simd::Octaword *motStream_getActorNode(s32 stream, s32 track) throw(); /* the name of a track */

void Puppet_constructInScene(Puppet *self, Entity *owner, const simd::Octaword *scene, simd::Vector position,
                             simd::Vector direction, const simd::Octaword *model, const simd::Octaword *motion) throw();

extern const char MonkeyPacks_liteFile[], MonkeyPacks_bookFile[];
extern const simd::Octaword MonkeyPacks_sceneOfRelease, MonkeyPacks_sceneOfDelete;     /* "default" */
extern const char MonkeyPacks_noName[];                     /* "" */
extern const char EffectEvent_applyRotDefault[];            /* "1" */
extern const char EffectEvent_markPrefix[];                 /* "mark_" */
extern const u128 SoundEvent_NAME, SoundEvent_VOLUME;
extern const u128 EffectEvent_NAME, EffectEvent_MARK, EffectEvent_RELEASE, EffectEvent_ROT, EffectEvent_APPLY_ROT;
extern const simd::Octaword EffectEvent_oneshot, EffectEvent_kill;
extern const void *MotionEventPlayer_vtable[], *MotionEventFilter_vtable[], *I3dMotion_vtable[], *I3dFileMotion_vtable[];

/* Texts for SoundEvent_read and EffectEvent_read, copied from the constants at the first call. */
extern s8 SoundEvent_tagsReady, EffectEvent_tagsReady;
extern u128 SoundEvent_tags[2], EffectEvent_tags[5];
extern s8 motionTable_ready;
extern MotionTable motionTable;

/* Functions of this file that only it uses. */
Puppet *MonkeyPacks_makePuppet(MonkeyPacks *self, s32 slot, const simd::Octaword &scene);
s32 eventText_splitWords(s8 *text, s8 **words, s32 limit) throw();
u8 SoundEvent_read(SoundEvent *self, const MotionEvent *event, const MotionProperty *arguments) throw();
bool EffectEvent_read(EffectEvent *self, const MotionEvent *event, const MotionProperty *arguments) throw();
bool EffectEvent_resolve(EffectEvent *self, Model *model) throw();
void effect_keepAlive(EffectHandle *effect, s32 atEnd) throw();
s32 soundEvent_start(const SoundEvent *self, u128 position, u8 lasts, f32 volume) throw();
void MotionEventSlots_forgetEndedEffects(MotionEventSlots *self) throw();
EffectSlot *MotionEventSlots_findEffect(MotionEventSlots *self, MotionEvent *event) throw();
EffectSlot *MotionEventSlots_getFreeEffect(MotionEventSlots *self) throw();
void MotionEventSlots_forgetEndedSounds(MotionEventSlots *self) throw();
SoundSlot *MotionEventSlots_findSound(MotionEventSlots *self, MotionEvent *event) throw();
SoundSlot *MotionEventSlots_getFreeSound(MotionEventSlots *self) throw();
MotNodeStruct *MotNodeLists_add(MotNodeLists *self, MotNodeStruct *nodes) throw();
void MotNodeLists_remove(MotNodeLists *self, MotNodeStruct *nodes) throw();
void MotNodeLists_construct(MotNodeLists *self, const void *allocator) throw();
void MotNodeLists_destructAllocator(void *allocator) throw();
s32 MotNodeStruct_equals(const MotNodeStruct *a, const MotNodeStruct *b) throw();
void MotionTable_construct(MotionTable *self);
void *MotionTable_getData(MotionTable *self, u32 motion) throw();
s32 MotionTable_hasEvents(MotionTable *self, s32 motion) throw();
void MotionTable_setEvents(MotionTable *self, s32 motion, const MotionEvents *events) throw();
s32 MotionTable_getKind(MotionTable *self, u32 motion) throw();
s32 MotionTable_getStream(MotionTable *self, u32 motion) throw();
MotNodeStruct *MotionTable_getNodes(MotionTable *self, u32 motion) throw();
void MotionMap_construct(MotionMap *self, s32 limit) throw();
MotionMap::Entry *MotionMap_find(MotionMap *self, const simd::Octaword *name) throw();
s32 MotionMap_erase(MotionMap *self, s32 motion) throw();
s32 MotionMap_add(MotionMap *self, const simd::Octaword *name, void *data) throw();
s32 MotionMap_addStream(MotionMap *self, const simd::Octaword *name, s32 stream) throw();
void MotionMap_remove(MotionMap *self, const simd::Octaword *name, void *data) throw();
const simd::Octaword *MotionMap_findProperty(MotionMap *self, s32 motion, u128 name) throw();
void MotionMap_visitEvents(MotionMap *self, s32 motion, MotionEventReceiver *receiver, f32 time, f32 span) throw();
u8 MotionMap_getEvent(MotionMap *self, s32 motion, s32 index, MotionEvent **event, MotionProperty **arguments) throw();
s32 MotionMap_insert(MotionMap *self, const simd::Octaword *name, MotionInfo *info) throw();
void MotionInfoPool_construct(MotionPool *self, s32 countInBlock, s32) throw();
s32 AnxMotion_getSize(const MotionEvents *events) throw();
void EffectEvent_construct(EffectEvent *self) throw();
}

/* Reads the files of a pack; it lives as long as somebody looks into the pack. */
struct ArchiveReader {
    void *archive;

    ArchiveReader(void *pack) { ArchiveReader_construct(this, pack); }
    ArchiveReader(const ArchiveReader &);
    ~ArchiveReader() { ArchiveReader_destruct(this); }
};

/* ------------------------------------------------- Packs of monkeys ------------------------------------------------- */

/* matching device: the place of a slot is worked out in bytes and added to the begin of the list. */
template <class T> static inline T &slotOf(T *list, s32 slot) { return *(T *)(slot * 4 + (u32)list); }

/* matching device: the same with the begin of the list first. */
template <class T> static inline T &atSlot(T *list, s32 slot) { return *(T *)((u8 *)list + (slot << 2)); }

/* The model and the puppet of a slot lie behind its number of the monkey. */
static inline Model *&modelOf(s32 *monkey) { return *(Model **)(monkey + MONKEY_PACKS_LIMIT); }
static inline Puppet *&puppetOf(s32 *monkey) { return *(Puppet **)(monkey + 2 * MONKEY_PACKS_LIMIT); }

static inline Model *&modelAt(s32 *monkeys, s32 slot) { return modelOf(&slotOf(monkeys, slot)); }
static inline Puppet *&puppetAt(s32 *monkeys, s32 slot) { return puppetOf(&slotOf(monkeys, slot)); }

extern "C" void MonkeyPacks_destruct_base(MonkeyPacks *self)
{
    MonkeyPacks_close(self);
}

extern "C" void MonkeyPacks_destruct(MonkeyPacks *self)
{
    MonkeyPacks_close(self);
}

/* Opens the file and waits for its header (0x40 bytes), which says how large the largest pack is: each slot gets so much memory. */
extern "C" void MonkeyPacks_open(MonkeyPacks *self, s32 file, s32 count)
{
    self->count = count;
    const char *path = file == MONKEY_PACKS_LITE ? MonkeyPacks_liteFile : MonkeyPacks_bookFile;
    PackLoaders *loaders = fileReader();
    self->loader = FileReader_openChunkFile(loaders, path, FileReader_getDefaultAllocator(fileReader()), 0x40, -1, -1);
    FileReader_updateChunkFiles(loaders, true);
    PackFileInfo *info = FileReader_getChunkFileHead(loaders, self->loader);
    FileReader_setChunkSize(loaders, self->loader, info->largestPack, count, info->packedPlace);
}

extern "C" void MonkeyPacks_close(MonkeyPacks *self)
{
    for (s32 i = 0; i < self->count; ++i) {
        if (atSlot(self->monkeys, i) != -1)
            MonkeyPacks_release(self, i);
    }
    if (self->count > 0)
        FileReader_closeChunkFile(fileReader(), self->loader);
    self->count = 0;
}

extern "C" s32 MonkeyPacks_request(MonkeyPacks *self, s32 monkey)
{
    s32 slot = -1;
    PackLoaders *loaders = fileReader();
    s32 count = self->count;
    for (s32 i = 0; i < count; ++i) {
        s32 &free = slotOf(self->monkeys, i);
        if (free == -1) {
            free = monkey;
            /* matching device: the store stays in front of the load of loader. */
            while (0) {}
            FileReader_requestChunk(loaders, self->loader, monkey);
            slot = i;
            break;
        }
    }
    return slot;
}

/* If the slot has a model or a puppet, the models, textures and motions of the pack are taken out of the game too. The model is
 * looked for in the scene "default", whatever scene it was made in. */
extern "C" void MonkeyPacks_release(MonkeyPacks *self, s32 slot)
{
    s32 *monkeys = self->monkeys;
    PackLoaders *loaders = fileReader();
    simd::Octaword name;
    if (slotOf(monkeys, slot) == -1)
        return;
    if (FileReader_getChunk(loaders, self->loader, slotOf(monkeys, slot)) &&
        (modelAt(monkeys, slot) || puppetAt(monkeys, slot))) {
        ArchiveReader reader(FileReader_getChunk(loaders, self->loader, slotOf(monkeys, slot)));
        ArchiveReader_removeResources(&reader);
    }
    FileReader_releaseChunk(loaders, self->loader, slotOf(monkeys, slot));
    slotOf(monkeys, slot) = -1;
    if (modelAt(monkeys, slot)) {
        SceneManager *scenes = getSceneManager();
        name = MonkeyPacks_sceneOfRelease;
        Scene_deleteModel(SceneManager_find(scenes, name), modelAt(monkeys, slot));
        modelAt(monkeys, slot) = 0;
    }
    Puppet *puppet = puppetAt(monkeys, slot);
    if (puppet) {
        Puppet_destruct(puppet);
        _ZdlPv(puppet);
        puppetAt(monkeys, slot) = 0;
    }
}

extern "C" s32 MonkeyPacks_isLoaded(MonkeyPacks *self, s32 slot, u8 waits)
{
    s32 &monkey = slotOf(self->monkeys, slot);
    if (monkey != -1) {
        PackLoaders *loaders = fileReader();
        if (FileReader_getChunk(loaders, self->loader, monkey))
            return true;
        if (waits) {
            FileReader_updateChunkFiles(loaders, true);
            return true;
        }
    }
    return false;
}

extern "C" simd::Octaword MonkeyPacks_getMotionName(MonkeyPacks *self, s32 slot, s32 index)
{
    s32 &monkey = slotOf(self->monkeys, slot);
    if (monkey != -1) {
        PackLoaders *loaders = fileReader();
        if (FileReader_getChunk(loaders, self->loader, monkey)) {
            ArchiveReader reader(FileReader_getChunk(loaders, self->loader, monkey));
            if (ArchiveReader_getMotionCount(&reader) >= index + 1)
                return ArchiveReader_getMotion(&reader, index)->name;
        }
    }
    return Octaword_fromText(MonkeyPacks_noName);
}

static inline void setIdentity(SceneMatrix &matrix)
{
    u128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    u128 y = m2c_ee_pcpyud(w, 0);
    u128 x = m2c_ee_prot3w(y);
    u128 z = m2c_ee_prot3w(x);
    matrix.w = w;
    matrix.y = y;
    matrix.x = x;
    matrix.z = z;
}

/* The first model of the pack is the body; the others are attached to it. */
extern "C" Model *MonkeyPacks_createModel(MonkeyPacks *self, s32 slot, const simd::Octaword &scene)
{
    s32 *monkeys = self->monkeys;
    s32 *monkey = &slotOf(monkeys, slot);
    if (*monkey != -1) {
        PackLoaders *loaders = fileReader();
        if (FileReader_getChunk(loaders, self->loader, *monkey)) {
            /* matching device: the matrix is made in one place and handed on in another. */
            SceneMatrix copy, matrix;
            ArchiveReader reader(FileReader_getChunk(loaders, self->loader, *monkey));
            ArchiveReader_addResources(&reader);
            Scene *where = SceneManager_find(getSceneManager(), scene);
            ArchiveFile *body = ArchiveReader_getModel(&reader, 0);
            Matrix_construct(&matrix);
            setIdentity(matrix);
            copy = matrix;
            modelOf(monkey) = Scene_createModel(where, body->name, copy, 0);
            for (s32 i = 1; i < ArchiveReader_getModelCount(&reader); ++i)
                Model_attach(modelOf(&slotOf(monkeys, slot)), &ArchiveReader_getModel(&reader, i)->name);
            return atSlot(self->models, slot);
        }
    }
    return 0;
}

extern "C" Model *MonkeyPacks_getModel(MonkeyPacks *self, s32 slot)
{
    s32 *monkey = &slotOf(self->monkeys, slot);
    return *monkey != -1 ? modelOf(monkey) : 0;
}

/* Takes the model out of the scene "default" and keeps the pack in memory. Nothing calls it. */
extern "C" void MonkeyPacks_deleteModel(MonkeyPacks *self, s32 slot)
{
    s32 *monkey = &slotOf(self->monkeys, slot);
    if (*monkey != -1) {
        simd::Octaword name;
        ArchiveReader reader(FileReader_getChunk(fileReader(), self->loader, *monkey));
        ArchiveReader_removeResources(&reader);
        SceneManager *scenes = getSceneManager();
        name = MonkeyPacks_sceneOfDelete;
        Scene_deleteModel(SceneManager_find(scenes, name), modelOf(monkey));
        modelOf(monkey) = 0;
    }
}

extern "C" Puppet *MonkeyPacks_makePuppet(MonkeyPacks *self, s32 slot, const simd::Octaword &scene)
{
    s32 *monkey = &slotOf(self->monkeys, slot);
    if (*monkey != -1) {
        PackLoaders *loaders = fileReader();
        if (FileReader_getChunk(loaders, self->loader, *monkey)) {
            simd::Octaword motion;
            ArchiveReader reader(FileReader_getChunk(loaders, self->loader, *monkey));
            ArchiveReader_addResources(&reader);
            /* The bodies of apes and bosses are named sb..._ape... and sb..._bos...; only they become puppets. */
            const char *type = (const char *)&ArchiveReader_getModel(&reader, 0)->name;
            if (!(type[0] == 's' && type[1] == 'b' && type[5] == '_' &&
                  ((type[6] == 'a' && type[7] == 'p' && type[8] == 'e') ||
                   (type[6] == 'b' && type[7] == 'o' && type[8] == 's'))))
                return 0;
            Puppet *puppet = (Puppet *)operator new(sizeof(Puppet));
            Floats forward;
            /* matching device: a register of the vector unit is reserved. The two masks replace every lane: (0, 0, 1, 0). */
            asm("" : "=j"(forward));
            forward = __builtin_mips5900_vsub(11, unit, unit, forward);
            forward = __builtin_mips5900_vaddbc(4, unit, unit, 8, forward);
            simd::Vector position, direction;
            position = (u128)m2c_ee_vec4_bits(0, 0, 0, 1.0f);
            direction = (u128)forward;
            ArchiveFile *body = ArchiveReader_getModel(&reader, 0);
            simd_fromText(&motion, MonkeyPacks_noName);
            Puppet_constructInScene(puppet, 0, &scene, position, direction, &body->name, &motion);
            for (s32 i = 1; i < ArchiveReader_getModelCount(&reader); ++i)
                Puppet_attachModel(puppet, &ArchiveReader_getModel(&reader, i)->name);
            return puppet;
        }
    }
    return 0;
}

extern "C" Puppet *MonkeyPacks_createPuppet(MonkeyPacks *self, s32 slot, const simd::Octaword &scene)
{
    Puppet *puppet = MonkeyPacks_makePuppet(self, slot, scene);
    if (puppet)
        atSlot(self->puppets, slot) = puppet;
    return puppet;
}

extern "C" Puppet *MonkeyPacks_getPuppet(MonkeyPacks *self, s32 slot)
{
    s32 *monkey = &slotOf(self->monkeys, slot);
    return *monkey != -1 ? puppetOf(monkey) : 0;
}

/* The pack stays in memory; MonkeyPacks_createPuppet can be called again. */
extern "C" void MonkeyPacks_deletePuppet(MonkeyPacks *self, s32 slot)
{
    s32 *monkey = &slotOf(self->monkeys, slot);
    if (*monkey != -1) {
        ArchiveReader reader(FileReader_getChunk(fileReader(), self->loader, *monkey));
        Puppet *&kept = puppetOf(monkey);
        ArchiveReader_removeResources(&reader);
        if (kept) {
            Puppet *puppet = kept;
            Puppet_destruct(puppet);
            _ZdlPv(puppet);
            kept = 0;
        }
    }
}

extern "C" void *MonkeyPacks_getIpcData(MonkeyPacks *self, s32 slot)
{
    s32 *monkey = &slotOf(self->monkeys, slot);
    if (*monkey != -1) {
        PackLoaders *loaders = fileReader();
        if (FileReader_getChunk(loaders, self->loader, *monkey)) {
            ArchiveReader reader(FileReader_getChunk(loaders, self->loader, *monkey));
            return ArchiveReader_getIpcData(&reader, 0);
        }
    }
    return 0;
}

extern "C" void *MonkeyPacks_getXmlData(MonkeyPacks *self, s32 slot)
{
    s32 *monkey = &slotOf(self->monkeys, slot);
    if (*monkey != -1) {
        PackLoaders *loaders = fileReader();
        if (FileReader_getChunk(loaders, self->loader, *monkey)) {
            ArchiveReader reader(FileReader_getChunk(loaders, self->loader, *monkey));
            return ArchiveReader_getXmlData(&reader, 0);
        }
    }
    return 0;
}

extern "C" s32 MonkeyPacks_getXmlSize(MonkeyPacks *self, s32 slot)
{
    s32 *monkey = &slotOf(self->monkeys, slot);
    if (*monkey != -1) {
        PackLoaders *loaders = fileReader();
        if (FileReader_getChunk(loaders, self->loader, *monkey)) {
            ArchiveReader reader(FileReader_getChunk(loaders, self->loader, *monkey));
            return ArchiveReader_getXmlSize(&reader, 0);
        }
    }
    return 0;
}

/* ------------------------------------------- Sounds and effects of motions ------------------------------------------- */

/* Cuts a text into words at blanks and tabs: ends each word with a 0 in place and stores where it begins. Returns how many. */
extern "C" s32 eventText_splitWords(s8 *text, s8 **words, s32 limit)
{
    s32 count = 0;
    u32 first;
    while ((first = *(u8 *)text)) {
        s8 letter = first;
        while (letter == ' ' || letter == '\t')
            letter = *++text;
        if (!*text)
            break;
        *words++ = text;
        ++count;
        while (*text && *text != ' ' && *text != '\t')
            ++text;
        if (*text)
            *text++ = 0;
        if (count == limit)
            break;
    }
    return count;
}

/* Reads the arguments of "SE". The first one with a name counts. Returns 0 if there is no NAME. */
extern "C" u8 SoundEvent_read(SoundEvent *self, const MotionEvent *event, const MotionProperty *arguments)
{
    enum { TAG_NAME, TAG_VOLUME, TAGS };

    if (!SoundEvent_tagsReady) {
        SoundEvent_tags[TAG_NAME] = SoundEvent_NAME;
        SoundEvent_tags[TAG_VOLUME] = SoundEvent_VOLUME;
        SoundEvent_tagsReady = 1;
    }
    s32 seen = 0;
    for (s32 i = 0; i < event->argumentCount; ++i) {
        for (s32 tag = 0; tag < TAGS; ++tag) {
            if (sameName(SoundEvent_tags[tag], arguments[i].name)) {
                s32 bit = 1 << tag;
                if (seen & bit)
                    continue;
                seen |= bit;
                switch (tag) {
                case TAG_NAME:
                    self->name = arguments[i].value;
                    break;
                case TAG_VOLUME:
                    self->volume = atoff((const char *)&arguments[i].value);
                    break;
                }
                break;
            }
        }
    }
    if (!(seen & (1 << TAG_VOLUME)))
        self->volume = 1.0f;
    return seen & (1 << TAG_NAME);
}

/* Reads the texts of "EFFECT". Returns false if NAME or MARK is missing; the others have defaults. */
extern "C" bool EffectEvent_read(EffectEvent *self, const MotionEvent *event, const MotionProperty *arguments)
{
    enum { TAG_NAME, TAG_MARK, TAG_RELEASE, TAG_ROT, TAG_APPLY_ROT, TAGS };

    if (!EffectEvent_tagsReady) {
        EffectEvent_tags[TAG_NAME] = EffectEvent_NAME;
        EffectEvent_tags[TAG_MARK] = EffectEvent_MARK;
        EffectEvent_tags[TAG_RELEASE] = EffectEvent_RELEASE;
        EffectEvent_tags[TAG_ROT] = EffectEvent_ROT;
        EffectEvent_tags[TAG_APPLY_ROT] = EffectEvent_APPLY_ROT;
        /* matching device: volatile keeps this behind the texts. */
        *(volatile s8 *)&EffectEvent_tagsReady = 1;
    }
    s32 seen = 0;
    for (s32 i = 0; i < event->argumentCount; ++i) {
        for (s32 tag = 0; tag < TAGS; ++tag) {
            if (sameName(EffectEvent_tags[tag], arguments[i].name)) {
                s32 bit = 1 << tag;
                if (seen & bit)
                    continue;
                seen |= bit;
                switch (tag) {
                case TAG_NAME:
                    self->name = arguments[i].value;
                    break;
                case TAG_MARK:
                    self->mark = arguments[i].value;
                    break;
                case TAG_RELEASE:
                    self->release = arguments[i].value;
                    break;
                case TAG_ROT:
                    self->angles = arguments[i].value;
                    break;
                case TAG_APPLY_ROT:
                    self->applyRotation = arguments[i].value;
                    break;
                }
                break;
            }
        }
    }
    if (!(seen & (1 << TAG_RELEASE))) {
        /* matching device: copied by way of a local. */
        simd::Octaword oneshot;
        oneshot = EffectEvent_oneshot;
        self->release = oneshot;
    }
    if (!(seen & (1 << TAG_ROT)))
        self->angles = Octaword_fromText(0);
    if (!(seen & (1 << TAG_APPLY_ROT)))
        self->applyRotation = Octaword_fromText(EffectEvent_applyRotDefault);
    return (seen & 3) == 3;
}

/* A name whose copy may be the same memory as anything else. */
struct AnyName : simd::Octaword {
    AnyName() {}
    /* matching device: the compiler's copy does not wait for the stores in front of it. */
    AnyName(const simd::Octaword &other) { __builtin_memcpy(this, &other, sizeof(simd::Octaword)); }
};

/* 1 if the two halves of a name are the same. */
static inline s32 sameHalf(u128 a, u128 b)
{
    s64 difference;
    asm("nor %0,$0,%1" : "=r"(difference) : "r"(m2c_ee_ppach(0, m2c_ee_pceqw(a, b))));
    /* matching device: the test and its result share t7, so that no move stands between them. */
    register s64 equal asm("t7") = difference == 0;
    register s32 result asm("t7");
    s32 same = result;
    return same;
}

static inline bool hasRelease(const EffectEvent *self, const simd::Octaword &release)
{
    return sameHalf(self->release.lo, release.lo) && sameHalf(self->release.hi, release.hi);
}

static inline bool hasNoAngles(const EffectEvent *self) { return sameHalf(self->angles.lo, 0) && sameHalf(self->angles.hi, 0); }

/* Finds the node or mark of the model and turns the texts of the arguments into numbers. Returns false if the model has no such
 * place. */
extern "C" bool EffectEvent_resolve(EffectEvent *self, Model *model)
{
    self->onNode = strncmp((const char *)&self->mark, EffectEvent_markPrefix, 5) != 0;
    if (self->onNode)
        self->place = Animator_findNode(model->animator, &self->mark);
    else
        self->place = LocatorSet_find(Model_getMarks(model), &self->mark);
    self->atEnd = EFFECT_ONESHOT;
    {
        AnyName kill = EffectEvent_kill;
        if (hasRelease(self, kill))
            self->atEnd = EFFECT_KILL;
    }
    self->rotation = unit;
    const char *angles = (const char *)&self->angles;
    if (!hasNoAngles(self)) {
        AnyName copy;
        s8 *text = (s8 *)&copy;
        s8 *words[3];
        strcpy((char *)text, angles);
        if (eventText_splitWords(text, words, 3) == 3) {
            f32 x = atoff((char *)words[0]) * 0.01745329f;
            f32 y = atoff((char *)words[1]) * 0.01745329f;
            f32 z = atoff((char *)words[2]) * 0.01745329f;
            s128 xy = m2c_ee_ppacw_bits(y, x);
            s128 zw = m2c_ee_ppacw_bits(1.0f, z);
            self->rotation = (u128)m2c_ee_ppacw(zw, xy);
        }
    }
    self->turns = atoi((const char *)&self->applyRotation) != 0;
    return self->place >= 0;
}

/* The countdown of an effect. RunningEffect_countFollowing counts it down in each frame and ends the effect at 0. */
struct EffectCountdown {
    s32 frames;                 /* 0x00 (0xC8 in the effect) */
    s32 atEnd;                  /* 0x04: EffectRelease */
    s32 unknown_08[3];
    s32 unknown_14;             /* 0x14 */
};

/* Lets an effect live for two more frames. While its event lasts this is called in every frame; afterwards nobody calls it and
 * the effect ends in the way of atEnd. */
extern "C" void effect_keepAlive(EffectHandle *effect, s32 atEnd)
{
    if (EffectHandle_isAlive(effect)) {
        EffectCountdown *countdown = (EffectCountdown *)EffectHandle_following(effect);
        countdown->atEnd = atEnd;
        countdown->frames = 2;
        countdown->unknown_14 = 0;
    }
}

/* Starts the sound of an event at a place in the world and returns its handle. lasts: it has a slot and an end. */
extern "C" s32 soundEvent_start(const SoundEvent *self, u128 position, u8 lasts, f32 volume)
{
    s32 sound = sound_playAt(&self->name, position, 0x40, 0x40, lasts, 0, 0, volume);
    /* matching device: keeps the call from becoming a jump. */
    asm("" : "+r"(sound));
    return sound;
}

inline MotionEventPlayer::MotionEventPlayer(Model *model, s32 kinds, MotionEventFilter *filter, MotionEventSlots *slots)
    : vtable(MotionEventPlayer_vtable), model(model), kinds(kinds), filter(filter), slots(slots) {}

/* The filter that allows everything. */
struct AllEvents {
    const void **vtable;

    AllEvents() : vtable(MotionEventFilter_vtable) {}
    AllEvents(const AllEvents &);
};

static inline void visit(MotionTable *table, u32 motion, MotionEventPlayer *player, f32 time, f32 span)
{
    MotionTable_visitEvents(table, motion, (MotionEventReceiver *)player, time, span);
}

extern "C" void motionEvents_play(u32 motion, f32 time, f32 span, Model *model, s32 kinds, MotionEventFilter *filter,
                                  MotionEventSlots *slots)
{
    MotionTable table = *getMotionTable();
    AllEvents all;
    MotionEventPlayer player(model, kinds, filter ? filter : (MotionEventFilter *)&all, slots);
    if (span < 0.0f) {
        time += span;
        span = -span;
    }
    I3dMotionHandle view(motion);
    f32 length = view.motion->getLength();
    if (time < 0.0f)
        time += length;
    if (length <= time)
        time -= length;
    /* The motion begins again at its end: the rest of the span is taken from its begin. */
    f32 end = time + span;
    if (length <= end) {
        visit(&table, motion, &player, time, length - time);
        visit(&table, motion, &player, 0.0f, end - length);
    } else {
        visit(&table, motion, &player, time, span);
    }
}

MotionEventSlots::~MotionEventSlots() throw()
{
    MotionEventSlots_freeEffects(this);
    MotionEventSlots_freeSounds(this);
}

inline EffectEvent::EffectEvent() throw() { EffectEvent_construct(this); }

extern "C" void MotionEventSlots_reserveEffects(MotionEventSlots *self, u32 count)
{
    if (self->effects == 0) {
        self->effects = new EffectSlot[count];
        self->effectCount = count;
    }
}

extern "C" void MotionEventSlots_freeEffects(MotionEventSlots *self)
{
    operator_delete(self->effects);
    self->effectCount = 0;
}

/* A slot whose effect has ended does not belong to its event any more. */
extern "C" void MotionEventSlots_forgetEndedEffects(MotionEventSlots *self)
{
    for (s32 i = 0; i < self->effectCount; ++i) {
        if (self->effects[i].event && !EffectHandle_isAlive(&self->effects[i].effect))
            self->effects[i].event = 0;
    }
}

/* The slot of an event that goes on, or 0. */
extern "C" EffectSlot *MotionEventSlots_findEffect(MotionEventSlots *self, MotionEvent *event)
{
    for (s32 i = 0; i < self->effectCount; ++i) {
        if (self->effects[i].event == event)
            return &self->effects[i];
    }
    return 0;
}

extern "C" EffectSlot *MotionEventSlots_getFreeEffect(MotionEventSlots *self)
{
    for (s32 i = 0; i < self->effectCount; ++i) {
        if (!EffectHandle_isAlive(&self->effects[i].effect))
            return &self->effects[i];
    }
    return 0;
}

extern "C" void MotionEventSlots_reserveSounds(MotionEventSlots *self, u32 count)
{
    SoundSlot *&sounds = self->sounds;
    if (sounds == 0) {
        sounds = new SoundSlot[count];
        self->soundCount = count;
    }
}

extern "C" void MotionEventSlots_freeSounds(MotionEventSlots *self)
{
    operator_delete(self->sounds);
    self->soundCount = 0;
}

extern "C" void MotionEventSlots_forgetEndedSounds(MotionEventSlots *self)
{
    for (s32 i = 0; i < self->soundCount; ++i) {
        if (self->sounds[i].event && !(u8)SHandle_isAlive(self->sounds[i].sound))
            self->sounds[i].event = 0;
    }
}

extern "C" SoundSlot *MotionEventSlots_findSound(MotionEventSlots *self, MotionEvent *event)
{
    for (s32 i = 0; i < self->soundCount; ++i) {
        if (self->sounds[i].event == event)
            return &self->sounds[i];
    }
    return 0;
}

extern "C" SoundSlot *MotionEventSlots_getFreeSound(MotionEventSlots *self)
{
    for (s32 i = 0; i < self->soundCount; ++i) {
        SoundSlot *slot = self->sounds + i;
        if (!(u8)SHandle_isAlive(slot->sound))
            return &self->sounds[i];
    }
    return 0;
}

/* motionEvents_play with these slots. Nothing calls it. */
extern "C" void MotionEventSlots_play(MotionEventSlots *self, u32 motion, Model *model, s32 kinds, MotionEventFilter *filter,
                                      f32 time, f32 span)
{
    motionEvents_play(motion, time, span, model, kinds, filter, self);
}

/* -------------------------------------------------- Table of motions -------------------------------------------------- */

/* The std::vector of the compiler's library, as far as the lists of nodes use it. */
template <class Pointer> struct VectorIterator {
    Pointer at;

    VectorIterator() : at(Pointer()) {}
    explicit VectorIterator(const Pointer &at) : at(at) {}
    const Pointer &base() const { return at; }
    VectorIterator &operator++() { ++at; return *this; }
    VectorIterator operator+(s32 count) const { return VectorIterator(at + count); }
    MotNodeStruct *&operator*() const { return *at; }
};

typedef VectorIterator<MotNodeStruct **> NodesIterator;

static inline bool operator!=(const NodesIterator &a, const NodesIterator &b) { return a.base() != b.base(); }

extern "C" void MotNodeLists_insert(MotNodeLists *self, NodesIterator position, MotNodeStruct *const &nodes);

static inline void pushBack(MotNodeLists *list, MotNodeStruct *const &nodes)
{
    if (list->finish != list->limit) {
        new (list->finish) MotNodeStruct *(nodes);
        ++list->finish;
    } else {
        MotNodeLists_insert(list, NodesIterator(list->finish), nodes);
    }
}

static inline void deleteNodes(MotNodeStruct *nodes)
{
    if (nodes) {
        MemoryManager_free(nodes->names);
        operator_delete(nodes);
    }
}

/* If there is an equal list of nodes already, the new one is deleted and the old one gets one more user. Returns the list to
 * use. */
extern "C" MotNodeStruct *MotNodeLists_add(MotNodeLists *self, MotNodeStruct *nodes)
{
    MotNodeLists *same = self;
    for (u32 i = 0;; ++i) {
        if (!(i < self->size())) {
            ++nodes->users;
            pushBack(same, nodes);
            return nodes;
        }
        if (MotNodeStruct_equals((*self)[i], nodes)) {
            deleteNodes(nodes);
            ++(*self)[i]->users;
            return (*self)[i];
        }
    }
}

template <class T> static inline T *copyItems(const T *first, const T *last, T *out)
{
    memmove(out, first, sizeof(T) * (last - first));
    return out + (last - first);
}

static inline NodesIterator copyRange(NodesIterator first, NodesIterator last, NodesIterator out)
{
    return NodesIterator(copyItems<MotNodeStruct *>(first.base(), last.base(), out.base()));
}

static inline NodesIterator eraseNodes(MotNodeLists *list, NodesIterator position)
{
    if (position + 1 != NodesIterator(list->finish))
        copyRange(position + 1, NodesIterator(list->finish), position);
    --list->finish;
    return position;
}

/* One user less; the last one takes the list with it. */
extern "C" void MotNodeLists_remove(MotNodeLists *self, MotNodeStruct *nodes)
{
    for (NodesIterator i(self->start); i != NodesIterator(self->finish); ++i) {
        if (*i == nodes) {
            if (--nodes->users <= 0) {
                deleteNodes(nodes);
                eraseNodes(self, i);
            }
            return;
        }
    }
}

/* What the constructors of std::vector and of the pool get for their last argument. */
struct NoAllocator {
    NoAllocator() {}
    NoAllocator(const NoAllocator &) {}
    ~NoAllocator() {}
};

static inline void constructPool(MotionPool *pool, s32 size, s32 countInBlock, s32 unknown, const NoAllocator & = NoAllocator())
{
    MemoryPool_construct(pool, size, countInBlock, unknown);
}

/* An empty std::vector. */
struct EmptyNodeLists : MotNodeLists {
    EmptyNodeLists() { start = 0; finish = 0; limit = 0; }
};

/* Room for 512 motions. Nothing calls this copy. */
extern "C" void MotionTable_construct_base(MotionTable *self)
{
    MotionMap *map = (MotionMap *)operator new(sizeof(MotionMap));
    MotionMap_construct(map, 512);
    constructPool(&map->infoPool, 0x40, 64, 0);
    MotNodeLists *lists = new EmptyNodeLists;
    self->map = map;
    map->nodeLists = lists;
}

extern "C" void MotionTable_construct(MotionTable *self)
{
    u8 allocator[0x10];
    MotionMap *map = (MotionMap *)operator_new(sizeof(MotionMap));
    MotionMap_construct(map, 512);
    MotionInfoPool_construct(&map->infoPool, 64, 0);
    MotNodeLists *lists = (MotNodeLists *)operator_new(sizeof(MotNodeLists));
    MotNodeLists_construct(lists, allocator);
    MotNodeLists_destructAllocator(allocator);
    map->nodeLists = lists;
    self->map = map;
}

/* The table is made in the first call. */
extern "C" MotionTable *getMotionTable() throw()
{
    if (!motionTable_ready) {
        MotionTable_construct(&motionTable);
        motionTable_ready = 1;
    }
    return &motionTable;
}

/* Probably the destructor: the table stays until the game ends. Nothing calls it. */
extern "C" void MotionTable_destruct(MotionTable *)
{
}

extern "C" s32 MotionTable_add(MotionTable *self, const simd::Octaword *name, void *data)
{
    return MotionMap_add(self->map, name, data);
}

extern "C" s32 MotionTable_addStream(MotionTable *self, const simd::Octaword *name, s32 stream)
{
    return MotionMap_addStream(self->map, name, stream);
}

static inline s32 numberOf(MotionTable *self, const simd::Octaword *name)
{
    MotionMap::Entry *entry = MotionMap_find(self->map, name);
    s32 number = -1;
    if (entry)
        number = entry->number;
    return number;
}

extern "C" s32 MotionTable_find(MotionTable *self, const simd::Octaword *name)
{
    return numberOf(self, name);
}

/* The same function once more. Nothing calls it. */
extern "C" s32 MotionTable_findUncalled(MotionTable *self, const simd::Octaword *name)
{
    return numberOf(self, name);
}

extern "C" void MotionTable_remove(MotionTable *self, const simd::Octaword *name, void *data)
{
    MotionMap_remove(self->map, name, data);
}

extern "C" void MotionTable_removeNumber(MotionTable *self, s32 motion)
{
    MotionMap *map = self->map;
    MotNodeLists_remove(map->nodeLists, map->numbers.entries[motion]->info->nodes);
    MemoryPool_free(&map->infoPool, map->numbers.entries[motion]->info);
    MotionMap_erase(map, motion);
}

/* The file of a motion, 0 for a stream. */
extern "C" void *MotionTable_getData(MotionTable *self, u32 motion)
{
    return self->map->numbers.entries[motion]->info->data;
}

/* The name as a C text and as an Octaword. */
extern "C" const char *MotionTable_getNameText(MotionTable *self, u32 motion)
{
    return (const char *)&self->map->numbers.entries[motion]->info->name;
}

extern "C" const simd::Octaword *MotionTable_getName(MotionTable *self, u32 motion)
{
    return &self->map->numbers.entries[motion]->info->name;
}

extern "C" s32 MotionTable_hasEvents(MotionTable *self, s32 motion)
{
    return self->map->numbers.entries[motion]->info->events.header != 0;
}

extern "C" void MotionTable_setEvents(MotionTable *self, s32 motion, const MotionEvents *events)
{
    self->map->numbers.entries[motion]->info->events = *events;
}

extern "C" s32 MotionTable_getKind(MotionTable *self, u32 motion)
{
    return self->map->numbers.entries[motion]->info->kind;
}

extern "C" s32 MotionTable_getStream(MotionTable *self, u32 motion)
{
    return self->map->numbers.entries[motion]->info->stream;
}

/* Goes through all motions of an "anx" section. The first events that a motion gets stay; the section must stay in memory. */
extern "C" void MotionTable_addEvents(MotionTable *self, MotionEventsFile *file)
{
    s32 count = file->motionCount;
    u8 *at = (u8 *)(file + 1);
    for (s32 i = 0; i < count; ++i) {
        MotionEvents events;
        events.header = (MotionEventsHeader *)at;
        events.properties = (MotionProperty *)((MotionEventsHeader *)at + 1);
        events.first = (MotionEvent *)(events.properties + ((MotionEventsHeader *)at)->propertyCount);
        s32 motion = MotionTable_find(self, (simd::Octaword *)at);
        if (motion >= 0 && !MotionTable_hasEvents(self, motion))
            MotionTable_setEvents(self, motion, &events);
        at += AnxMotion_getSize(&events);
    }
}

extern "C" void MotionTable_visitEvents(MotionTable *self, s32 motion, MotionEventReceiver *receiver, f32 time, f32 span)
{
    MotionMap_visitEvents(self->map, motion, receiver, time, span);
}

/* All properties of a motion. Returns the list, 0 for none. Nothing calls it. */
extern "C" MotionProperty *MotionTable_getProperties(MotionTable *self, s32 motion, s32 *count)
{
    MotionInfo *info = self->map->numbers.entries[motion]->info;
    MotionEventsHeader *header = info->events.header;
    if (header) {
        *count = header->propertyCount;
        return info->events.properties;
    }
    *count = 0;
    return 0;
}

/* Nothing calls it. */
extern "C" s32 MotionTable_getPropertyCount(MotionTable *self, s32 motion)
{
    MotionEventsHeader *header = self->map->numbers.entries[motion]->info->events.header;
    return header ? header->propertyCount : 0;
}

extern "C" const simd::Octaword *MotionTable_findProperty(MotionTable *self, s32 motion, u128 name)
{
    return MotionMap_findProperty(self->map, motion, name);
}

/* The value with this place in the list. Nothing calls it. */
extern "C" const simd::Octaword *MotionTable_getPropertyValue(MotionTable *self, s32 motion, s32 index)
{
    return &self->map->numbers.entries[motion]->info->events.properties[index].value;
}

extern "C" MotNodeStruct *MotionTable_getNodes(MotionTable *self, u32 motion)
{
    return self->map->numbers.entries[motion]->info->nodes;
}

extern "C" s32 MotionTable_getEventCount(MotionTable *self, s32 motion)
{
    MotionEventsHeader *header = self->map->numbers.entries[motion]->info->events.header;
    return header ? header->eventCount : 0;
}

extern "C" s32 MotionTable_getEvent(MotionTable *self, s32 motion, s32 index, MotionEvent **event, MotionProperty **arguments)
{
    return MotionMap_getEvent(self->map, motion, index, event, arguments);
}

/* The view of a motion file. The one of a stream belongs to another file: motStream_createActorMotion makes it. */
struct I3dFileMotion {
    const void **vtable;
    void *data;
    MotNodeStruct *nodes;

    I3dFileMotion(void *data, MotNodeStruct *nodes) : vtable(I3dFileMotion_vtable), data(data), nodes(nodes) {}
};

I3dMotionHandle::I3dMotionHandle(u32 number)
{
    MotionTable *table = getMotionTable();
    switch (MotionTable_getKind(table, number)) {
    case MOTION_FILE:
        motion = (I3dMotion *)new I3dFileMotion(MotionTable_getData(table, number), MotionTable_getNodes(table, number));
        break;
    case MOTION_STREAM:
        motion = motStream_createActorMotion(MotionTable_getStream(table, number));
        break;
    }
}

/* I3dPosture_fillMatrices with the first two arguments exchanged. targets: which node gets which posture; 0: only the first posture, for
 * node 0. Nothing calls it. */
extern "C" void postures_toMatrices(Matrix *local, const I3mPosture_s *postures, const u16 *targets)
{
    struct { u16 count, node; } one;
    if (!targets) {
        one.node = 0;
        one.count = 1;
        targets = &one.count;
    }
    I3dPosture_fillMatrices(postures, local, targets);
}

/* How many motions there can be. Nothing calls it. */
extern "C" s32 MotionTable_getLimit(MotionTable *self)
{
    return self->map->numbers.limit;
}

/* Whether there is a motion with this number. Nothing calls it. */
extern "C" s32 MotionTable_isUsed(MotionTable *self, s32 motion)
{
    MotionMap *map = self->map;
    if (motion < 0 || motion >= map->numbers.limit)
        return 0;
    return map->numbers.entries[motion] != 0;
}

/* What a receiver does with events that do not interest it. */
extern "C" void MotionEventReceiver_onBegin(MotionEventReceiver *, MotionEvent *, MotionProperty *)
{
}

extern "C" void MotionEventReceiver_onEnd(MotionEventReceiver *, MotionEvent *, MotionProperty *)
{
}

extern "C" void MotionEventReceiver_onInside(MotionEventReceiver *, MotionEvent *, MotionProperty *)
{
}

/* ------------------------------------- Inline functions of the classes above ------------------------------------- */

extern "C" void EffectEvent_construct(EffectEvent *)
{
}

extern "C" s32 MotionEventFilter_allowsSound(MotionEventFilter *, MotionEvent *, SoundEvent *)
{
    return true;
}

extern "C" s32 MotionEventFilter_allowsEffect(MotionEventFilter *, MotionEvent *, EffectEvent *)
{
    return true;
}

extern "C" void MotionEventPlayer_onBegin(MotionEventPlayer *self, MotionEvent *event, MotionProperty *arguments)
{
    MotionEventPlayer_play(self, event, arguments);
}

/* Without slots an event is played only once, at its begin. */
extern "C" void MotionEventPlayer_onEnd(MotionEventPlayer *self, MotionEvent *event, MotionProperty *arguments)
{
    if (self->slots)
        MotionEventPlayer_play(self, event, arguments);
}

extern "C" void MotionEventPlayer_onInside(MotionEventPlayer *self, MotionEvent *event, MotionProperty *arguments)
{
    if (self->slots)
        MotionEventPlayer_play(self, event, arguments);
}

/* Starts the sound of an event. With slots and an end the event keeps the sound: each further call sets the count of frames in
 * the sound back to 0. When it reaches 2 the sound ends, so it stops two frames after the last call. The filter is asked in every
 * call and can change the arguments. */
extern "C" void MotionEventPlayer_playSound(MotionEventPlayer *self, MotionEvent *event, const MotionProperty *arguments)
{
    SoundEvent sound;
    SoundSlot *slot = 0;
    SoundEvent *used = &sound;
    if (self->slots) {
        MotionEventSlots_forgetEndedSounds(self->slots);
        slot = MotionEventSlots_findSound(self->slots, event);
        if (!slot) {
            slot = MotionEventSlots_getFreeSound(self->slots);
            if (!slot)
                return;
            slot->event = event;
            if (!SoundEvent_read(&slot->arguments, event, arguments))
                return;
        }
        sound = slot->arguments;
    } else if (!SoundEvent_read(&sound, event, arguments)) {
        return;
    }
    if (self->filter->allowsSound(event, used)) {
        if (self->slots && event->end >= 0.0f) {
            if ((u8)SHandle_isAlive(slot->sound)) {
                SHandle_h2p(slot->sound);
                SoundEffect_keepAlive(SHandle_h2p(slot->sound));
            } else {
                slot->sound = soundEvent_start(used, self->model->matrix.row[3], true, used->volume);
            }
        } else {
            soundEvent_start(used, self->model->matrix.row[3], false, used->volume);
        }
    }
}

/* Turning the three angles of ROT into a matrix */
extern "C" {
s128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);         /* a vector from four numbers */
f32 simd_getX(Floats vector);                       /* its elements */
f32 simd_getY(Floats vector);
f32 simd_getZ(Floats vector);
s128 simd_withW(s128 vector, f32 w);                 /* the vector with another w */
u128 simd_multiplyQuaternions(u128 a, u128 b);                     /* the product of two quaternions */
Matrix *Matrix_fromQuaternion(Matrix *out, u128 quaternion);    /* the matrix of a quaternion */
f32 fastSin(f32);
f32 fastCos(f32);

/* The place of an effect in the world. */
struct EffectPlace {
    Matrix matrix;              /* 0x00 */
    simd::Vector scale;         /* 0x40 */
};

EffectPlace *EffectHandle_placement(EffectHandle *effect);
void EffectPlacement_setMatrix(EffectPlace *self, const Matrix *matrix);    /* puts it there; the scale is taken out of the matrix */
EffectHandle *effects_playWithMatrix(EffectHandle *out, const simd::Octaword *name, const Matrix *matrix);   /* starts an effect */
}

static inline u128 quaternion(u128 axis, f32 halfAngle)
{
    f32 sine = fastSin(halfAngle);
    Floats scaled = __builtin_mips5900_vmulf(15, (Floats)axis, sine, __builtin_mips5900_vpromotef(sine));
    return simd_withW((s128)scaled, fastCos(halfAngle));
}

/* The turns around z, y and x multiplied in this order. Radians. */
static inline u128 quaternionOfAngles(u128 angles)
{
    u128 x = quaternion(simd_Vector_make(1.0f, 0.0f, 0.0f, 0.0f), simd_getX((Floats)angles) * 0.5f);
    u128 y = quaternion(simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f), simd_getY((Floats)angles) * 0.5f);
    u128 z = quaternion(simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f), simd_getZ((Floats)angles) * 0.5f);
    return simd_multiplyQuaternions(simd_multiplyQuaternions(z, y), x);
}

static inline Matrix rotationOf(u128 quaternion)
{
    Matrix matrix;
    return *Matrix_fromQuaternion(&matrix, quaternion);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix product;
    Matrix_multiply(&product, &a, &b);
    return product;
}

/* Only the position of a matrix. */
static inline Matrix positionOf(const Matrix &matrix)
{
    Matrix identity;
    u128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    u128 y = m2c_ee_pcpyud(w, 0);
    u128 x = m2c_ee_prot3w(y);
    u128 z = m2c_ee_prot3w(x);
    identity.row[3] = w;
    identity.row[0] = x;
    identity.row[1] = y;
    identity.row[2] = z;
    Matrix position = identity;
    position.row[3] = matrix.row[3];
    return position;
}

/* matching device: a name whose copy is an assignment, so that the address of the new one stays in use. */
struct EffectName : simd::Octaword {
    EffectName(const simd::Octaword &other) { *(simd::Octaword *)this = other; }
};

/* Starts the effect of an event at its node or mark. With slots it is moved there again in every call while the event lasts;
 * after the last call it ends in the way of RELEASE. The filter is asked in every call and can change the arguments. */
extern "C" void MotionEventPlayer_playEffect(MotionEventPlayer *self, MotionEvent *event, const MotionProperty *arguments)
{
    EffectSlot *slot = 0;
    EffectEvent effect;
    EffectEvent *used = &effect;
    if (self->slots) {
        MotionEventSlots_forgetEndedEffects(self->slots);
        if (event->end >= 0)
            slot = MotionEventSlots_findEffect(self->slots, event);
        if (!slot) {
            slot = MotionEventSlots_getFreeEffect(self->slots);
            if (!slot)
                return;
            slot->event = event;
            if (!EffectEvent_read(&slot->arguments, event, arguments) || !EffectEvent_resolve(&slot->arguments, self->model))
                return;
        }
        effect = slot->arguments;
    } else if (!EffectEvent_read(&effect, event, arguments) || !EffectEvent_resolve(&effect, self->model)) {
        return;
    }
    if (!self->filter->allowsEffect(event, used))
        return;

    Matrix place;
    if (used->onNode) {
        Model *model = self->model;
        place = model->matrix * Animator_getModelMtxArray(model->animator)[used->place];
    } else if (!LocatorSet_getMatrix(Model_getMarks(self->model), used->place, &place)) {
        return;
    }
    place = place * rotationOf(quaternionOfAngles(used->rotation));

    EffectName name = used->name;
    EffectHandle started;
    if (self->slots) {
        EffectPlace *kept = EffectHandle_placement(&slot->effect);
        if (EffectHandle_isAlive(&slot->effect)) {
            EffectPlacement_setMatrix(kept, &place);
        } else {
            effects_playWithMatrix(&started, &name, &place);
            slot->effect = started;
            *kept = *EffectHandle_placement(&slot->effect);
        }
        if (!used->turns) {
            u128 scale = kept->scale;
            Matrix position = positionOf(place);
            kept->matrix.row[0] = position.row[0];
            kept->matrix.row[1] = position.row[1];
            kept->matrix.row[2] = position.row[2];
            kept->matrix.row[3] = (u128)simd_withW((u128)position.row[3], 1.0f);
            kept->scale = scale;
        }
        effect_keepAlive(&slot->effect, used->atEnd);
    } else if (used->turns) {
        effects_playWithMatrix(&started, &name, &place);
    } else {
        Matrix position = positionOf(place);
        effects_playWithMatrix(&started, &name, &position);
    }
}

/* Memory of the vectors */
static inline void *allocateBytes(u32 size)
{
    void *memory = malloc(size);
    if (memory == 0)
        memory = malloc_alloc_oom_malloc(size);
    return memory;
}

static inline MotNodeStruct **allocateNodes(u32 count)
{
    return count == 0 ? 0 : (MotNodeStruct **)allocateBytes(count * sizeof(MotNodeStruct *));
}

static inline void freeNodes(MotNodeStruct **nodes, u32 count)
{
    if (count != 0)
        free(nodes);
}

template <class T> static inline T *copyItemsBackward(const T *first, const T *last, T *out)
{
    const s32 count = last - first;
    memmove(out - count, first, sizeof(T) * count);
    return out - count;
}

static inline NodesIterator copyRangeBackward(NodesIterator first, NodesIterator last, NodesIterator out)
{
    return NodesIterator(copyItemsBackward<MotNodeStruct *>(first.base(), last.base(), out.base()));
}

/* std::vector::_M_insert_aux: puts an element in front of `position`; a full list first moves to memory of twice the size. */
extern "C" void MotNodeLists_insert(MotNodeLists *self, NodesIterator position, MotNodeStruct *const &nodes)
{
    if (self->finish != self->limit) {
        new (self->finish) MotNodeStruct *(*(self->finish - 1));
        ++self->finish;
        MotNodeStruct *copy = nodes;
        copyRangeBackward(position, NodesIterator(self->finish - 2), NodesIterator(self->finish - 1));
        *position.base() = copy;
    } else {
        const u32 count = u32(self->finish - self->start);
        const u32 limit = count != 0 ? 2 * count : 1;
        NodesIterator start(allocateNodes(limit));
        NodesIterator finish(start);
        finish = copyRange(NodesIterator(self->start), position, start);
        new (finish.base()) MotNodeStruct *(nodes);
        ++finish;
        finish = copyRange(position, NodesIterator(self->finish), finish);
        freeNodes(self->start, self->limit - self->start);
        self->start = start.base();
        self->finish = finish.base();
        self->limit = start.base() + limit;
    }
}

/* An empty map for so many motions. */
extern "C" void MotionMap_construct(MotionMap *self, s32 limit)
{
    s32 size = limit * 4;
    NameMap_construct(&self->names);
    MotionMap::Numbers *numbers = &self->numbers;
    MemoryPool_construct(&self->entryPool, sizeof(MotionMap::Entry), 64, 0);
    self->numbers.entries = (MotionMap::Entry **)operator_new(size);
    self->numbers.free = (s32 *)operator_new(size);
    self->numbers.limit = limit;
    self->numbers.used = 0;
    for (s32 i = 0; i < limit; ++i)
        numbers->free[i] = i;
    for (s32 i = 0; i < limit; ++i)
        numbers->entries[i] = 0;
}

extern "C" MotionMap::Entry *MotionMap_find(MotionMap *self, const simd::Octaword *name)
{
    return NameMap_find(&self->names, name);
}

/* Makes a number free again; the MotionInfo belongs to the caller. Returns 0 if there is no such motion. */
extern "C" s32 MotionMap_erase(MotionMap *self, s32 motion)
{
    MotionMap::Numbers *numbers = &self->numbers;
    MotionMap::Entry *entry = numbers->entries[motion];
    s32 number;
    if (entry != 0) {
        number = entry->number;
        --self->numbers.used;
        numbers->entries[number] = 0;
        numbers->free[numbers->used] = number;
        NameMap_remove(&self->names, &entry->name);
        MemoryPool_free(&self->entryPool, entry);
        return 1;
    }
    return 0;
}

/* The bytes that the events of one motion take in an "anx" section. */
extern "C" s32 AnxMotion_getSize(const MotionEvents *events)
{
    MotionEventsHeader *header = events->header;
    s32 size = sizeof(MotionEventsHeader);
    size += header->propertyCount * sizeof(MotionProperty);
    s32 count = header->eventCount;
    if (count > 0) {
        MotionEvent *event = events->first;
        for (s32 i = 0; i < count; ++i) {
            s32 bytes = event->argumentCount * sizeof(MotionProperty) + sizeof(MotionEvent);
            size += bytes;
            event = (MotionEvent *)((u8 *)event + bytes);
        }
    }
    return size;
}

static inline bool operator==(const simd::Octaword &a, const simd::Octaword &b) { return sameName(a.lo, b.lo) && sameName(a.hi, b.hi); }
static inline bool operator!=(const simd::Octaword &a, const simd::Octaword &b) { return !(a == b); }

extern "C" s32 MotNodeStruct_equals(const MotNodeStruct *a, const MotNodeStruct *b)
{
    if (a->count == b->count) {
        for (s32 i = 0; i < a->count; ++i) {
            if (a->names[i] != b->names[i])
                return false;
        }
        return true;
    }
    return false;
}

extern "C" void I3dFileMotion_destruct(I3dFileMotion *self)
{
    self->vtable = I3dMotion_vtable;
}

extern "C" void I3dFileMotion_delete(I3dFileMotion *self)
{
    self->vtable = I3dMotion_vtable;
    operator_delete(self);
}

extern "C" void *I3dFileMotion_getData(I3dFileMotion *self)
{
    return self->data;
}

extern "C" s32 I3dFileMotion_getTrackCount(I3dFileMotion *self)
{
    return I3dMotionData_getTrackCount(self->data);
}

extern "C" s32 I3dFileMotion_findTrack(I3dFileMotion *self, const char *node)
{
    return I3dMotionData_findTrack(self->data, node);
}

extern "C" const simd::Octaword *I3dFileMotion_getTrackName(I3dFileMotion *self, s32 track)
{
    return &self->nodes->names[track];
}

extern "C" f32 I3dFileMotion_getLength(I3dFileMotion *self)
{
    return I3dMotionData_getLength(self->data);
}

extern "C" void I3dFileMotion_sample(I3dFileMotion *self, I3mPosture_s *out, s32 parts, f32 time)
{
    I3dMotionData_sample(self->data, out, parts, time);
}

/* The other motion has to be a file too. */
extern "C" void I3dFileMotion_blendInto(I3dFileMotion *, s32 motion, I3mPosture_s *out, s32 parts, f32 time, f32 share)
{
    void *at = getMotionTable();
    /* matching device: keeps the order of the instructions around the call. */
    asm volatile("" ::: "memory");
    at = MotionTable_getData((MotionTable *)at, motion);
    I3dMotionData_blendInto(at, out, parts, time, share);
}

struct NewMotion : MotionInfo {
    NewMotion(const simd::Octaword &name, void *data) { set(name, MOTION_FILE, 0, data); }
    NewMotion(const simd::Octaword &name, s32 stream) { set(name, MOTION_STREAM, stream, 0); }

    void set(const simd::Octaword &name, u8 kind, s32 stream, void *data)
    {
        this->name = name;
        unknown_20 = 1;
        this->kind = kind;
        this->stream = stream;
        this->data = data;
        events.header = 0;
        events.properties = 0;
        events.first = 0;
        nodes = 0;
    }
};

/* Adds a motion file. The names of its tracks are kept for Animator, which finds the nodes of a model by them. */
extern "C" s32 MotionMap_add(MotionMap *self, const simd::Octaword *name, void *data)
{
    MotionMap::Entry *entry = MotionMap_find(self, name);
    if (entry != 0)
        return entry->number;
    if (I3dMotionData_offsetsToPointers(data) != 0)
        return -1;
    MotionInfo *info = new (MemoryPool_allocate(&self->infoPool)) NewMotion(*name, data);
    MotNodeStruct *nodes = new MotNodeStruct;
    s32 count = I3dMotionData_getTrackCount(data);
    if (nodes->capacity < count)
        nodes->reserve(count);
    nodes->count = count;
    for (s32 i = 0; i < count; ++i) {
        simd::Octaword *node = &nodes->names[i];
        *node = Octaword_fromText(I3dMotionData_getTrackName(data, i));
    }
    info->nodes = MotNodeLists_add(self->nodeLists, nodes);
    return MotionMap_insert(self, name, info);
}

extern "C" s32 MotionMap_addStream(MotionMap *self, const simd::Octaword *name, s32 stream)
{
    MotionMap::Entry *entry = MotionMap_find(self, name);
    if (entry != 0)
        return entry->number;
    MotionInfo *info = new (MemoryPool_allocate(&self->infoPool)) NewMotion(*name, stream);
    MotNodeStruct *nodes = new MotNodeStruct;
    s32 count = motStream_countActorNodes(stream);
    if (nodes->capacity < count)
        nodes->reserve(count);
    nodes->count = count;
    for (s32 i = 0; i < count; ++i) {
        simd::Octaword *node = &nodes->names[i];
        *node = *motStream_getActorNode(stream, i);
    }
    info->nodes = MotNodeLists_add(self->nodeLists, nodes);
    return MotionMap_insert(self, name, info);
}

extern "C" void MotionMap_remove(MotionMap *self, const simd::Octaword *name, void *data)
{
    MotionMap::Entry *entry = MotionMap_find(self, name);
    if (entry != 0) {
        if (data == 0 || data == entry->info->data) {
            MotNodeLists_remove(self->nodeLists, entry->info->nodes);
            MemoryPool_free(&self->infoPool, entry->info);
            MotionMap_erase(self, entry->number);
            /* matching device: keeps the last call from becoming a jump. */
            asm("");
        }
    }
}

/* The value of a property of the motion, 0 if it has none with this name. */
extern "C" const simd::Octaword *MotionMap_findProperty(MotionMap *self, s32 motion, u128 name)
{
    MotionInfo *info = self->numbers.entries[motion]->info;
    MotionEventsHeader *header = info->events.header;
    if (header) {
        s32 count = header->propertyCount;
        MotionProperty *properties = info->events.properties;
        for (s32 i = 0; i < count; ++i) {
            if (sameName(properties[i].name, name))
                return &properties[i].value;
        }
    }
    return 0;
}

/* For an event that begins and ends in the same span both onBegin and onEnd are called. */
extern "C" void MotionMap_visitEvents(MotionMap *self, s32 motion, MotionEventReceiver *receiver, f32 time, f32 span)
{
    MotionInfo *info = self->numbers.entries[motion]->info;
    MotionEvents *events = &info->events;
    if (!events->header)
        return;
    MotionEvent *event = info->events.first;
    for (s32 i = 0; i < events->header->eventCount; ++i) {
        MotionProperty *arguments = (MotionProperty *)(event + 1);
        f32 first = time * 60.0f;
        f32 last = first + span * 60.0f;
        if (first <= event->start && event->start < last)
            receiver->onBegin(event, arguments);
        if (event->end >= 0.0f && first <= event->end) {
            if (event->end < last)
                receiver->onEnd(event, arguments);
            else if (event->start <= first)
                receiver->onInside(event, arguments);
        }
        event = (MotionEvent *)(arguments + event->argumentCount);
    }
}

/* Events have different lengths, so it walks there from the first one. */
extern "C" u8 MotionMap_getEvent(MotionMap *self, s32 motion, s32 index, MotionEvent **event, MotionProperty **arguments)
{
    MotionInfo *info = self->numbers.entries[motion]->info;
    if (info->events.header != 0 && index < info->events.header->eventCount) {
        MotionEvent *at = info->events.first;
        MotionProperty *properties = (MotionProperty *)(at + 1);
        for (s32 i = 0; i < index; ++i) {
            at = (MotionEvent *)(properties + at->argumentCount);
            properties = (MotionProperty *)(at + 1);
        }
        *event = at;
        *arguments = properties;
        return 1;
    }
    return 0;
}

/* The pool for the MotionInfo of all motions. */
extern "C" void MotionInfoPool_construct(MotionPool *self, s32 countInBlock, s32 unknown)
{
    MemoryPool_construct(self, 0x40, countInBlock, unknown);
}

extern "C" void MotNodeLists_construct(MotNodeLists *self, const void *)
{
    self->start = 0;
    self->finish = 0;
    self->limit = 0;
}

extern "C" void MotNodeLists_destructAllocator(void *)
{
}

/* Gives a motion the next free number and returns it. There is no check whether the table is full. */
extern "C" s32 MotionMap_insert(MotionMap *self, const simd::Octaword *name, MotionInfo *info)
{
    MotionMap::Entry *entry = (MotionMap::Entry *)MemoryPool_allocate(&self->entryPool);
    s32 number;
    entry->info = info;
    number = self->numbers.free[self->numbers.used++];
    self->numbers.entries[number] = entry;
    entry->number = number;
    entry->name = *name;
    NameMap_add(&self->names, name, entry);
    return entry->number;
}

extern "C" void I3dMotion_destruct(I3dFileMotion *self)
{
    self->vtable = I3dMotion_vtable;
}

extern "C" void I3dMotion_delete(I3dFileMotion *self)
{
    self->vtable = I3dMotion_vtable;
    operator_delete(self);
}

extern "C" {
extern const char MotNodeStruct_reserve_function[];     /* "void MotNodeStruct::reserve(int)" */
extern const char MotNodeStruct_reserve_what[];         /* "" */
}

/* Room for so many names; the old ones are lost. */
void MotNodeStruct::reserve(int capacity)
{
    if (this->capacity >= capacity)
        return;
    if (names)
        MemoryManager_free(names);
    names = (simd::Octaword *)MemoryManager_allocate(capacity * sizeof(simd::Octaword), MotNodeStruct_reserve_what,
                                           MotNodeStruct_reserve_function);
    this->capacity = capacity;
}
