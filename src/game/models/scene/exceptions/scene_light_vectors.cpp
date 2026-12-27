/*
 * std::vector::insert for one light, for the vectors of the scene: when the memory is full or the place is not the end. The
 * vectors of the other two kinds of lights are in src/lib/libstdcxx-3.2.
 *
 * This folder has a build.flags without -fno-exceptions: the function cleans up when a constructor fails.
 *
 * matching device: the lights have types of their own here. Their constructor for the last element takes the end of the list,
 * and the copy that is put into the free place is assigned part by part.
 */

#include "record_iterator.h"

/* The tables of virtual functions and the copy functions belong to other files. */
#pragma interface

using namespace record_range;

typedef unsigned int size_t;
typedef int ptrdiff_t;

/* A name, and a vector of four floats. Two types, so that the compiler sees them as different. */
struct NameHalf { unsigned words[4]; } __attribute__((aligned(16)));
struct Vector { unsigned words[4]; } __attribute__((aligned(16)));

struct BeforeEnd {};

/* The classes of game/models/scene.h. */
struct Scene {
    struct Light;
    struct Ambient;
    struct DirLight;
    struct PointLight;
};

struct Scene::Light {
    NameHalf nameLo, nameHi;
    Vector color;
    bool off;
    void *mask;             /* matching device: a pointer instead of a number. */

    Light &operator=(const Light &other) throw();
    /* Copies the element in front of the end. */
    template <class T> Light(const T *end, BeforeEnd)
        : nameLo(end[-1].nameLo), nameHi(end[-1].nameHi), color(end[-1].color), off(end[-1].off), mask(end[-1].mask)
    {
    }
    virtual ~Light() {}
};

struct Scene::Ambient : Scene::Light {
    Ambient(const Ambient *end, BeforeEnd tag) : Light(end, tag) {}
    void assign(const Ambient &other)
    {
        nameLo = other.nameLo;
        nameHi = other.nameHi;
        color = other.color;
        off = other.off;
        mask = other.mask;
    }
};

struct Scene::DirLight : Scene::Light {
    Vector direction;

    DirLight(const DirLight *end, BeforeEnd tag) : Light(end, tag), direction(end[-1].direction) {}
    void assign(const DirLight &other)
    {
        nameLo = other.nameLo;
        nameHi = other.nameHi;
        color = other.color;
        off = other.off;
        mask = other.mask;
        direction = other.direction;
    }
};

struct Scene::PointLight : Scene::Light {
    Vector position;

    PointLight(const PointLight *end, BeforeEnd tag) : Light(end, tag), position(end[-1].position) {}
    void assign(const PointLight &other)
    {
        nameLo = other.nameLo;
        nameHi = other.nameHi;
        color = other.color;
        off = other.off;
        mask = other.mask;
        position = other.position;
    }
};

extern "C" {
void *MemoryManager_allocate(unsigned int bytes, const char *className, const char *function);   /* memory of LMAlloc */
int MemoryManager_free(void *memory);                                                        /* gives it back */
}

namespace {
template <class T> inline T *moveUp(T *first, T *last, T *end)
{
    for (ptrdiff_t count = last - first; count > 0; --count)
        *--end = *--last;
    return end;
}

template <class T> inline Iterator<T> moveUp(Iterator<T> first, Iterator<T> last, Iterator<T> end)
{
    return Iterator<T>(moveUp(first.base(), last.base(), end.base()));
}

template <class T> inline void destroy(T *light) { light->~T(); }

template <class T> inline void destroyElements(Iterator<T> first, Iterator<T> last, NonTrivialCopy)
{
    for (; first != last; ++first)
        destroy(&*first);
}

template <class T> inline void destroy(Iterator<T> first, Iterator<T> last) { destroyElements(first, last, NonTrivialCopy()); }

template <class T> struct LightVector {
    struct {} allocator;    /* takes up one word */
    T *start, *finish, *limit;

    void deallocate(T *memory, size_t)
    {
        if (memory)
            MemoryManager_free(memory);
    }
    size_t size() const { return size_t(finish - start); }
    Iterator<T> begin() { return Iterator<T>(start); }
    Iterator<T> end() { return Iterator<T>(finish); }
};
}

#define INSERT(NAME, COPY, T) \
    extern "C" Iterator<T> COPY(Iterator<T>, Iterator<T>, Iterator<T>, NonTrivialCopy) throw(); \
    extern "C" void NAME(LightVector<T> *self, Iterator<T> place, const T &value) \
    { \
        if (self->finish != self->limit) { \
            new (self->finish) T(self->finish, BeforeEnd()); \
            ++self->finish; \
            T copy = value; \
            moveUp(place, Iterator<T>(self->finish - 2), Iterator<T>(self->finish - 1)); \
            place.base()->assign(copy); \
        } else { \
            const size_t oldCount = self->size(); \
            const size_t count = oldCount != 0 ? 2 * oldCount : 1; \
            Iterator<T> start(static_cast<T *>(MemoryManager_allocate(count * sizeof(T), "LightManager", \
                "static T* LMAlloc<T>::allocate(unsigned int) [with T = " #T "]"))); \
            Iterator<T> finish(start); \
            try { \
                finish = COPY(Iterator<T>(self->start), place, start, NonTrivialCopy()); \
                construct(finish.base(), value); \
                ++finish; \
                finish = COPY(place, Iterator<T>(self->finish), finish, NonTrivialCopy()); \
            } catch (...) { \
                destroy(start, finish); \
                self->deallocate(start.base(), count); \
                throw; \
            } \
            destroy(self->begin(), self->end()); \
            self->deallocate(self->start, self->limit - self->start); \
            self->start = start.base(); \
            self->finish = finish.base(); \
            self->limit = start.base() + count; \
        } \
    }

INSERT(DirLightVector_insertGrow, DirLightVector_copyRange, Scene::DirLight)
INSERT(PointLightVector_insertGrow, PointLightVector_copyRange, Scene::PointLight)
INSERT(AmbientVector_insertGrow, AmbientVector_copyRange, Scene::Ambient)
