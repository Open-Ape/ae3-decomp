/*
 * The lists of the scene: what the compiler made of std::vector and std::list for the classes of scene.cpp, and small functions of
 * the elements. The larger functions of the vectors of lights are in src/lib/libstdcxx-3.2.
 *
 * Vectors of lights take their memory from the allocator LMAlloc, which writes the names of the class and the function into
 * each block.
 */

#include "game/models/scene_math.h"
#include "game/models/scene_model.h"

inline void *operator new(unsigned int, void *place) throw() { return place; }

typedef Model *ModelPointer;
typedef void *Pointer;
typedef SceneVector<void *> PointerVector;      /* the same code serves pointers to all kinds of things */
typedef SceneVector<SubScreen>::Place SubScreenPlace;

extern "C" {
void *malloc(u32 bytes);
void free(void *memory);
void *memmove(void *to, const void *from, u32 bytes);
void *malloc_alloc_oom_malloc(u32 bytes);                     /* what to do if there is no memory */
void MemoryManager_free(void *memory);                   /* gives back memory of LMAlloc */
}

/* --- Vectors of pointers --- */

/* std::vector::erase */
extern "C" ModelPlace ModelPointers_erase(SceneVector<Model *> *self, ModelPlace place)
{
    ModelPointer *next = place.place + 1;
    ModelPointer *end = self->finish;
    if (next != end)
        memmove(place.place, next, (u8 *)end - (u8 *)next);
    --self->finish;
    return place;
}

/* The constructor, for vectors of all kinds. */
#define CONSTRUCT(NAME, TYPE) \
    extern "C" void NAME(SceneVector<TYPE> *self) \
    { \
        self->start = 0; \
        self->finish = 0; \
        self->limit = 0; \
    }

CONSTRUCT(ModelPointers_construct, Model *)
CONSTRUCT(ModelPointers_construct_base, Model *)
CONSTRUCT(ModelAnimationPointers_construct, ModelAnimation *)
CONSTRUCT(SubScreenVector_construct, SubScreen)

/* The allocator has nothing to clean up. */
extern "C" void ModelPointers_destructAllocator(void *)
{
}

extern "C" void ModelPointers_destruct_base(SceneVector<Model *> *self)
{
    ModelPointer *start = self->start;
    if (self->limit - start != 0)
        free(start);
}

extern "C" void ModelPointers_destruct(SceneVector<Model *> *self)
{
    ModelPointers_destruct_base(self);
    /* matching device: keeps the last call from becoming a jump. */
    asm("");
}

extern "C" void LightRegionPointers_deallocate(LightRegion **memory, u32 count)
{
    if (count != 0)
        free(memory);
}

extern "C" void ModelAnimationPointers_deallocate(ModelAnimation **memory, u32 count)
{
    if (count != 0)
        free(memory);
}

/* The rest of the class is in src/game/models/scene.cpp. */
struct ModelAnimation {
    virtual ~ModelAnimation();
};

/* std::for_each with a function that deletes what a pointer points to. */
struct DeleteAnimation {
    void operator()(ModelAnimation *animation) const { delete animation; }
};

extern "C" DeleteAnimation ModelAnimation_deleteAll(VectorPlace<ModelAnimation *> first, VectorPlace<ModelAnimation *> last,
                                                    DeleteAnimation function)
{
    for (; first != last; ++first)
        function(*first);
    return function;
}

/* std::swap for the ends of the memory of two vectors. */
extern "C" void swapPointers(void **a, void **b)
{
    void *old = *a;
    *a = *b;
    *b = old;
}

/* Parts of the function that adds an element. */
template <class T> inline T *moveUp(const T *first, const T *last, T *end)
{
    const s32 count = last - first;
    memmove(end - count, first, sizeof(T) * count);
    return end - count;
}

template <class T> inline VectorPlace<T> moveUp(VectorPlace<T> first, VectorPlace<T> last, VectorPlace<T> end)
{
    return VectorPlace<T>(moveUp(first.base(), last.base(), end.base()));
}

template <class T> inline T *copyTo(const T *first, const T *last, T *to)
{
    memmove(to, first, sizeof(T) * (last - first));
    return to + (last - first);
}

template <class T> inline VectorPlace<T> copyTo(VectorPlace<T> first, VectorPlace<T> last, VectorPlace<T> to)
{
    return VectorPlace<T>(copyTo(first.base(), last.base(), to.base()));
}

static inline void *allocateBytes(u32 bytes)
{
    void *memory = malloc(bytes);
    if (memory == 0)
        memory = malloc_alloc_oom_malloc(bytes);
    return memory;
}

template <class T> inline T *allocate(u32 count) { return count == 0 ? 0 : (T *)allocateBytes(count * sizeof(T)); }

template <class T> inline void giveBack(T *memory, u32 count)
{
    if (count != 0)
        free(memory);
}

/* std::vector::insert for one element, when it is not at the end or the memory is full. */
#define INSERT(NAME) \
    extern "C" void NAME(PointerVector *self, PointerVector::Place place, void *const &value) \
    { \
        if (self->finish != self->limit) { \
            new (self->finish) Pointer(*(self->finish - 1)); \
            ++self->finish; \
            Pointer copy = value; \
            moveUp(place, PointerVector::Place(self->finish - 2), PointerVector::Place(self->finish - 1)); \
            *place.base() = copy; \
        } else { \
            const u32 oldCount = u32(self->finish - self->start); \
            const u32 count = oldCount != 0 ? 2 * oldCount : 1; \
            PointerVector::Place start(allocate<Pointer>(count)); \
            PointerVector::Place finish(start); \
            finish = copyTo(PointerVector::Place(self->start), place, start); \
            new (finish.base()) Pointer(value); \
            ++finish; \
            finish = copyTo(place, PointerVector::Place(self->finish), finish); \
            giveBack(self->start, self->limit - self->start); \
            self->start = start.base(); \
            self->finish = finish.base(); \
            self->limit = start.base() + count; \
        } \
    }

INSERT(LightRegionPointers_insertGrow)
INSERT(ModelAnimationPointers_insertGrow)

/* std::vector::push_back */
extern "C" void LightRegionPointers_pushBack(PointerVector *self, void *const &region)
{
    if (self->finish != self->limit) {
        new (self->finish) Pointer(region);
        ++self->finish;
    } else {
        LightRegionPointers_insertGrow(self, self->end(), region);
    }
}

/* The model with this name, or else the background. */
extern "C" Model *SceneModels_find(Scene::Models *self, const Name &name)
{
    for (ModelPlace place = self->models.begin(); place != self->models.end(); ++place) {
        if ((*place)->name == name)
            return *place;
    }
    for (ModelPlace place = self->backgrounds.begin(); place != self->backgrounds.end(); ++place) {
        if ((*place)->name == name)
            return *place;
    }
    return 0;
}

/* --- Light sets --- */

/* No light, and room for four of each kind. */
extern "C" void LightSet_construct(LightSet *self)
{
    s128 pair = m2c_ee_ppacw_bits(0.0f, 0.0f);
    s128 zero = m2c_ee_ppacw(pair, pair);
    self->mask = -1;
    self->ambient = u128(zero);
    self->unknown_20 = u128(zero);
    self->directionalCount = 0;
    self->directionalLimit = LIGHTS_ON_MODEL;
    self->pointCount = 0;
    self->pointLimit = LIGHTS_ON_MODEL;
    self->hemisphereCount = 0;
    self->hemisphereLimit = LIGHTS_ON_MODEL;
    self->spotCount = 0;
    self->spotLimit = LIGHTS_ON_MODEL;
}

/* --- Small screens --- */

struct SceneCameraMatrices {
    u8 unknown_00[0xE0];
    Matrix toView;                  /* 0xE0 */
    u8 unknown_120[0x1C0];
    Matrix toSides;                 /* 0x2E0 */

    Matrix getToSides() const { return toSides; }
    Matrix getToView() const { return toView; }
};

struct SceneCamera {
    void *unknown_00;
    SceneCameraMatrices *view;      /* 0x04 */
    s32 unknown_08[2];

    SceneCamera();
    ~SceneCamera();
};

/* Asks the source whether the screen is on, and if so takes the matrices of its camera. Once in each frame: Scene_drawSubScreens
 * marks it as old again. */
extern "C" void SubScreen_refresh(SubScreen *self)
{
    if (self->isFresh)
        return;
    self->isOn = self->source->isOn();
    if (self->isOn) {
        SceneCamera camera;
        self->source->getCamera(&camera);
        self->toSides = camera.view->getToSides();
        self->toView = camera.view->getToView();
    }
    self->isFresh = true;
}

/* The copy constructor. */
extern "C" void SubScreen_copy_construct(SubScreen *self, const SubScreen *other)
{
    self->toSides.row[0] = other->toSides.row[0];
    self->toSides.row[1] = other->toSides.row[1];
    self->source = other->source;
    self->isFresh = other->isFresh;
    self->toSides.row[2] = other->toSides.row[2];
    self->isOn = other->isOn;
    self->toSides.row[3] = other->toSides.row[3];
    self->toView.row[0] = other->toView.row[0];
    self->toView.row[1] = other->toView.row[1];
    self->toView.row[2] = other->toView.row[2];
    self->toView.row[3] = other->toView.row[3];
}

/* std::copy */
extern "C" SubScreen *SubScreen_moveArray(SubScreen *first, SubScreen *last, SubScreen *to, s32)
{
    /* matching device: the elements are copied as plain words. */
    struct Words { u64 words[18] __attribute__((aligned(16))); };
    for (s32 count = last - first; count > 0; ++first, ++to, --count)
        *(Words *)to = *(const Words *)first;
    return to;
}

/* std::vector::erase */
extern "C" SubScreen *SubScreenVector_erase(SceneVector<SubScreen> *self, SubScreen *place)
{
    if (place + 1 != self->finish)
        SubScreen_moveArray(place + 1, self->finish, place, 0);
    --self->finish;
    return place;
}

extern "C" void SubScreenVector_destruct_base(SceneVector<SubScreen> *self)
{
    SubScreen *start = self->start;
    if (self->limit - start != 0)
        free(start);
}

/* Small screens have nothing to clean up; the loop stayed. */
extern "C" void SubScreenVector_destroyRange(SubScreen *first, SubScreen *last)
{
    while (first != last)
        ++first;
}

/* --- Vectors of lights --- */

extern "C" void DirLightVector_destruct_base(LightVector<Scene::DirLight> *self)
{
    if (self->start)
        MemoryManager_free(self->start);
}

extern "C" void DirLightVector_destroyRange(Scene::DirLight *first, Scene::DirLight *last)
{
    while (first != last) {
        Scene::DirLight *light = first;
        ++first;
        light->~DirLight();
    }
}

extern "C" void LightRegionVector_destruct(LightVector<LightRegion> *self)
{
    LightRegion *start = self->start;
    LightRegion *end = self->finish;
    for (LightRegion *region = start; region != end; ++region) {
    }
    if (start) {
        MemoryManager_free(start);
        /* matching device: keeps the last call from becoming a jump. */
        asm("");
    }
}

/* The base class of the vectors; its destructor has nothing left to do. */
template <class T> struct LightVectorBase : LightVector<T> {
    ~LightVectorBase() {}
};

template <class T> inline void destroyAll(LightVector<T> *self)
{
    T *end = self->finish;
    for (T *light = self->start; light != end; ++light)
        light->~T();
}

/* std::vector::~vector */
#define DESTRUCT(NAME, TYPE) \
    extern "C" void NAME(LightVectorBase<TYPE> *self) \
    { \
        destroyAll<TYPE>(self); \
        if (self->start) \
            MemoryManager_free(self->start); \
        self->~LightVectorBase(); \
    }

DESTRUCT(PointLightVector_destruct, Scene::PointLight)
DESTRUCT(HemiSphLightVector_destruct, Scene::HemiSphLight)
DESTRUCT(AmbientVector_destruct, Scene::Ambient)
DESTRUCT(SpotLightVector_destruct, Scene::SpotLight)

/* std::uninitialized_copy, and the memory for it with what LMAlloc writes into it. */
#define COPY(NAME, ALLOCATE, TYPE) \
    extern "C" TYPE *NAME(const TYPE *first, const TYPE *last, TYPE *to, s32) \
    { \
        for (; first != last; ++first, ++to) \
            new (to) TYPE(*first); \
        return to; \
    } \
    extern "C" TYPE *ALLOCATE(LightVector<TYPE> *, u32 count, const TYPE *first, const TYPE *last) \
    { \
        TYPE *memory = (TYPE *)MemoryManager_allocate(count * sizeof(TYPE), "LightManager", \
                                             "static T* LMAlloc<T>::allocate(unsigned int) [with T = " #TYPE "]"); \
        NAME(first, last, memory, 0); \
        return memory; \
    }

COPY(DirLight_copyArray, DirLightVector_allocateCopy, Scene::DirLight)
COPY(PointLight_copyArray, PointLightVector_allocateCopy, Scene::PointLight)
COPY(HemiSphLight_copyArray, HemiSphLightVector_allocateCopy, Scene::HemiSphLight)
COPY(SpotLight_copyArray, SpotLightVector_allocateCopy, Scene::SpotLight)

/* std::vector::reserve: moves the lights to larger memory. */
#define RESERVE(NAME, ALLOCATE, TYPE) \
    extern "C" void NAME(LightVector<TYPE> *self, u32 count) \
    { \
        if ((u32)(self->limit - self->start) < count) { \
            u32 size = self->finish - self->start; \
            TYPE *memory = ALLOCATE(self, count, self->start, self->finish); \
            destroyAll<TYPE>(self); \
            if (self->start) \
                MemoryManager_free(self->start); \
            self->start = memory; \
            self->finish = memory + size; \
            self->limit = memory + count; \
        } \
    }

extern "C" void Ambient_copyArray(const Scene::Ambient *first, const Scene::Ambient *last, Scene::Ambient *to, s32);

extern "C" Scene::Ambient *AmbientVector_allocateCopy(LightVector<Scene::Ambient> *, u32 count, const Scene::Ambient *first,
                                                      const Scene::Ambient *last)
{
    Scene::Ambient *memory = (Scene::Ambient *)MemoryManager_allocate(count * sizeof(Scene::Ambient), "LightManager",
                                                             "static T* LMAlloc<T>::allocate(unsigned int) [with T = Scene::Ambient]");
    Ambient_copyArray(first, last, memory, 0);
    return memory;
}

RESERVE(PointLightVector_reserve, PointLightVector_allocateCopy, Scene::PointLight)
RESERVE(HemiSphLightVector_reserve, HemiSphLightVector_allocateCopy, Scene::HemiSphLight)
RESERVE(AmbientVector_reserve, AmbientVector_allocateCopy, Scene::Ambient)
RESERVE(SpotLightVector_reserve, SpotLightVector_allocateCopy, Scene::SpotLight)

/* --- The list of scenes --- */

extern "C" void Scene_destruct(Scene *self);

/* A place in the list: the iterator of std::list. */
struct ScenePlace {
    SceneManager::Link *node;

    ScenePlace(SceneManager::Link *node) : node(node) {}
    ScenePlace(const ScenePlace &other) : node(other.node) {}
    Scene *&operator*() const { return ((SceneManager::Node *)node)->scene; }
    bool operator!=(const ScenePlace &other) const { return node != other.node; }
    ScenePlace operator++(int) { ScenePlace old = *this; node = node->next; return old; }
};

extern "C" void SceneList_construct(SceneManager::List *self, void *)
{
    SceneManager::Node *end = (SceneManager::Node *)allocateBytes(sizeof(SceneManager::Node));
    self->end = end;
    end->next = end;
    end->previous = end;
}

extern "C" Scene *SceneList_find(SceneManager::List *self, const Name &name)
{
    for (ScenePlace place = self->end->next; place != ScenePlace(self->end); place++) {
        if ((*place)->name == name)
            return *place;
    }
    return 0;
}

/* std::list::erase: gives back the place after the removed one. */
extern "C" ScenePlace SceneList_erase(SceneManager::List *, ScenePlace place)
{
    SceneManager::Link *node = place.node;
    SceneManager::Link *next = node->next;
    SceneManager::Link *previous = node->previous;
    previous->next = next;
    next->previous = previous;
    free(node);
    return ScenePlace(next);
}

/* Deletes the first scene with this name. */
extern "C" void SceneList_remove(SceneManager::List *self, const Name &name)
{
    for (ScenePlace place = self->end->next; place != ScenePlace(self->end); place++) {
        if ((*place)->name == name) {
            Scene *scene = *place;
            Scene_destruct(scene);
            operator delete(scene);
            SceneList_erase(self, place);
            return;
        }
    }
}
