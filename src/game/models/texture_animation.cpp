/*
 * Reads packages and archives, the files with many resources in one, and the two controllers. See texture_animation.h.
 */

#include "game/types.h"
#include "game/models/texture_animation.h"

struct TextureManager;
struct I3dManager;
struct MotionTable;
struct ChxTable;                /* for the kinds "chx" and "chb"; what they are is not known */
struct CollisionMeshes;

/* An iterator of std::vector. */
template <class T> struct Iterator {
    T *current;

    Iterator() {}
    explicit Iterator(T *const &p) : current(p) {}
    T *const &base() const { return current; }
    T &operator*() const { return *current; }
    Iterator &operator++() { ++current; return *this; }
    Iterator operator+(const s32 &n) const { return Iterator(current + n); }
};
template <class T> inline bool operator!=(const Iterator<T> &a, const Iterator<T> &b) { return a.base() != b.base(); }
template <class T> inline s32 operator-(const Iterator<T> &a, const Iterator<T> &b) { return a.base() - b.base(); }

extern "C" {
void *malloc(u32);
void *operator_new(u32 size) throw();                  /* operator new of the game */
void _ZdlPv(void *) throw();                            /* operator delete */
void *malloc_alloc_oom_malloc(u32);                               /* what malloc does when the memory is full */
void *memset(void *, s32, u32);
u32 strlen(const char *) throw();
s32 strcmp(const char *, const char *) throw();
s32 strncmp(const char *, const char *, u32) throw();
s32 sprintf(char *, const char *, ...) throw();
simd::Octaword Octaword_fromText(const char *) throw();
double atof(simd::Octaword) throw();           /* atof */
s32 atoi(simd::Octaword) throw();              /* atoi */

/* The managers of the resources: each is made at the first call. "Add" takes data that stays where it is. */
TextureManager *getTexDb() throw();
s32 TexDb_add(TextureManager *, const char *name, void *data, s32) throw();                         /* add a texture */
s32 TexDb_addWithPalette(TextureManager *, const char *name, simd::Octaword *picture, void *data) throw();     /* add a palette */
s32 TexDb_remove(TextureManager *, const char *name, void *data) throw();                              /* remove either */
I3dManager *i3rTable() throw();
s32 I3rTable_add(I3dManager *, const simd::Octaword &name, void *data, f32 from, f32 to) throw();      /* add a model */
void I3rTable_addProperty(I3dManager *, s32 model, const simd::Octaword &option, const simd::Octaword &value) throw();
s32 I3rTable_setPriority(I3dManager *, s32 model, s32 priority) throw();
s32 I3rTable_remove(I3dManager *, simd::Octaword name, void *data) throw();                               /* remove a model */
MotionTable *getMotionTable() throw();
s32 MotionTable_add(MotionTable *, simd::Octaword *name, void *data) throw();                             /* add a motion */
s32 MotionTable_addEvents(MotionTable *, void *data) throw();                                                   /* add a list of motions */
s32 MotionTable_remove(MotionTable *, simd::Octaword name, void *data) throw();                              /* remove a motion */
ChxTable *getShapeFiles() throw();
s32 ShapeFiles_add(ChxTable *, simd::Octaword *name, void *data, s32 size) throw();
s32 ShapeFiles_remove(ChxTable *, simd::Octaword name) throw();
CollisionMeshes *getCollisionMeshes() throw();
s32 CollisionMeshes_add(CollisionMeshes *, const simd::Octaword &name, const simd::Octaword &model, const simd::Octaword &parent,
                  void *data) throw();
s32 CollisionMeshes_remove(CollisionMeshes *, simd::Octaword name) throw();

/* The parts of std::vector for both lists that stand by themselves. */
void PackageEntryList_construct(PackageEntryList *, const void *allocator);
void PackageEntryList_reserve(PackageEntryList *, u32 count) throw();
void PackageEntryList_insert(PackageEntryList *, Iterator<PackageEntry> place, const PackageEntry &entry) throw();
void PackageEntryList_freeMemory(PackageEntryList *) throw();
void PackageEntryList_destroyEach(PackageEntry *first, PackageEntry *end, s32) throw();
ArchiveEntry *ArchiveEntryList_copyPlain(ArchiveEntry *first, ArchiveEntry *end, ArchiveEntry *to, s32);
void ArchiveEntryList_insert(ArchiveEntryList *, ArchiveEntry *place, const ArchiveEntry &entry);
void ArchiveEntry_copy(ArchiveEntry *, const ArchiveEntry &);
void ArchiveEntryList_deallocate(ArchiveEntry *, u32 count);
void ArchiveEntryList_destroyEach(ArchiveEntry *first, ArchiveEntry *end, s32);
void ArchiveEntryList_reserve(ArchiveEntryList *, u32 count);
void ArchiveEntryList_add(ArchiveEntryList *, const ArchiveEntry &);
void ArchiveEntryList_freeMemory(ArchiveEntryList *);
void ArchiveEntryList_destruct(ArchiveEntryList *);

/* ---- The entries of one kind ---- */

void PackageSection_construct_base(PackageSection *self)
{
    s32 unused[4];      /* matching device: 16 bytes of the stack that nothing uses */
    PackageEntryList *list = (PackageEntryList *)operator_new(sizeof(PackageEntryList));
    list->start = 0;
    list->finish = 0;
    list->endOfStorage = 0;
    PackageEntryList_reserve(list, 32);
    self->entries = list;
}

void PackageSection_construct(PackageSection *self)
{
    u128 allocator;
    PackageEntryList *list = (PackageEntryList *)operator_new(sizeof(PackageEntryList));
    PackageEntryList_construct(list, &allocator);
    PackageEntryList_reserve(list, 32);
    self->entries = list;
}

void PackageSection_destruct_base(PackageSection *self)
{
    PackageEntryList *list = self->entries;
    if (list == 0)
        return;
    PackageEntryList_destroyEach(list->start, list->finish, 0);
    PackageEntryList_freeMemory(list);
    _ZdlPv(list);
}

void PackageSection_destruct(PackageSection *self)
{
    PackageEntryList *list = self->entries;
    if (list == 0)
        return;
    PackageEntryList_destroyEach(list->start, list->finish, 0);
    PackageEntryList_freeMemory(list);
    _ZdlPv(list);
}

s32 PackageSection_getCount(PackageSection *self) throw()
{
    PackageEntryList *list = self->entries;
    return list->finish - list->start;
}
}

inline void *operator new(__SIZE_TYPE__, void *place) throw() { return place; }

/* std::vector::push_back */
static inline void add(PackageEntryList *list, const PackageEntry &entry)
{
    if (list->finish != list->endOfStorage) {
        new (list->finish) PackageEntry(entry);
        *(s32 *)&list->finish += sizeof(PackageEntry);      /* matching device: as a number, so that it is loaded again */
    } else {
        PackageEntryList_insert(list, Iterator<PackageEntry>(list->finish), entry);
    }
}

/* The parts of std::vector for clear. */
template <class T> static inline T *copyEach(T *first, T *last, T *to)
{
    for (s32 n = last - first; n > 0; --n) {
        *to = *first;
        ++first;
        ++to;
    }
    return to;
}

template <class T> static inline Iterator<T> copyRange(Iterator<T> first, Iterator<T> last, Iterator<T> to)
{
    return Iterator<T>(copyEach(first.base(), last.base(), to.base()));
}

static inline void destroy(PackageEntry *) {}

/* The library asks whether the type is plain; the entry is not. */
struct NotPlain {};
template <class T> static inline void destroyEach(T first, T last, NotPlain)
{
    for (; first != last; ++first)
        destroy(&*first);
}
template <class T> static inline void destroyRange(T first, T last)
{
    destroyEach(first, last, NotPlain());
}

struct List : PackageEntryList {
    Iterator<PackageEntry> begin() { return Iterator<PackageEntry>(start); }
    Iterator<PackageEntry> end() { return Iterator<PackageEntry>(finish); }
    Iterator<PackageEntry> erase(Iterator<PackageEntry> first, Iterator<PackageEntry> last)
    {
        Iterator<PackageEntry> i(copyRange(last, end(), first));
        destroyRange(i, end());
        finish = finish - (last - first);
        return first;
    }
    void clear() { erase(begin(), end()); }
};

extern "C" {
void PackageSection_add(PackageSection *self, const PackageEntry &entry) throw()
{
    add(self->entries, entry);
}

void PackageSection_clear(PackageSection *self) throw()
{
    ((List *)self->entries)->clear();
}

PackageEntry *PackageSection_getEntry(PackageSection *self, s32 index)
{
    return &self->entries->start[index];
}

/* ---- Packages ---- */

struct PackageHeader {
    s32 unknown_00;
    s32 records;        /* the place of the table */
    s32 count;
};

void Package_readHeader(Package *self)
{
    u8 *file = self->data;
    self->header = file;
    self->count = ((PackageHeader *)file)->count;
    self->texts = (char *)file;
    self->records = (Package::Record *)(file + ((PackageHeader *)file)->records);
}

/* Takes the entries whose kind is the given one, alone or with options after it. */
s32 Package_getSection(Package *self, const char *kind, PackageSection *out)
{
    Package::Record *record = self->records;
    s32 i;

    PackageSection_clear(out);
    for (i = 0; i < self->count; i++, record++) {
        char *text = self->getText(record->kind);
        u32 length = strlen(kind);
        if (strncmp(text, kind, length) == 0) {
            char next = text[length];
            if (next == 0 || next == ' ')
                PackageSection_add(out, PackageEntry(self->getText(record->name), text, self->data + record->data, record->size));
        }
    }
    return PackageSection_getCount(out);
}

/* Probably printed the entries during the development. */
void Package_print(Package *self)
{
    for (s32 i = 0; i < self->count; i++) {
    }
}

/* A text of up to 31 letters that is also a name. */
union NameText {
    char text[32];
    simd::Octaword name;
};

static inline simd::Octaword emptyName()
{
    simd::Octaword name;
    name.lo = 0;
    name.hi = 0;
    return name;
}

static inline void setOption(I3dManager *models, s32 model, const NameText &option, const simd::Octaword &value)
{
    I3rTable_addProperty(models, model, option.name, value);
}

/*
 * What becomes of an entry:
 *
 *   tm2       texture
 *   cl2       palette for the texture "pictname"
 *   i3r       model. Options: start, end: the distances from which and up to which it is drawn; prio: its place in the order of
 *             drawing; auto_animation, anim_tex_node_0 ... (with _mat_, _layer_, _mod_u_, _mod_v_) and fog are kept with it
 *   i3m       motion; anx: list of motions
 *   chx, chb  not known
 *   i3c       collision; with "geom" and "parent" it belongs to a node of a model
 */
void Package_addResources(Package *self)
{
    s32 i;
    Package::Record *record = self->records;

    for (i = 0; i < self->count; i++, record++) {
        PackageEntry entry;
        entry.name = self->texts + record->name;
        entry.kind = self->texts + record->kind;
        entry.data = self->data + record->data;
        entry.size = record->size;
        const char *kind = entry.kind;

        if (strncmp(kind, "tm2", 3) == 0) {
            TexDb_add(getTexDb(), entry.name, entry.data, 0);
        } else if (strncmp(kind, "cl2", 3) == 0) {
            TextureManager *textures = getTexDb();
            if (PackageEntry_findOption(&entry, "pictname")) {
                simd::Octaword picture = PackageEntry_getOption(&entry, "pictname");
                TexDb_addWithPalette(textures, entry.name, &picture, entry.data);
            }
        } else if (strncmp(kind, "i3r", 3) == 0) {
            I3dManager *models = i3rTable();
            s32 model;
            s32 j;
            if (PackageEntry_findOption(&entry, "start") && PackageEntry_findOption(&entry, "end")) {
                f32 start = atof(PackageEntry_getOption(&entry, "start"));
                f32 end = atof(PackageEntry_getOption(&entry, "end"));
                model = I3rTable_add(models, Octaword_fromText(entry.name), entry.data, start, end);
            } else {
                model = I3rTable_add(models, Octaword_fromText(entry.name), entry.data, 0.0f, 10000.0f);
            }
            if (PackageEntry_findOption(&entry, "auto_animation")) {
                I3rTable_addProperty(models, model, Octaword_fromText("auto_animation"),
                              PackageEntry_getOption(&entry, "auto_animation"));
            }
            for (j = 0;; j++) {
                NameText option;
                sprintf(option.text, "anim_tex_node_%d", j);
                if (!PackageEntry_findOption(&entry, option.text))
                    break;
                I3rTable_addProperty(models, model, Octaword_fromText(option.text), PackageEntry_getOption(&entry, option.text));
                sprintf(option.text, "anim_tex_mat_%d", j);
                if (PackageEntry_findOption(&entry, option.text))
                    I3rTable_addProperty(models, model, Octaword_fromText(option.text), PackageEntry_getOption(&entry, option.text));
                sprintf(option.text, "anim_tex_layer_%d", j);
                if (PackageEntry_findOption(&entry, option.text))
                    I3rTable_addProperty(models, model, Octaword_fromText(option.text), PackageEntry_getOption(&entry, option.text));
                sprintf(option.text, "anim_tex_mod_u_%d", j);
                if (PackageEntry_findOption(&entry, option.text))
                    I3rTable_addProperty(models, model, Octaword_fromText(option.text), PackageEntry_getOption(&entry, option.text));
                sprintf(option.text, "anim_tex_mod_v_%d", j);
                if (PackageEntry_findOption(&entry, option.text))
                    I3rTable_addProperty(models, model, Octaword_fromText(option.text), PackageEntry_getOption(&entry, option.text));
            }
            if (PackageEntry_findOption(&entry, "fog")) {
                NameText option = {"fog"};
                setOption(models, model, option, PackageEntry_getOption(&entry, "fog"));
            }
            if (PackageEntry_findOption(&entry, "prio"))
                I3rTable_setPriority(models, model, atoi(PackageEntry_getOption(&entry, "prio")));
        } else if (strncmp(kind, "i3m", 3) == 0) {
            MotionTable *motions = getMotionTable();
            simd::Octaword name = Octaword_fromText(entry.name);
            MotionTable_add(motions, &name, entry.data);
        } else if (strncmp(kind, "chx", 3) == 0 || strncmp(kind, "chb", 3) == 0) {
            ChxTable *table = getShapeFiles();
            simd::Octaword name = Octaword_fromText(entry.name);
            ShapeFiles_add(table, &name, self->data + record->data, record->size);
        } else if (strncmp(kind, "i3c", 3) == 0) {
            if (PackageEntry_findOption(&entry, "geom")) {
                simd::Octaword model = PackageEntry_getOption(&entry, "geom");
                if (PackageEntry_findOption(&entry, "parent")) {
                    simd::Octaword parent = PackageEntry_getOption(&entry, "parent");
                    CollisionMeshes_add(getCollisionMeshes(), Octaword_fromText(entry.name), model, parent, entry.data);
                }
            } else {
                CollisionMeshes_add(getCollisionMeshes(), Octaword_fromText(entry.name), emptyName(), emptyName(), entry.data);
            }
        } else if (strncmp(kind, "anx", 3) == 0) {
            MotionTable_addEvents(getMotionTable(), entry.data);
        }
    }
}

/* The opposite. A list of motions ("anx") stays. */
void Package_removeResources(Package *self)
{
    s32 i;
    Package::Record *record = self->records;

    for (i = 0; i < self->count; i++, record++) {
        PackageEntry entry;
        const char *kind;
        entry.name = self->texts + record->name;
        entry.kind = kind = self->texts + record->kind;
        entry.data = self->data + record->data;
        entry.size = record->size;
        if (strncmp(kind, "tm2", 3) == 0 || strncmp(kind, "cl2", 3) == 0) {
            TexDb_remove(getTexDb(), entry.name, entry.data);
        } else if (strncmp(kind, "cl2", 3) == 0) {      /* never reached, see the line above */
            TextureManager *textures = getTexDb();
            if (PackageEntry_findOption(&entry, "pictname"))
                TexDb_remove(textures, entry.name, entry.data);
        } else if (strncmp(kind, "i3r", 3) == 0) {
            I3dManager *models = i3rTable();
            I3rTable_remove(models, Octaword_fromText(entry.name), entry.data);
        } else if (strcmp(kind, "i3m") == 0) {
            MotionTable *motions = getMotionTable();
            MotionTable_remove(motions, Octaword_fromText(entry.name), entry.data);
        } else if (strcmp(kind, "chx") == 0 || strcmp(kind, "chb") == 0) {
            ChxTable *table = getShapeFiles();
            ShapeFiles_remove(table, Octaword_fromText(entry.name));
        } else if (strncmp(kind, "i3c", 3) == 0) {
            if (!PackageEntry_findOption(&entry, "geom") || PackageEntry_findOption(&entry, "parent")) {
                CollisionMeshes *meshes = getCollisionMeshes();
                CollisionMeshes_remove(meshes, Octaword_fromText(entry.name));
            }
        }
    }
}

void PackageReader_construct_base(PackageReader *self, const void *file)
{
    Package *package = (Package *)operator_new(sizeof(Package));
    package->data = (u8 *)file;
    Package_readHeader(package);
    self->package = package;
}

void PackageReader_construct(PackageReader *self, const void *file)
{
    Package *package = (Package *)operator_new(sizeof(Package));
    package->data = (u8 *)file;
    Package_readHeader(package);
    self->package = package;
}

void PackageReader_destruct_base(PackageReader *self)
{
    if (self->package != 0)
        _ZdlPv(self->package);
}

void PackageReader_destruct(PackageReader *self)
{
    if (self->package != 0)
        _ZdlPv(self->package);
}

const char *PackageEntry_findOption(PackageEntry *self, const char *option) throw()
{
    const char *p = self->kind;
    s32 length = strlen(option);
    s32 c;

    while ((c = *(const u8 *)p) != 0) {
        char first = *option;
        if ((s8)c == first && strncmp(p, option, length) == 0) {
            char next = p[c = length];
            if (next == 0 || next == ' ')
                return p;
            if (next == '=')
                return p + length + 1;
        }
        p++;
    }
    return 0;
}

simd::Octaword PackageEntry_getOption(PackageEntry *self, const char *option) throw()
{
    const char *value = PackageEntry_findOption(self, option);
    if (value != 0) {
        char text[32];
        s32 i;
        for (i = 0; i < 32; i++) {
            text[i] = value[i];
            if (value[i] == ' ') {
                text[i] = 0;
                break;
            }
            if (value[i] == 0)
                break;
        }
        text[31] = 0;
        return Octaword_fromText(text);
    }
    return emptyName();
}

s32 PackageReader_getSection(PackageReader *self, const char *kind, PackageSection *out)
{
    return Package_getSection(self->package, kind, out);
}

void PackageReader_addResources(PackageReader *self)
{
    Package_addResources(self->package);
}

void PackageReader_removeResources(PackageReader *self)
{
    Package_removeResources(self->package);
}

void PackageReader_print(PackageReader *self)
{
    Package_print(self->package);
}

/* ---- Archives ---- */

/* A record of an archive. The next one begins at the next multiple of 16 after the data. */
struct ArchiveRecord {
    u32 tag;                    /* 0x00: an ArchiveTag */
    u32 size;                   /* 0x04 */
    u32 unknown_08[2];
    simd::Octaword name;        /* 0x10 */
    char data[1];               /* 0x30 */
};

/* Three letters, read as a number. */
enum ArchiveTag {
    TAG_END = 0x646E65,         /* "end" */
    TAG_MODEL = 0x737470,       /* "pts" */
    TAG_TEXTURE = 0x326D74,     /* "tm2" */
    TAG_MOTION = 0x6D6E61,      /* "anm" */
    TAG_SCREEN = 0x736975,      /* "uis" */
    TAG_BINARY = 0x6E6962,      /* "bin" */
    TAG_IPC = 0x637069,         /* "ipc" */
    TAG_XML = 0x6C6D78          /* "xml" */
};

struct ArchivePlace {
    ArchiveRecord *record;

    ArchivePlace(ArchiveRecord *r) : record(r) {}
    ArchiveRecord *operator->() const { return record; }
    void next() { record = (ArchiveRecord *)((char *)record + ((record->size + 15) / 16) * 16 + 0x30); }
};

static inline void clear(Archive *self)
{
    self->models.start = 0;
    self->models.finish = 0;
    self->models.endOfStorage = 0;
    self->textures.start = 0;
    self->textures.finish = 0;
    self->textures.endOfStorage = 0;
    self->motions.start = 0;
    self->motions.finish = 0;
    self->motions.endOfStorage = 0;
    self->screens.start = 0;
    self->screens.finish = 0;
    self->screens.endOfStorage = 0;
    self->binaries.start = 0;
    self->binaries.finish = 0;
    self->binaries.endOfStorage = 0;
    self->ipcs.start = 0;
    self->ipcs.finish = 0;
    self->ipcs.endOfStorage = 0;
    self->xmls.start = 0;
    self->xmls.finish = 0;
    self->xmls.endOfStorage = 0;
}

/* ArchiveEntryList_reserve and _add written out, as the first constructor has them. */
static inline void reserveHere(ArchiveEntryList &list, u32 count)
{
    ArchiveEntry *memory = (ArchiveEntry *)malloc(count * sizeof(ArchiveEntry));
    if (memory == 0)
        memory = (ArchiveEntry *)malloc_alloc_oom_malloc(count * sizeof(ArchiveEntry));
    ArchiveEntryList_copyPlain(0, 0, memory, 0);
    ArchiveEntryList_destroyEach(list.start, list.finish, 0);
    ArchiveEntryList_deallocate(list.start, list.endOfStorage - list.start);
    list.start = memory;
    list.finish = memory;
    list.endOfStorage = memory + count;
}

static inline void addHere(ArchiveEntryList &list, const ArchiveEntry &entry)
{
    if (list.finish != list.endOfStorage) {
        if (list.finish != 0)
            ArchiveEntry_copy(list.finish, entry);
        list.finish++;
    } else {
        ArchiveEntryList_insert(&list, list.finish, entry);
    }
}

void Archive_construct_base(Archive *self, ArchiveRecord *first)
{
    clear(self);
    reserveHere(self->models, 4);
    ArchiveEntryList_reserve(&self->textures, 4);
    ArchivePlace record(first);
    u128 unused[1];     /* matching device: 16 bytes of the stack that nothing uses */
    for (;;) {
        switch (record->tag) {
        case TAG_MODEL:
            addHere(self->models, ArchiveEntry(record->name, record->data, record->size));
            break;
        case TAG_TEXTURE:
            ArchiveEntryList_add(&self->textures, ArchiveEntry(record->name, record->data, record->size));
            break;
        case TAG_MOTION:
            ArchiveEntryList_add(&self->motions, ArchiveEntry(record->name, record->data, record->size));
            break;
        case TAG_SCREEN:
            ArchiveEntryList_add(&self->screens, ArchiveEntry(record->name, record->data, record->size));
            break;
        case TAG_BINARY:
            ArchiveEntryList_add(&self->binaries, ArchiveEntry(record->name, record->data, record->size));
            break;
        case TAG_IPC:
            ArchiveEntryList_add(&self->ipcs, ArchiveEntry(record->name, record->data, record->size));
            break;
        case TAG_XML:
            ArchiveEntryList_add(&self->xmls, ArchiveEntry(record->name, record->data, record->size));
            break;
        case TAG_END:
            return;
        }
        record.next();
    }
}

void Archive_construct(Archive *self, ArchiveRecord *first)
{
    clear(self);
    ArchiveEntryList_reserve(&self->models, 4);
    ArchiveEntryList_reserve(&self->textures, 4);
    ArchivePlace record(first);
    u128 unused[1];     /* matching device: 16 bytes of the stack that nothing uses */
    for (;;) {
        switch (record->tag) {
        case TAG_MODEL:
            ArchiveEntryList_add(&self->models, ArchiveEntry(record->name, record->data, record->size));
            break;
        case TAG_TEXTURE:
            ArchiveEntryList_add(&self->textures, ArchiveEntry(record->name, record->data, record->size));
            break;
        case TAG_MOTION:
            ArchiveEntryList_add(&self->motions, ArchiveEntry(record->name, record->data, record->size));
            break;
        case TAG_SCREEN:
            ArchiveEntryList_add(&self->screens, ArchiveEntry(record->name, record->data, record->size));
            break;
        case TAG_BINARY:
            ArchiveEntryList_add(&self->binaries, ArchiveEntry(record->name, record->data, record->size));
            break;
        case TAG_IPC:
            ArchiveEntryList_add(&self->ipcs, ArchiveEntry(record->name, record->data, record->size));
            break;
        case TAG_XML:
            ArchiveEntryList_add(&self->xmls, ArchiveEntry(record->name, record->data, record->size));
            break;
        case TAG_END:
            return;
        }
        record.next();
    }
}

}

static inline Iterator<ArchiveEntry> begin(ArchiveEntryList &list) { return Iterator<ArchiveEntry>(list.start); }
static inline Iterator<const ArchiveEntry> begin(const ArchiveEntryList &list)
{
    return Iterator<const ArchiveEntry>(list.start);
}
static inline Iterator<const ArchiveEntry> end(const ArchiveEntryList &list)
{
    return Iterator<const ArchiveEntry>(list.finish);
}
static inline u32 getSize(const ArchiveEntryList &list) { return u32(end(list) - begin(list)); }
static inline ArchiveEntry &at(ArchiveEntryList &list, u32 index) { return *(begin(list) + index); }

extern "C" {
/* Only textures, models and motions have managers; whoever loads an archive asks for the rest. */
void Archive_addResources(Archive *self)
{
    TextureManager *textures = getTexDb();
    for (u32 i = 0; i < getSize(self->textures); i++)
        TexDb_add(textures, (char *)&at(self->textures, i).name, at(self->textures, i).data, 0);
    I3dManager *models = i3rTable();
    for (u32 i = 0; i < getSize(self->models); i++)
        I3rTable_add(models, at(self->models, i).name, at(self->models, i).data, 0.0f, 10000.0f);
    MotionTable *motions = getMotionTable();
    for (u32 i = 0; i < getSize(self->motions); i++)
        MotionTable_add(motions, &at(self->motions, i).name, at(self->motions, i).data);
}

void Archive_removeResources(Archive *self)
{
    TextureManager *textures = getTexDb();
    for (u32 i = 0; i < getSize(self->textures); i++)
        TexDb_remove(textures, (char *)&at(self->textures, i).name, at(self->textures, i).data);
    I3dManager *models = i3rTable();
    for (u32 i = 0; i < getSize(self->models); i++)
        ((s32 (*)(I3dManager *, simd::Octaword *, void *))I3rTable_remove)(models, &at(self->models, i).name, at(self->models, i).data);
    MotionTable *motions = getMotionTable();
    for (u32 i = 0; i < getSize(self->motions); i++)
        ((s32 (*)(MotionTable *, simd::Octaword *, void *))MotionTable_remove)(motions, &at(self->motions, i).name, at(self->motions, i).data);
}

void ArchiveReader_construct_base(ArchiveReader *self, void *file)
{
    Archive *archive = (Archive *)operator_new(sizeof(Archive));
    Archive_construct(archive, (ArchiveRecord *)file);
    self->archive = archive;
}

void ArchiveReader_construct(ArchiveReader *self, void *file)
{
    Archive *archive = (Archive *)operator_new(sizeof(Archive));
    Archive_construct(archive, (ArchiveRecord *)file);
    self->archive = archive;
}

static inline void deleteArchive(Archive *archive)
{
    ArchiveEntryList_destruct(&archive->xmls);
    ArchiveEntryList_destruct(&archive->ipcs);
    ArchiveEntryList_destruct(&archive->binaries);
    ArchiveEntryList_destruct(&archive->screens);
    ArchiveEntryList_destruct(&archive->motions);
    ArchiveEntryList_destruct(&archive->textures);
    ArchiveEntryList_destroyEach(archive->models.start, archive->models.finish, 0);
    ArchiveEntryList_freeMemory(&archive->models);
    _ZdlPv(archive);
}

void ArchiveReader_destruct_base(ArchiveReader *self)
{
    if (self->archive != 0)
        deleteArchive(self->archive);
}

void ArchiveReader_destruct(ArchiveReader *self)
{
    if (self->archive != 0)
        deleteArchive(self->archive);
}

s32 ArchiveReader_getModelCount(ArchiveReader *self)
{
    Archive *archive = self->archive;
    return archive->models.finish - archive->models.start;
}

ArchiveEntry *ArchiveReader_getModel(ArchiveReader *self, s32 index)
{
    return &self->archive->models.start[index];
}

s32 ArchiveReader_getTextureCount(ArchiveReader *self)
{
    Archive *archive = self->archive;
    return archive->textures.finish - archive->textures.start;
}

ArchiveEntry *ArchiveReader_getTexture(ArchiveReader *self, s32 index)
{
    return &self->archive->textures.start[index];
}

void *ArchiveReader_getTextureData(ArchiveReader *self, s32 index)
{
    return at(self->archive->textures, index).data;
}

s32 ArchiveReader_getMotionCount(ArchiveReader *self)
{
    Archive *archive = self->archive;
    return archive->motions.finish - archive->motions.start;
}

ArchiveEntry *ArchiveReader_getMotion(ArchiveReader *self, s32 index)
{
    return &self->archive->motions.start[index];
}

s32 ArchiveReader_getScreenCount(ArchiveReader *self)
{
    Archive *archive = self->archive;
    return archive->screens.finish - archive->screens.start;
}

ArchiveEntry *ArchiveReader_getScreen(ArchiveReader *self, s32 index)
{
    return &self->archive->screens.start[index];
}

void *ArchiveReader_getScreenData(ArchiveReader *self, s32 index)
{
    return at(self->archive->screens, index).data;
}

s32 ArchiveReader_getBinaryCount(ArchiveReader *self)
{
    Archive *archive = self->archive;
    return archive->binaries.finish - archive->binaries.start;
}

ArchiveEntry *ArchiveReader_getBinary(ArchiveReader *self, s32 index)
{
    return &self->archive->binaries.start[index];
}

void *ArchiveReader_getBinaryData(ArchiveReader *self, s32 index)
{
    return at(self->archive->binaries, index).data;
}

s32 ArchiveReader_getBinarySize(ArchiveReader *self, s32 index)
{
    return at(self->archive->binaries, index).size;
}

ArchiveEntry *ArchiveReader_getIpc(ArchiveReader *self, s32 index)
{
    return &self->archive->ipcs.start[index];
}

void *ArchiveReader_getIpcData(ArchiveReader *self, s32 index)
{
    return at(self->archive->ipcs, index).data;
}

void *ArchiveReader_getXmlData(ArchiveReader *self, s32 index)
{
    return at(self->archive->xmls, index).data;
}

s32 ArchiveReader_getXmlSize(ArchiveReader *self, s32 index)
{
    return at(self->archive->xmls, index).size;
}

void ArchiveReader_addResources(ArchiveReader *self)
{
    Archive_addResources(self->archive);
}

void ArchiveReader_removeResources(ArchiveReader *self)
{
    Archive_removeResources(self->archive);
}
}

/* ---- Controllers ---- */

/* What a controller sends; a recording is a list of these. */
struct PadData {
    u16 buttons;                /* 0x00: see pads_buttonNumbers */
    u8 sticks[4];               /* 0x02: left x, left y, right x, right y; 128 is the middle */
};

struct Vibration {
    bool small;                 /* 0x00: the weak motor is on or off */
    f32 big;                    /* 0x04: strength of the strong motor, 0 to 1 */
};

struct Pad {
    u8 *buffer;                 /* 0x00: 256 bytes for the library */
    s32 socket;                 /* 0x04: number of the controller in the library */
    s32 pressed;                /* 0x08: buttons that went down in this frame */
    PadData data;               /* 0x0C */
    Vibration vibration;        /* 0x14: what the motors do now */
};                              /* 0x1C */

#ifdef VERSION_SCPS_15096
/* The Japanese version writes a recording to its file part by part and also reads it like that. */
struct PadRecorder {
    PadData data[64];
    s32 count;                  /* 0x180 */
    s32 file;                   /* 0x184 */
};

struct PadPlayer {
    PadData data[64];
    u8 isLastPart;              /* 0x180 */
    s32 count;                  /* 0x184 */
    s32 index;                  /* 0x188 */
    s32 file;                   /* 0x18C */
};
#else
/* The other versions keep all of it in memory. */
struct PadRecorder {
    const char *file;           /* 0x00 */
    PadData *data;              /* 0x04 */
    s32 count;                  /* 0x08 */
};

struct PadPlayer {
    PadData *file;              /* 0x00: the whole file */
    u32 size;                   /* 0x04 */
    s32 unknown_08;
    PadData *data;              /* 0x0C: the same as file */
    s32 count;                  /* 0x10 */
    s32 index;                  /* 0x14 */
};
#endif

/* 0x1C20 = two minutes with 60 frames in a second. */
enum { RECORDING_FRAMES = 0x1C20 };

struct PadManagerData {
    Pad pads[2];                /* 0x00 */
    PadRecorder *recorder;      /* 0x38: 0 if nothing is recorded */
    PadPlayer *player;          /* 0x3C: 0 if nothing is played back */
    Vibration wanted[2];        /* 0x40: what pads_vibrate asked for in this frame */
};                              /* 0x50 */

struct SocketParameters {
    s32 option, port, slot, number, unknown_10;
};

struct StickVector {
    f32 x, y, z, w;
};

extern "C" {
extern PadManagerData *padManager;
extern const s32 pads_buttonNumbers[16];                /* below */

s32 sceDbcInit();
s32 sceDbcEnd();
s32 scePad2Init(s32);
s32 scePad2End();
s32 scePad2CreateSocket(SocketParameters *, void *buffer);
s32 scePad2DeleteSocket(s32 socket);
s32 scePad2GetState(s32 socket);
s32 scePad2Read(s32 socket, void *out);
s32 scePad2GetButtonInfo(s32 socket, const void *data, s32 button);
s32 sceVibSetActParam(s32 socket, s32, u8 *profile, s32 size, void *motors);
s32 sceOpen(const char *, s32, ...);
s32 sceClose(s32);
s32 sceWrite(s32, const void *, s32);
void *memalign(s32 align, s32 size);               /* memalign */
void *_Znwj(u32);                                       /* operator new */
void *MemoryManager_allocate(s32 size, const char *what, const char *function) throw();
s32 FileBuffer_getDefaultAllocator();                                    /* a file that is loaded as a whole */
void FileBuffer_construct(PadPlayer *, const char *file, s32, s32);
void FileBuffer_destruct(PadPlayer *);

void PadManager_construct(void *);
void PadManager_destruct(PadManagerData *);
void PadRecorder_save(PadRecorder *);
void Pad_update(Pad *self, Vibration *wanted, PadData *recorded);
void Pad_readButtons(Pad *self, void *data);
StickVector pads_stickToVector(s32 x, s32 y);
void PadPlayer_advanceFrame(PadPlayer *);                     /* the next frame; reads the next part of the file when it has to */

void pads_open()
{
    if (sceDbcInit() == 1)
        scePad2Init(0);
    PadManagerData *made = (PadManagerData *)operator_new(sizeof(PadManagerData));
    PadManager_construct(made);
    padManager = made;
}

void pads_close()
{
    PadManagerData *manager = padManager;
    if (manager != 0) {
        PadManager_destruct(manager);
        _ZdlPv(manager);
    }
    padManager = 0;
    scePad2End();
    sceDbcEnd();
}

#ifdef VERSION_SCPS_15096
static inline void append(PadRecorder *recorder, PadData *data)
{
    PadData *to = recorder->data;
    to += recorder->count++;
    *to = *data;
}

static inline u8 isAtEnd(PadPlayer *player)
{
    return player->isLastPart && player->index == player->count;
}

static inline PadData *getFrame(PadPlayer *player)
{
    if (!isAtEnd(player) && player->index >= 0)
        return &player->data[player->index];
    return 0;
}

static inline PadData *getSecond(PadPlayer *player)
{
    if (!isAtEnd(player) && player->index >= 0) {
        s32 next = player->index + 1;
        return &player->data[next];
    }
    return 0;
}
#else
static inline void advance(PadPlayer *player)
{
    if (player->index < player->count)
        player->index++;
}

static inline PadData *getFrame(PadPlayer *player)
{
    if (player->index >= 0 && player->index < player->count)
        return &player->data[player->index];
    return 0;
}
#endif

void pads_update()
{
    if (padManager->player != 0) {
#ifdef VERSION_SCPS_15096
        PadPlayer_advanceFrame(padManager->player);
        Pad_update(&padManager->pads[0], &padManager->wanted[0], getFrame(padManager->player));
        Pad_update(&padManager->pads[1], &padManager->wanted[1], getSecond(padManager->player));
#else
        advance(padManager->player);
        Pad_update(&padManager->pads[0], &padManager->wanted[0], getFrame(padManager->player));
        Pad_update(&padManager->pads[1], &padManager->wanted[1], 0);
#endif
    } else {
        Pad_update(&padManager->pads[0], &padManager->wanted[0], 0);
        Pad_update(&padManager->pads[1], &padManager->wanted[1], 0);
    }

    {
        PadManagerData *manager = padManager;
        StickVector left = pads_stickToVector(manager->pads[0].data.sticks[0], manager->pads[0].data.sticks[1]);
        StickVector right = pads_stickToVector(manager->pads[0].data.sticks[2], manager->pads[0].data.sticks[3]);
        PadState state;
        state.leftX = left.x;
        state.leftY = left.y;
        state.rightX = right.x;
        state.rightY = right.y;
        s32 pressed = manager->pads[0].pressed;
        s32 buttons = manager->pads[0].data.buttons;
        state.buttons = buttons;
        state.pressed = pressed;
        *pads_states = state;
    }
    {
        PadManagerData *manager = padManager;
        StickVector left = pads_stickToVector(manager->pads[1].data.sticks[0], manager->pads[1].data.sticks[1]);
        StickVector right = pads_stickToVector(manager->pads[1].data.sticks[2], manager->pads[1].data.sticks[3]);
        PadState state;
        state.leftX = left.x;
        state.leftY = left.y;
        state.rightX = right.x;
        state.rightY = right.y;
        s32 buttons = manager->pads[1].data.buttons;
        s32 pressed = manager->pads[1].pressed;
        state.buttons = buttons;
        state.pressed = pressed;
        *(pads_states + 1) = state;
    }

    PadRecorder *recorder = padManager->recorder;
#ifdef VERSION_SCPS_15096
    if (recorder != 0) {
        append(recorder, &padManager->pads[0].data);
        append(recorder, &padManager->pads[1].data);
        if (recorder->count >= 64) {
            sceWrite(recorder->file, recorder->data, recorder->count * 6);
            recorder->count = 0;
        }
    }
#else
    if (recorder != 0 && recorder->count < RECORDING_FRAMES) {
        PadData *to = recorder->data;
        to += recorder->count++;
        *to = padManager->pads[0].data;
    }
#endif
    PadManagerData *manager = padManager;
    manager->wanted[0].small = 0;
    manager->wanted[0].big = 0;
    manager->wanted[1].small = 0;
    manager->wanted[1].big = 0;
}

void pads_vibrate(s32 pad, bool small, f32 big)
{
    PadManagerData *manager = (PadManagerData *)((u8 *)padManager + pad * sizeof(Vibration));     /* so that wanted[0] is the pad's */
    u32 anySmall = manager->wanted[0].small | small;
    f32 before = manager->wanted[0].big;
    /* matching device: a loop of one round keeps the order of the stores. */
    for (;;) {
        manager->wanted[0].big = before >? big;
        manager->wanted[0].small = anySmall != 0;
        break;
    }
}

/* pads_stopVibration stands in texture_animation/pads_stopVibration.c */

void pads_startRecording(const char *file)
{
#ifdef VERSION_SCPS_15096
    char path[0x80];
#endif
    if (padManager->player != 0)
        pads_stopPlayback();
    if (padManager->recorder != 0)
        pads_stopRecording();
    PadManagerData *manager = padManager;
    PadRecorder *made = (PadRecorder *)operator_new(sizeof(PadRecorder));
#ifdef VERSION_SCPS_15096
    made->count = 0;
    sprintf(path, "host0:%s", file);
    made->file = sceOpen(path, 0x602);
    manager->recorder = made;
#else
    made->file = file;
    made->count = 0;
    PadData *data = (PadData *)MemoryManager_allocate(RECORDING_FRAMES * sizeof(PadData), "PadRecorder",
                                             "<unnamed>::Recorder::Recorder(const char*)");
    manager->recorder = made;
    made->data = data;
#endif
}

/* Not used, and what it was for is not known. */
void pads_unusedEmpty()
{
}

void pads_stopRecording()
{
#ifdef VERSION_SCPS_15096
    PadRecorder *recorder = padManager->recorder;
    sceWrite(recorder->file, recorder->data, recorder->count * 6);
    recorder->count = 0;
    PadRecorder *done = padManager->recorder;
    if (done) {
        sceClose(done->file);
        _ZdlPv(done);
    }
#else
    PadRecorder *recorder = padManager->recorder;
    if (recorder) {
        PadRecorder_save(recorder);
        _ZdlPv(recorder);
    }
#endif
    padManager->recorder = 0;
}

void pads_startPlayback(const char *file)
{
    PadManagerData *manager;
    PadPlayer *made;
    if (padManager->player)
        pads_stopPlayback();
    if (padManager->recorder)
        pads_stopRecording();
    manager = padManager;
#ifdef VERSION_SCPS_15096
    char path[128];
    made = (PadPlayer *)_Znwj(sizeof(PadPlayer));
    made->isLastPart = 0;
    made->index = -1;
    sprintf(path, "host0:%s", file);
    made->file = sceOpen(path, 1);
    manager->player = made;
#else
    made = (PadPlayer *)_Znwj(sizeof(PadPlayer));
    FileBuffer_construct(made, file, FileBuffer_getDefaultAllocator(), 0);
    manager->player = made;
    made->data = made->file;
    made->count = made->size / 6;
    made->index = -1;
#endif
}

void pads_stopPlayback()
{
    PadPlayer *player = padManager->player;
    if (player) {
#ifdef VERSION_SCPS_15096
        sceClose(player->file);
#else
        FileBuffer_destruct(player);
#endif
        _ZdlPv(player);
    }
    padManager->player = 0;
}

/* The start of the program: the constructors of the two states, which do nothing. */
void pads_initializeStatics(s32 initialize, s32 priority)
{
    if (((priority ^ 0xFFFF) | (initialize ^ 1)) == 0) {
        s32 i = 1;
        do {
            i--;
        } while (i != -1);
    }
}

void pads_initializeAtStart()
{
    pads_initializeStatics(1, 0xFFFF);
}

/* ---- The parts of std::vector for the lists of entries ---- */

void PackageEntryList_construct(PackageEntryList *self, const void *)
{
    self->start = 0;
    self->finish = 0;
    self->endOfStorage = 0;
}

void free(void *) throw();

void PackageEntryList_freeMemory(PackageEntryList *self) throw()
{
    PackageEntry *memory = self->start;
    if (self->endOfStorage - memory != 0)
        free(memory);
}

void PackageEntryList_destroyEach(PackageEntry *first, PackageEntry *end, s32) throw()
{
    while (first != end)
        first++;
}

void ArchiveEntry_copy(ArchiveEntry *self, const ArchiveEntry &other)
{
    s32 size = other.size;
    void *data = other.data;
    self->name = other.name;
    self->data = data;
    self->size = size;
}

/* uninitialized_copy with pointers; it is also called without a list, only for its effect on nothing. */
ArchiveEntry *ArchiveEntryList_copyPlain(ArchiveEntry *first, ArchiveEntry *end, ArchiveEntry *to, s32)
{
    while (first != end) {
        if (to) {
            to->name = first->name;
            to->data = first->data;
            to->size = first->size;
        }
        ++first;
        ++to;
    }
    return to;
}

void ArchiveEntryList_deallocate(ArchiveEntry *memory, u32 count)
{
    if (count != 0)
        free(memory);
}

void ArchiveEntryList_destroyEach(ArchiveEntry *first, ArchiveEntry *end, s32)
{
    while (first != end)
        first++;
}

/* A part of ArchiveEntryList_reserve. */
ArchiveEntry *ArchiveEntryList_allocateAndCopy(ArchiveEntryList *, u32 count, ArchiveEntry *first, ArchiveEntry *end)
{
    ArchiveEntry *memory;
    if (count != 0) {
        u32 size = count * sizeof(ArchiveEntry);
        void *made = malloc(size);
        if (made == 0)
            made = malloc_alloc_oom_malloc(size);
        memory = (ArchiveEntry *)made;
    } else {
        memory = 0;
    }
    ArchiveEntryList_copyPlain(first, end, memory, 0);
    return memory;
}

void ArchiveEntryList_freeMemory(ArchiveEntryList *self)
{
    ArchiveEntry *memory = self->start;
    if (self->endOfStorage - memory != 0)
        free(memory);
}

void ArchiveEntryList_destruct(ArchiveEntryList *self)
{
    ArchiveEntry *end = self->finish;
    for (ArchiveEntry *entry = self->start; entry != end; entry++) {
    }
    ArchiveEntryList_freeMemory(self);
    asm volatile("");       /* matching device: the last call stays a call */
}

/* ---- Controllers: the functions of the classes ---- */

/* A stick to a vector of a length up to about 1. In the middle, up to 0.375, it counts as not moved. */
void pads_stickToVector_(StickVector *out, s32 x, s32 y) asm("pads_stickToVector");
void pads_stickToVector_(StickVector *out, s32 x, s32 y)
{
    f32 right = (x - 128) * (1.0f / 120.0f);
    out->x = right;
    f32 down = (y - 128) * (1.0f / 120.0f);
    out->y = down;
    f32 square = right * right + down * down;
    if (square < 0.375f * 0.375f) {
        out->x = out->y = 0.0f;
        return;
    }
    f32 length = __builtin_sqrtf(square);
    length = (length - 0.375f) / (length * 0.625f);
    f32 value;
    value = down * length;
    value = value >? -1.0f;
    value = value <? 1.0f;
    out->y = value;
    /* matching device: a loop of one round keeps both halves apart. */
    for (;;) {
        f32 other = right * length;
        other = other >? -1.0f;
        other = other <? 1.0f;
        out->x = other;
        break;
    }
}

static inline bool isChanged(Pad *self, Vibration *wanted)
{
    return self->vibration.small != wanted->small || self->vibration.big != wanted->big;
}

/* recorded: takes the place of the controller, or 0. The motors get a command only when something changes. */
void Pad_update(Pad *self, Vibration *wanted, PadData *recorded)
{
    u8 buffer[0x20];
    u8 motors[2];
    u8 profile;
    u16 before = self->data.buttons;

    if (recorded != 0) {
        self->data = *recorded;
    } else if (scePad2GetState(self->socket) != 1 || scePad2Read(self->socket, buffer) <= 0) {
        self->data.buttons = 0;
        self->data.sticks[0] = 128;
        self->data.sticks[1] = 128;
        self->data.sticks[2] = 128;
        self->data.sticks[3] = 128;
    } else {
        Pad_readButtons(self, buffer);
        if (isChanged(self, wanted)) {
            self->vibration = *wanted;
            profile = 3;
            s32 strength = (s32)(self->vibration.big * 255.0f);
            motors[1] = strength >> 7;
            s32 first = (strength << 1) & 0xFF;
            if (self->vibration.small)
                first |= 1;
            motors[0] = first;
            sceVibSetActParam(self->socket, 1, &profile, 2, motors);
        }
    }
    self->pressed = self->data.buttons & ~before;
}

/* The numbers of the library for the buttons, in the order of the bits of PadData::buttons: select, L3, R3, start, up, right,
 * down, left, L2, R2, L1, R1, triangle, circle, cross, square. */
const s32 pads_buttonNumbers[16] = {0, 3, 4, 6, 7, 5, 12, 14, 15, 13, 10, 8, 1, 11, 9, 2};

void Pad_readButtons(Pad *self, void *data)
{
    u32 buttons = 0;
    for (s32 i = 0; i < 16; i++) {
        if (scePad2GetButtonInfo(self->socket, data, pads_buttonNumbers[i]))
            buttons |= 1 << i;
    }
    self->data.buttons = buttons;
    self->data.sticks[0] = scePad2GetButtonInfo(self->socket, data, 0x12);
    self->data.sticks[1] = scePad2GetButtonInfo(self->socket, data, 0x13);
    self->data.sticks[2] = scePad2GetButtonInfo(self->socket, data, 0x10);
    self->data.sticks[3] = scePad2GetButtonInfo(self->socket, data, 0x11);
}
}

/* The class of padManager, for its constructor: the compiler makes it with the list of the wishes as an array of objects. */
struct VibrationRequest {
    bool small;
    f32 big;

    VibrationRequest() : small(0), big(0) {}
    ~VibrationRequest() {}
};

struct PadPorts {
    Pad pads[2];

    template <int i> void open()
    {
        SocketParameters parameters;
        pads[i].vibration.small = 0;
        pads[i].vibration.big = 0;
        pads[i].buffer = (u8 *)memalign(0x40, 0x100);
        memset(pads[i].buffer, 0, 0x100);
        parameters.option = 2;
        parameters.port = i;
        parameters.slot = 0;
        pads[i].socket = scePad2CreateSocket(&parameters, pads[i].buffer);
        pads[i].data.buttons = 0;
        pads[i].data.sticks[0] = 128;
        pads[i].data.sticks[1] = 128;
        pads[i].data.sticks[2] = 128;
        pads[i].data.sticks[3] = 128;
    }
    PadPorts()
    {
        open<0>();
        open<1>();
    }
};

struct PadManager : PadPorts {
    PadRecorder *recorder;
    PadPlayer *player;
    VibrationRequest wanted[2];

    PadManager();
};

PadManager::PadManager() : recorder(0), player(0) {}

extern "C" {
void PadManager_destruct(PadManagerData *self)
{
    PadRecorder *recorder = self->recorder;
    if (recorder != 0) {
#ifdef VERSION_SCPS_15096
        sceClose(recorder->file);
#else
        PadRecorder_save(recorder);
#endif
        _ZdlPv(recorder);
    }
    PadPlayer *player = self->player;
    if (player != 0) {
#ifdef VERSION_SCPS_15096
        sceClose(player->file);
#else
        FileBuffer_destruct(player);
#endif
        _ZdlPv(player);
    }
    scePad2DeleteSocket(self->pads[1].socket);
    scePad2DeleteSocket(self->pads[0].socket);
    asm("");                /* matching device: the last call stays a call */
}
}
