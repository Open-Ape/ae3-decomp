/*
 * The places with water, lava and spikes: how they get into their detector and how a point is looked up.
 * include/game/collision/volume_kinds.h explains the classes.
 */
#include "game/collision/volume_kinds.h"
#include "name_compare.h"

inline void *operator new(unsigned int, void *place) throw() { return place; }

extern "C" {
void *_Znwj(u32);
void _ZdlPv(void *);
void MemoryPool_construct(BlockPool *self, s32 size, s32 count, s32) throw();
void MemoryPool_destruct(BlockPool *self);        /* its destructor */
void *MemoryPool_allocate(BlockPool *self) throw();
void EntityHitList_destruct(FoundShapes *self);      /* its destructor */
void *memmove(void *to, const void *from, u32 size);

/* the list of sources: a vector of the library */
void AttrVolumeSourceList_insert(AttrVolumeSourceList *self, AttrVolumeSource **place, AttrVolumeSource *const *source);
AttrVolumeSource **AttrVolumeSourceList_find(AttrVolumeSource **first, AttrVolumeSource **last,
                                             AttrVolumeSource *const *source, s32);
void AttrVolumeSourceList_free(AttrVolumeSourceList *self);

u8 AttrVolumes_hasChanged(AttrVolumes *self);
void AttrVolumes_rebuild(AttrVolumes *self);
}

/* Memory from a pool: an object is made there. */
inline void *operator new(unsigned int, BlockPool *pool) throw() { return MemoryPool_allocate(pool); }

extern "C" {

void AttrVolumes_addBox(AttrVolumesEntry *self, u128 center, const Matrix *axes, u128 size, s32 kind)
{
    AttrVolumes *volumes = self->volumes;
    f32 top = getY(center) + simd_getY(size) * 0.5f;
    AttrVolume *volume = new (volumes->pool) AttrVolume(kind, top);
    CollisionDetector_addBox(&volumes->detector, SHAPE_ALL, center, axes, size, volume, 0);
    asm("");    /* matching device: keeps the last call from becoming a jump. */
}

/* It always stands upright: axes is not looked at. */
void AttrVolumes_addCylinder(AttrVolumesEntry *self, u128 center, const Matrix *axes, u128 size, s32 kind)
{
    AttrVolumes *volumes = self->volumes;
    f32 top = getY(center) + simd_getY(size);
    Vec up = upAxis();
    u128 half = asBits(__builtin_mips5900_vmul(15, (Vec)size, up, up));
    AttrVolume *volume = new (volumes->pool) AttrVolume(kind, top);
    CollisionDetector_addCylinder(&volumes->detector, SHAPE_ALL, asBits(subtract((Vec)center, (Vec)half)),
                                  asBits(scale((Vec)half, 2.0f)),
                                  getX(size), volume, 0);
    asm("");    /* matching device: as above. */
}

}

s32 StageAttrVolumes::hasChanged()
{
    s32 changed = 0;
    if (!entered)
        changed = layout != 0;
    return changed;
}

/* Enters every place of the stage whose name begins with "vol". */
struct AttrVolumeReader : StageObjectVisitor {
    AttrVolumesEntry *entry;    /* 0x04 */

    AttrVolumeReader(AttrVolumesEntry *to) : entry(to) {}
    virtual void visit(const StageObject *object);
    virtual ~AttrVolumeReader() {}
};

void StageAttrVolumes::addTo(AttrVolumesEntry *entry)
{
    if (layout) {
        AttrVolumeReader reader(entry);
        PlaceholderTable_visit(layout, &reader);
        entered = true;
    }
}

/* The empty object of the library that gives a list its memory. */
struct Allocator {
    Allocator() {}
    Allocator(const Allocator &) {}
    ~Allocator() {}
};

/* A pool for the records, made 16 at a time. */
struct VolumePool : BlockPool {
    VolumePool() { MemoryPool_construct(this, sizeof(AttrVolume), 16, 0); }
};

static inline void takeAllocator(const Allocator & = Allocator()) {}

inline AttrVolumes::AttrVolumes() : detector(48)
{
    takeAllocator();
    sources.first = 0;
    sources.last = 0;
    sources.limit = 0;
    changed = false;
    pool = new VolumePool;
}

extern "C" {

void attrVolumes_create()
{
    attrVolumes = new AttrVolumes;
}

void attrVolumes_destroy()
{
    AttrVolumes *volumes = attrVolumes;
    if (volumes) {
        BlockPool *pool = volumes->pool;
        if (pool) {
            MemoryPool_destruct(pool);
            _ZdlPv(pool);
        }
        AttrVolumeSourceList_free(&volumes->sources);
        CollisionDetector_destruct(&volumes->detector);
        _ZdlPv(volumes);
    }
    attrVolumes = 0;
}

/* The stage adds its own when it is loaded, each AttrVolSwitchEntity adds one. */
void attrVolumes_addSource(AttrVolumeSource *source)
{
    AttrVolumeSource *added = source;
    AttrVolumes *volumes = attrVolumes;
    AttrVolumeSource **end = volumes->sources.last;
    if (end != volumes->sources.limit) {
        if (end)
            *end = source;
        volumes->sources.last = end + 1;
    } else {
        AttrVolumeSourceList_insert(&volumes->sources, end, &added);
    }
    volumes->changed = true;
}

/* It has to be in the list. Its volumes stay until the detector is made again. */
void attrVolumes_removeSource(AttrVolumeSource *source)
{
    AttrVolumeSource *removed = source;
    AttrVolumes *volumes = attrVolumes;
    AttrVolumeSource **place = AttrVolumeSourceList_find(volumes->sources.first, volumes->sources.last, &removed, 0);
    AttrVolumeSource **next = place + 1;
    AttrVolumeSource **last = volumes->sources.last;
    if (next != last)
        memmove(place, next, (u8 *)last - (u8 *)next);
    volumes->sources.last--;
}

void attrVolumes_update()
{
    if (!AttrVolumes_hasChanged(attrVolumes))
        return;
    AttrVolumes_rebuild(attrVolumes);
}

const AttrVolume *attrVolumes_find(u128 point)
{
    FoundShapes found;
    found.entries = 0;
    found.count = 0;
    s32 inside = CollisionDetector_findAtPoint(&attrVolumes->detector, point, SHAPE_ALL, 0, 0, &found);
    FoundShapes *list = &found;
    const AttrVolume *volume = inside ? (AttrVolume *)found.entries->object : 0;
    /* matching device: the address stays in its register while the result is chosen. */
    asm("" : "+r"(list) : "r"(volume));
    EntityHitList_destruct(list);
    return volume;
}

void attrVolumes_draw()
{
    CollisionDetector_draw(&attrVolumes->detector, 0);
}

}

/* ====== Inline functions of the file ====== */

struct AttrVolumeSourceIterator {
    AttrVolumeSource **current;

    explicit AttrVolumeSourceIterator(AttrVolumeSource **const &p) : current(p) {}
    void operator++() { ++current; }
    AttrVolumeSource *operator*() const { return *current; }
    AttrVolumeSource **const &base() const { return current; }
    bool operator!=(AttrVolumeSource **const &other) const { return base() != other; }
};

extern "C" {

u8 AttrVolumes_hasChanged(AttrVolumes *self)
{
    if (self->changed)
        return true;
    AttrVolumeSource **it = self->sources.first;
    for (;;) {
        if (it == self->sources.last)
            return false;
        AttrVolumeSource *source = *it++;
        if ((u8)source->hasChanged())
            return true;
    }
}

/* Everything anew: all sources enter their volumes again. */
void AttrVolumes_rebuild(AttrVolumes *self)
{
    CollisionDetector_clear(&self->detector);
    BlockPool *old = self->pool;
    if (old) {
        MemoryPool_destruct(old);
        _ZdlPv(old);
    }
    self->pool = new VolumePool;
    AttrVolumeSourceIterator it(self->sources.first);
    AttrVolumesEntry entry = { self };
    for (; it != self->sources.last; ++it)
        (*it)->addTo(&entry);
    CollisionDetector_build(&self->detector);
    self->changed = false;
}

}

/* matching device: compares the bytes with zero; twice, that gives ones where the byte is not zero. */
static inline u128 bytesOfZero(u128 v)
{
    u128 result;
    asm("pceqb %0,%1,$0" : "=r"(result) : "r"(v));
    return result;
}

/* sameName in the register t7. */
static inline s32 sameText(u128 a, u128 b)
{
    register s32 same asm("t7");
    asm("pceqw %0,%1,%2\n\tppach %0,$0,%0\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(same) : "r"(a), "r"(b));
    return same;
}

s32 AttrVolumeReader_getKind(AttrVolumeReader *self, const StageObject *object);

/* A turn as a matrix. */
static inline Matrix axesOf(u128 rotation)
{
    Matrix m;
    return Matrix(*Matrix_fromQuaternion(&m, rotation));
}

void AttrVolumeReader::visit(const StageObject *object)
{
    static const ShortName text = {"vol"};
    /* matching device: the text and the name have fixed registers. */
    register u128 begin asm("t7") = text;
    register u128 name asm("t5") = object->name.lo;
    u128 mask = bytesOfZero(bytesOfZero(begin));
    asm("" : "+r"(name));
    if (sameText((u128)__builtin_mips5900_pand((VecPairs)name, (VecPairs)mask), begin)) {
        Matrix axes = axesOf(object->rotation);
        if (object->shape == STAGE_OBJECT_BOX) {
            u128 size = object->size;
            u128 center = object->center;
            AttrVolumes_addBox(entry, center, &axes, size, AttrVolumeReader_getKind(this, object));
        } else if (object->shape == STAGE_OBJECT_CYLINDER) {
            u128 size = object->size;
            u128 center = object->center;
            AttrVolumes_addCylinder(entry, center, &axes, size, AttrVolumeReader_getKind(this, object));
        }
    }
}

extern "C" {

void free(void *memory);

void AttrVolumeSourceList_free(AttrVolumeSourceList *self)
{
    AttrVolumeSource **first = self->first;
    if (self->limit - first != 0)
        free(first);
}

}

static inline bool isSameName(const simd::Octaword &a, const simd::Octaword &b)
{
    return sameName(a.lo, b.lo) && sameName(a.hi, b.hi);
}

struct LongName {
    char text[32];
    operator const simd::Octaword &() const { return *(const simd::Octaword *)text; }
} __attribute__((aligned(16)));

/* The first value of the place is the name of the kind. Without one, or with an unknown one, it is water. */
s32 AttrVolumeReader_getKind(AttrVolumeReader *, const StageObject *object)
{
    static const LongName fall = {"fall"}, water = {"water"}, hotWater = {"hotwater"}, iceWater = {"icewater"}, lava = {"lava"},
                          spike = {"spike"};
    if (!object->valueCount)
        return VOLUME_WATER;

    const simd::Octaword *kind = object->values;
    simd::Octaword name0 = fall;
    if (isSameName(*kind, name0))
        return VOLUME_FALL;
    simd::Octaword name1 = water;
    if (isSameName(*kind, name1))
        return VOLUME_WATER;
    simd::Octaword name2 = hotWater;
    if (isSameName(*kind, name2))
        return VOLUME_HOT_WATER;
    simd::Octaword name3 = iceWater;
    if (isSameName(*kind, name3))
        return VOLUME_ICE_WATER;
    simd::Octaword name4 = lava;
    if (isSameName(*kind, name4))
        return VOLUME_LAVA;
    simd::Octaword name5 = spike;
    return isSameName(*kind, name5) ? VOLUME_SPIKE : VOLUME_WATER;
}
