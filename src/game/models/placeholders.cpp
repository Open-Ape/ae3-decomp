/*
 * The named places of a stage (placeholders.h): reads them from the data of the stage and finds them by name.
 */
#include "game/models/placeholders.h"
#include "m2c_ee_packed.h"

struct Matrix {
    simd::Vector rows[4];       /* the last one is the position */
};

/* One place in the file. */
struct PlaceholderEntry {
    char name[0x40];
    f32 position[4];
    f32 rotation[4];
    f32 scale[3];
    u8 pad6C[4];
    s32 unknown_70;
    s32 optionCount;
    s32 linkLine;
    u8 pad7C[4];
    char lines[1][32];          /* optionCount lines, and one more if linkLine is not 0 */
};

struct PlaceholderFile {
    s32 count;
    s32 offsets[1];             /* where each entry begins, from the start of the file */
};

/* A map from long names to pointers. It belongs to the area files. */
struct NameMap {
    void *table;
};

struct Pool;

/*
 * What the map calls for each entry. There are two families of the same form, one for reading and one for freeing. Place 0
 * of each table (call) is the one that the map knows; it calls place 3 (visit) of the class below.
 */
struct NameMapVisitor {
    const void **functions;
};
typedef void (*NameMapVisit)(NameMapVisitor *self, const simd::Octaword *name, Placeholder *place);

/* Hands each placeholder to the visitor of the caller. */
struct PlaceholderMapVisitor : NameMapVisitor {
    PlaceholderVisitor *visitor;
};

/* Frees the lines of each placeholder; the placeholders themselves lie in the pool. */
struct PlaceholderDestroyer : NameMapVisitor {
};

struct PlaceholderStore {
    Pool *pool;                 /* the placeholders */
    NameMap byName;
};

/* A vector of four numbers. */
static inline u128 makeVector(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((m2c_ee_v4si)zw, (m2c_ee_v4si)xy);
}

/* The vector with another w. */
static inline simd::Floats withW(u128 v, f32 w)
{
    return (simd::Floats)m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}

inline void *operator new(__SIZE_TYPE__, void *place) { return place; }

/* The parts of the file. */
struct PlaceholderReader {
    const u8 *data;
    const PlaceholderFile *file;
    const u8 *entries;          /* behind the offsets; not used */

    PlaceholderReader(const void *start)
    {
        data = (const u8 *)start;
        file = (const PlaceholderFile *)start;
        /* matching device: the sum starts with the count. */
        entries = (const u8 *)(file->count * 16 + (u32)start + 0x20);
    }
    ~PlaceholderReader() {}

    const PlaceholderEntry *entry(s32 i) const
    {
        if (i >= file->count)
            return 0;
        /* matching device: the offset of the number is added to the address of the file, not the other way round. */
        return (const PlaceholderEntry *)(data + *(const s32 *)((const u8 *)file + (i << 2) + 4));
    }
};

/* matching device: throw() leaves out the cleanup code behind new. */
extern "C" {
void MemoryPool_construct(Pool *, s32 size, s32 count, s32 grow) throw();
void *MemoryPool_allocate(Pool *) throw();
void Placeholder_construct(Placeholder *self, const simd::Octaword &name, u128 position, u128 rotation, u128 scale,
                           s32 optionCount, s32 linkLine, s32 unknown_50) throw();
simd::Octaword Octaword_fromText(const char *);
}

/* A pool for objects of one size. It belongs to the area files. */
struct Pool {
    s32 words[4];
    Pool(s32 size, s32 count, s32 grow) { MemoryPool_construct(this, size, count, grow); }
};

/* How the reader makes a placeholder: in the pool, from a text and numbers or from an entry of the file. */
struct NewPlaceholder : Placeholder {
    NewPlaceholder(const char *name, u128 position, u128 rotation, u128 scale, s32 optionCount, s32 linkLine, s32 unknown)
    {
        Placeholder_construct(this, Octaword_fromText(name), position, rotation, scale, optionCount, linkLine, unknown);
    }
    NewPlaceholder(const PlaceholderEntry *e)
    {
        /* matching device: the vectors are packed from the last to the first. */
        u128 scale = makeVector(e->scale[0], e->scale[1], e->scale[2], 0.0f);
        u128 rotation = makeVector(e->rotation[0], e->rotation[1], e->rotation[2], e->rotation[3]);
        u128 position = makeVector(e->position[0], e->position[1], e->position[2], e->position[3]);
        simd::Octaword key = Octaword_fromText(e->name);
        Placeholder_construct(this, key, position, rotation, scale, e->optionCount, e->linkLine, e->unknown_70);
    }
    void *operator new(__SIZE_TYPE__, Pool *pool) throw() { return MemoryPool_allocate(pool); }

    void setLine(s32 i, const simd::Octaword &line) { lines[i] = line; }
};

extern "C" {
extern simd::Octaword placeholder_noLink;
void Matrix_construct(Matrix *);                           /* the constructor of a matrix; does nothing */
Matrix *Matrix_fromQuaternion(Matrix *out, u128 quaternion);
extern const void *PlaceholderMapVisitor_vtable[], *PlaceholderMapVisitorBase_vtable[];
extern const void *PlaceholderDestroyer_vtable[], *PlaceholderDestroyerBase_vtable[];
extern const void *NameMapVisitor_vtable[], *NameMapDestroyer_vtable[];         /* the tables of the common base of each family */
void _ZdlPv(void *) throw();
void *_Znwj(u32) throw();
void MemoryPool_destruct(Pool *);                             /* the destructor of a pool */
/* a map from long names to pointers */
void NameMap_construct(NameMap *);
void NameMap_destruct(NameMap *);                          /* its destructor */
void NameMap_add(NameMap *, const simd::Octaword &name, Placeholder *);
/* 0 if there is none */
Placeholder *NameMap_find(NameMap *, const simd::Octaword &name);
void NameMap_forEach(NameMap *, NameMapVisitor *);       /* calls it for each entry */
void NameMap_forEachWithDestroyer(NameMap *, NameMapVisitor *);         /* the same, for the second family */

simd::Octaword *Placeholder_getLink(Placeholder *self)
{
    if (self->linkLine)
        return &self->lines[self->linkLine - 1];
    return &placeholder_noLink;
}

/* The rotation is a quaternion; each of the first three rows is multiplied with one number of the scale. */
Matrix *Placeholder_getMatrix(Matrix *out, Placeholder *self)
{
    Matrix_construct(out);
    Matrix_fromQuaternion(out, self->rotation);
    simd::Floats scale = self->scale;
    out->rows[0] = __builtin_mips5900_vmulbc(7, out->rows[0], scale, 1, out->rows[0]);
    out->rows[1] = __builtin_mips5900_vmulbc(7, out->rows[1], scale, 2, out->rows[1]);
    out->rows[2] = __builtin_mips5900_vmulbc(7, out->rows[2], scale, 4, out->rows[2]);
    out->rows[3] = withW(self->position, 1.0f);
    return out;
}

void PlaceholderStore_construct(PlaceholderStore *self, const PlaceholderFile *file);
void PlaceholderPool_destruct(Pool *self);
void PlaceholderDestroyerBase_construct(PlaceholderDestroyer *self);
void PlaceholderDestroyer_destruct(PlaceholderDestroyer *self);
void NameMapVisitor_destruct_base(NameMapVisitor *self);               /* the destructor of the common base of the first family */

static inline void construct(PlaceholderTable *self, const void *file)
{
    PlaceholderStore *store = (PlaceholderStore *)_Znwj(sizeof(PlaceholderStore));
    PlaceholderStore_construct(store, (const PlaceholderFile *)file);
    self->store = store;
}

void PlaceholderTable_construct_base(PlaceholderTable *self, const void *file)
{
    construct(self, file);
}

void PlaceholderTable_construct(PlaceholderTable *self, const void *file)
{
    construct(self, file);
}

/* The two copies of the destructor differ only in the way in which they call the destructor of the pool. */
#define DESTROY(self, destroyPool) \
    PlaceholderStore *store = self->store; \
    if (store) { \
        PlaceholderDestroyer destroyer; \
        PlaceholderDestroyerBase_construct(&destroyer); \
        destroyer.functions = PlaceholderDestroyer_vtable; \
        NameMap_forEachWithDestroyer(&store->byName, &destroyer); \
        PlaceholderDestroyer_destruct(&destroyer); \
        Pool *pool = store->pool; \
        if (pool) { \
            destroyPool(pool); \
            _ZdlPv(pool); \
        } \
        NameMap_destruct(&store->byName); \
        _ZdlPv(store); \
    }

void PlaceholderTable_destruct_base(PlaceholderTable *self)
{
    DESTROY(self, MemoryPool_destruct)
}

void PlaceholderTable_destruct(PlaceholderTable *self)
{
    DESTROY(self, PlaceholderPool_destruct)
}

Placeholder *PlaceholderTable_find(PlaceholderTable *self, const simd::Octaword &name)
{
    /* matching device: the reference keeps the last call from becoming a jump. */
    Placeholder *const &found = NameMap_find(&self->store->byName, name);
    return found;
}

void PlaceholderTable_visit(PlaceholderTable *self, PlaceholderVisitor *visitor)
{
    PlaceholderMapVisitor each;
    each.visitor = visitor;
    each.functions = PlaceholderMapVisitor_vtable;
    NameMap_forEach(&self->store->byName, &each);
    each.functions = PlaceholderMapVisitorBase_vtable;
    NameMapVisitor_destruct_base(&each);
}

/* matching device: Octaword_fromText with the address of its result as an ordinary argument, for a call at the end. */
void initName(simd::Octaword *out, const char *text) asm("Octaword_fromText");

/* The compiler's own function for the variables of this file; 1 and 0xFFFF are its numbers for "initialise, normal order". */
void placeholders_initVariables(s32 initialize, s32 priority)
{
    /* matching device: both tests in one. */
    if (((priority ^ 0xFFFF) | (initialize ^ 1)) == 0)
        initName(&placeholder_noLink, "");
}

void placeholders_initialize()
{
    placeholders_initVariables(1, 0xFFFF);
}

/* The inline functions of this file. */

void PlaceholderDestroyerBase_construct(PlaceholderDestroyer *self)
{
    self->functions = PlaceholderDestroyerBase_vtable;
}

void PlaceholderDestroyer_delete(PlaceholderDestroyer *self)
{
    self->functions = NameMapDestroyer_vtable;
    _ZdlPv(self);
}

void PlaceholderDestroyer_destruct(PlaceholderDestroyer *self)
{
    self->functions = NameMapDestroyer_vtable;
}

void PlaceholderDestroyer_visit(PlaceholderDestroyer *, const simd::Octaword *, Placeholder *place)
{
    place->~Placeholder();
}

static inline void insert(NameMap *map, const simd::Octaword &name, Placeholder *place)
{
    NameMap_add(map, name, place);
}

/* Reads the file: all placeholders lie in one pool, the map finds them by name. "_origin" is added in front. */
void PlaceholderStore_construct(PlaceholderStore *self, const PlaceholderFile *file)
{
    NameMap *map = &self->byName;
    NameMap_construct(map);
    PlaceholderReader *reader = new PlaceholderReader(file);
    self->pool = new Pool(sizeof(Placeholder), reader->file->count + 1, 1);
    insert(map, Octaword_fromText("_origin"),
           new (self->pool) NewPlaceholder("_origin", makeVector(0.0f, 0.0f, 0.0f, 0.0f),
                                           makeVector(0.0f, 0.0f, 0.0f, 0.0f),
                                           makeVector(0.0f, 0.0f, 0.0f, 0.0f), 0, 0, 0));
    for (s32 i = 0; i < reader->file->count; i++) {
        const PlaceholderEntry *entry = reader->entry(i);
        NewPlaceholder *place = new (self->pool) NewPlaceholder(entry);
        s32 line;
        for (line = 0; line < entry->optionCount; line++)
            place->setLine(line, Octaword_fromText(entry->lines[line]));
        if (entry->linkLine)
            place->setLine(line, Octaword_fromText(entry->lines[line]));
        insert(map, Octaword_fromText(entry->name), place);
    }
    delete reader;
}

void PlaceholderMapVisitorBase_delete(PlaceholderMapVisitor *self)
{
    self->functions = NameMapVisitor_vtable;
    _ZdlPv(self);
}

void PlaceholderMapVisitorBase_destruct(PlaceholderMapVisitor *self)
{
    self->functions = NameMapVisitor_vtable;
}

void PlaceholderPool_destruct(Pool *self)
{
    MemoryPool_destruct(self);
    /* matching device: keeps the last call from becoming a jump. */
    asm("");
}

void PlaceholderMapVisitor_delete(PlaceholderMapVisitor *self)
{
    self->functions = NameMapVisitor_vtable;
    _ZdlPv(self);
}

void PlaceholderMapVisitor_destruct(PlaceholderMapVisitor *self)
{
    self->functions = NameMapVisitor_vtable;
}

void PlaceholderMapVisitor_visit(PlaceholderMapVisitor *self, const simd::Octaword *, Placeholder *place)
{
    self->visitor->visit(place);
}

void PlaceholderMapVisitorBase_call(PlaceholderMapVisitor *self, const simd::Octaword *name, Placeholder *place)
{
    ((NameMapVisit)self->functions[3])(self, name, place);
}

void PlaceholderDestroyerBase_call(PlaceholderDestroyer *self, const simd::Octaword *name, Placeholder *place)
{
    ((NameMapVisit)self->functions[3])(self, name, place);
}

/* Placeholder_construct stands here: placeholders/Placeholder_construct.c */

void PlaceholderDestroyerBase_delete(PlaceholderDestroyer *self)
{
    self->functions = NameMapDestroyer_vtable;
    _ZdlPv(self);
}

void PlaceholderDestroyerBase_destruct(PlaceholderDestroyer *self)
{
    self->functions = NameMapDestroyer_vtable;
}

}
