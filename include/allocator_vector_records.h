#ifndef AE3_ALLOCATOR_VECTOR_RECORDS_H
#define AE3_ALLOCATOR_VECTOR_RECORDS_H

#include <vector>

struct RecordLanes00510FE0 { unsigned lanes[4]; } __attribute__((aligned(16)));
struct Record005109E0 { unsigned first, second; };
struct Record0051A594 { RecordLanes00510FE0 lanes[8]; };

typedef unsigned RecordQuadword00510FE0 __attribute__((mode(TI)));

struct Record00510FE0 {
    RecordLanes00510FE0 first;
    RecordQuadword00510FE0 second;
    RecordLanes00510FE0 third;
    float weight;
    bool flag;

    Record00510FE0(const Record00510FE0& src)
        : first(src.first), second(src.second), third(src.third), weight(src.weight), flag(src.flag) {}
};

extern "C" char D_006EC600[], D_006EC5B0[];
extern "C" void* func_0036EDAC(std::size_t, const void*, const void*);
extern "C" void func_0036EDE8(void*);

template<class T>
struct RecordAllocator {
    template<class U> struct rebind { typedef RecordAllocator<U> other; };

    static T* allocate(std::size_t count);
    static void deallocate(T* records, std::size_t) { func_0036EDE8(records); }
};

template<class T>
inline T* allocateRecordStorage(std::size_t count, const void* descriptor)
{
    return static_cast<T*>(func_0036EDAC(count * sizeof(T), D_006EC600, descriptor));
}

typedef std::vector<Record00510FE0, RecordAllocator<Record00510FE0> > AllocatorRecordVector;

#endif
