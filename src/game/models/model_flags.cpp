/*
 * Loads the scene of a stage or a menu and holds the collision of the stage. (The file has its name from the texts at its end,
 * the flags of a model: "static", "bg", "semitrans", "lighting".)
 *
 * A stage is a folder with packages (.pck). Each package has sections, each section a list of entries; an entry has a name, data
 * and a text with options. scene_loadFiles goes through all packages and all their sections:
 *
 *   i3c_s   collision meshes; they are kept in sceneCollision
 *   i3r     models; only those with the option "static" are put into the scene here, the rest belongs to objects
 *   ops     places for copies of a model, for example grass and trees
 *   ltb     lights; they replace the default lights
 *   occ     occluders, which hide what is behind them
 *   rsv     zones
 *   fog     fog
 *   cts     textures that move
 */

#include "game/types.h"
#include "game/models/scene.h"
#include "game/models/model_flags.h"
#include "game/models/remora_object.h"
#include "m2c_ee_packed.h"

/* The matrix whose constructor stands elsewhere as a function that does nothing. */
struct Place : SceneMatrix {
};

struct CollisionMesh {
    u8 unknown_00[20];
    ~CollisionMesh();
};

struct MeshIterator {
    CollisionMesh **current;
    MeshIterator(CollisionMesh **p) : current(p) {}
    CollisionMesh *&operator*() const { return *current; }
    MeshIterator &operator++() { ++current; return *this; }
};
inline bool operator!=(const MeshIterator &a, const MeshIterator &b) { return a.current != b.current; }

struct CollisionMeshList {
    CollisionMesh **start;
    CollisionMesh **finish;
    CollisionMesh **endOfStorage;
    MeshIterator begin() const { return MeshIterator(start); }
    MeshIterator end() const { return MeshIterator(finish); }
};

/* The files of a folder with a certain ending, loaded one after the other. */
struct FileList {
    void *entries;
};

struct PackageReader {
    void *package;
    u8 unknown_04[12];
};

struct PackageEntry {
    const char *name;
    s32 options;                /* a text, see PackageEntry_findOption */
    const void *data;
    s32 size;
};

/* The entries of one section. */
struct PackageSection {
    void *entries;
};

/* An entry of "cts": the texture of a material slides. */
struct TextureScroll {
    simd::Octaword model;           /* also the name of the movement */
    simd::Octaword material;        /* 0x20 */
    u8 unknown_40[4];
    s32 layer;                      /* 0x44 */
    s32 unknown_48[2];
    f32 offsetU, offsetV;           /* 0x50 */
    f32 speedU, speedV;             /* 0x58 */
};

/* A job of the frame. The base class has nothing but its table of virtual functions. */
struct CollisionStep {
    const void *vtable;
};

extern "C" {
extern CollisionMeshList sceneCollision;
extern CollisionStep collisionStep;
extern s8 collisionStep_isMade;
extern const simd::Octaword scene_defaultName;
extern const void *const CollisionStep_vtable[], *const SceneProcess_vtable[];

/* Lists of files. (Functions of the file system.) */
void FileList_construct(FileList *);                         /* constructor */
void FileList_destruct(FileList *);                         /* destructor */
s32 FileList_atEnd(FileList *);                          /* is the list at its end? */
void FileList_next(FileList *);                         /* goes to the next file */
const void *FileList_getData(FileList *);                  /* the data of the current file */
void *fileReader();                                  /* the object that reads files */
s32 FileReader_listDirectory(void *self, FileList *out, const char *folder, const char *ending);   /* puts the files of a folder with this ending into the list */

void PackageReader_construct(PackageReader *, const void *package);
void PackageReader_destruct(PackageReader *);
void PackageReader_getSection(PackageReader *, const char *name, PackageSection *out);
void PackageSection_construct(PackageSection *);
void PackageSection_destruct(PackageSection *);
s32 PackageSection_getCount(PackageSection *);
PackageEntry *PackageSection_getEntry(PackageSection *, s32 index);
/* The place of the option in the text of the entry, or 0. */
const char *PackageEntry_findOption(PackageEntry *, const char *option);

void Octaword_fromText(simd::Octaword *, const char *);
void Matrix_construct(void *matrix);                                       /* constructor of a matrix: does nothing */
void CollisionBody_construct(CollisionMesh *, const void *data, const SceneMatrix &); /* constructor */
void CollisionBody_destruct(CollisionMesh *);                                    /* destructor */
void collisionWorld_add(const SceneMatrix &, CollisionMesh *, s32);
void *_Znwj(u32);                                                       /* operator new */
void _ZdlPv(void *);                                                    /* operator delete */
s32 atexit(void (*)());
void free(void *);
/* Time measurement; both do nothing in the finished game. */
void profiler_beginSection(const char *name, u32 color);
void profiler_endSection(const char *name);
}

extern "C" {
void CollisionMeshList_insert(CollisionMeshList *, MeshIterator place, CollisionMesh *const *mesh);
s32 CollisionMeshList_deleteEach(MeshIterator first, MeshIterator last, s32 deleter);
void CollisionMeshList_deallocate(CollisionMesh **memory, s32 count) throw();
void CollisionMeshList_swapEnds(CollisionMesh ***a, CollisionMesh ***b) throw();
void collisionStep_destructAtExit();
void CollisionStep_destruct(CollisionStep *);
}

/* An empty list; swapped with another it frees the memory of that one. */
struct EmptyAllocator {
    EmptyAllocator() {}
    EmptyAllocator(const EmptyAllocator &) {}
    ~EmptyAllocator() {}
};

static inline void exchange(CollisionMesh **&a, CollisionMesh **&b)
{
    CollisionMesh **old = a;
    a = b;
    b = old;
}

struct EmptyList : CollisionMeshList {
    EmptyList(const EmptyAllocator & = EmptyAllocator()) { start = 0; finish = 0; endOfStorage = 0; }
    ~EmptyList() { CollisionMeshList_deallocate(start, endOfStorage - start); }
    void swap(CollisionMeshList &other)
    {
        exchange(start, other.start);
        exchange(finish, other.finish);
        CollisionMeshList_swapEnds(&endOfStorage, &other.endOfStorage);
    }
};

inline CollisionMesh::~CollisionMesh() { CollisionBody_destruct(this); }

typedef int Words __attribute__((vector_size(16)));
typedef long long Halves __attribute__((vector_size(16)));

/* The register of the vector unit that always holds (0, 0, 0, 1). */
register simd::Floats vf0 asm("vf0");

static inline void setIdentity(Place &place)
{
    Halves zero = (Halves)(s128)0;
    u128 w = (u128)__builtin_mips5900_pcpyud(zero, (Halves)__builtin_mips5900_prot3w((Words)vf0));
    u128 y = (u128)__builtin_mips5900_pcpyud((Halves)w, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((Words)y);
    u128 z = (u128)__builtin_mips5900_prot3w((Words)x);
    place.w = w;
    place.x = x;
    place.y = y;
    place.z = z;
}

static inline void makeIdentity(Place &place, Place &copy)
{
    Matrix_construct(&place);
    setIdentity(place);
    copy = place;
}

/* What scene_loadFiles needs in a fixed order on the stack. */
struct LoadState {
    simd::Octaword name;
    PackageReader reader;
    Place first, second;
    CollisionMesh *made;
    FileList files;
    PackageSection section;
};

extern "C" {
void scene_loadFiles(const char *folder)
{
    LoadState f;
    /* All packages of the folder. */
    FileList_construct(&f.files);
    FileReader_listDirectory(fileReader(), &f.files, folder, "pck");
    SceneManager *scenes = getSceneManager();
    f.name = scene_defaultName;
    Scene *scene = SceneManager_find(scenes, f.name);
    Scene_addDefaultLights(scene);

    for (; !FileList_atEnd(&f.files); FileList_next(&f.files)) {
        PackageReader_construct(&f.reader, FileList_getData(&f.files));
        PackageSection_construct(&f.section);

        PackageReader_getSection(&f.reader, "i3c_s", &f.section);
        for (s32 i = 0; i < PackageSection_getCount(&f.section); ++i) {
            const void *data = PackageSection_getEntry(&f.section, i)->data;
            CollisionMesh *mesh = (CollisionMesh *)_Znwj(sizeof(CollisionMesh));
            /* matching device: makeIdentity written out; with it the address of the copy is ready too early. */
            Matrix_construct(&f.second);
            setIdentity(f.second);
            f.first = f.second;
            CollisionBody_construct(mesh, data, f.first);
            f.made = mesh;
            CollisionMesh **end = sceneCollision.finish;
            if (end != sceneCollision.endOfStorage) {
                if (end)
                    *end = mesh;
                sceneCollision.finish = end + 1;
            } else {
                CollisionMeshList_insert(&sceneCollision, end, &f.made);
            }
        }

        PackageReader_getSection(&f.reader, "i3r", &f.section);
        for (s32 i = 0; i < PackageSection_getCount(&f.section); ++i) {
            if (PackageEntry_findOption(PackageSection_getEntry(&f.section, i), "static")) {
                s32 isBackground = PackageEntry_findOption(PackageSection_getEntry(&f.section, i), "bg") != 0;
                Octaword_fromText(&f.name, PackageSection_getEntry(&f.section, i)->name);
                makeIdentity(f.first, f.second);
                Model *model = Scene_createModel(scene, f.name, f.second, isBackground);
                model->culls = true;
                if (PackageEntry_findOption(PackageSection_getEntry(&f.section, i), "semitrans"))
                    Model_setContext(model, 11);        /* drawn after the rest of the scene */
                if (!PackageEntry_findOption(PackageSection_getEntry(&f.section, i), "lighting"))
                    model->isLit = 0;
            }
        }

        PackageReader_getSection(&f.reader, "ops", &f.section);
        for (s32 i = 0; i < PackageSection_getCount(&f.section); ++i) {
            Octaword_fromText(&f.name, PackageSection_getEntry(&f.section, i)->name);
            Scene_placeModels(scene, f.name, PackageSection_getEntry(&f.section, i)->data);
        }

        PackageReader_getSection(&f.reader, "ltb", &f.section);
        if (PackageSection_getCount(&f.section) > 0) {
            Scene_clearLights(scene);
            for (s32 i = 0; i < PackageSection_getCount(&f.section); ++i)
                Scene_loadLights(scene, PackageSection_getEntry(&f.section, i)->data);
        }

        PackageReader_getSection(&f.reader, "occ", &f.section);
        for (s32 i = 0; i < PackageSection_getCount(&f.section); ++i)
            Scene_loadOccluders(scene, (const u8 *)PackageSection_getEntry(&f.section, i)->data);

        PackageReader_getSection(&f.reader, "rsv", &f.section);
        for (s32 i = 0; i < PackageSection_getCount(&f.section); ++i)
            Scene_loadZones(scene, PackageSection_getEntry(&f.section, i)->data);

        PackageReader_getSection(&f.reader, "fog", &f.section);
        for (s32 i = 0; i < PackageSection_getCount(&f.section); ++i)
            Scene_setFog(scene, *(const Fog *)PackageSection_getEntry(&f.section, i)->data);

        PackageReader_getSection(&f.reader, "cts", &f.section);
        for (s32 i = 0; i < PackageSection_getCount(&f.section); ++i) {
            const TextureScroll *scroll = (const TextureScroll *)PackageSection_getEntry(&f.section, i)->data;
            s128 zero = m2c_ee_ppacw_bits(0.0f, 0.0f);
            f32 u = scroll->offsetU, v = scroll->offsetV, speedU = scroll->speedU, speedV = scroll->speedV;
            simd::Vector offset, speed;
            offset.quad = m2c_ee_ppacw(zero, m2c_ee_ppacw_bits(v, u));
            speed.quad = m2c_ee_ppacw(zero, m2c_ee_ppacw_bits(speedV, speedU));
            Scene_addTextureScroll(scene, scroll->model, scroll->model, scroll->material, scroll->layer, offset, speed);
        }

        PackageSection_destruct(&f.section);
        PackageReader_destruct(&f.reader);
    }
    FileList_destruct(&f.files);
}

CollisionStep *collisionStep_get()
{
    if (!collisionStep_isMade) {
        collisionStep.vtable = CollisionStep_vtable;
        collisionStep_isMade = 1;
        atexit(collisionStep_destructAtExit);
    }
    return &collisionStep;
}

void sceneCollision_deleteAll()
{
    CollisionMeshList_deleteEach(sceneCollision.start, sceneCollision.finish, 0);
    EmptyList().swap(sceneCollision);
}

void sceneCollision_enter()
{
    Place place, made;
    profiler_beginSection("add collision", 0x8000C0C0);
    for (MeshIterator i = sceneCollision.begin(); i != sceneCollision.end(); ++i) {
        CollisionMesh *mesh = *i;
        Matrix_construct(&made);
        setIdentity(made);
        place = made;
        collisionWorld_add(place, mesh, 0);
    }
    profiler_endSection("add collision");
}

/* The parts of the start and the end of the program that belong to this file. */
void sceneCollision_initializeStatics(s32 initialize, s32 priority)
{
    if (((priority ^ 0xFFFF) | (initialize ^ 1)) == 0) {
        sceneCollision.start = 0;
        sceneCollision.finish = 0;
        sceneCollision.endOfStorage = 0;
    }
    if (((priority ^ 0xFFFF) | initialize) == 0) {
        char allocator;     /* matching device: the empty allocator object of the list lies on the stack */
        CollisionMeshList_deallocate(sceneCollision.start, sceneCollision.endOfStorage - sceneCollision.start);
        asm volatile("" : "=m"(allocator));
    }
}

void collisionStep_destructAtExit()
{
    CollisionStep_destruct(&collisionStep);
}

void sceneCollision_initializeAtStart()
{
    sceneCollision_initializeStatics(1, 0xFFFF);
}

void sceneCollision_destructAtExit()
{
    sceneCollision_initializeStatics(0, 0xFFFF);
}

/* ---- The parts of std::vector for the list of the collision meshes ---- */

/* std::for_each with a function that deletes its argument. */
s32 CollisionMeshList_deleteEach(MeshIterator first, MeshIterator last, s32 deleter)
{
    for (; first != last; ++first)
        delete *first;
    return deleter;
}

/* ---- The job ---- */

void CollisionStep_delete(CollisionStep *self)
{
    self->vtable = SceneProcess_vtable;
    _ZdlPv(self);
}

void CollisionStep_destruct(CollisionStep *self)
{
    self->vtable = SceneProcess_vtable;
}

/* Once in each frame. */
void CollisionStep_run(CollisionStep *)
{
    sceneCollision_enter();
}

void CollisionMeshList_deallocate(CollisionMesh **memory, s32 count)
{
    if (count != 0)
        free(memory);
}

void CollisionMeshList_swapEnds(CollisionMesh ***a, CollisionMesh ***b)
{
    CollisionMesh **old = *a;
    *a = *b;
    *b = old;
}
}
