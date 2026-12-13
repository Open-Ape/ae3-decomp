#ifndef AE3_ALLOCATOR_VECTOR_GROUP_H
#define AE3_ALLOCATOR_VECTOR_GROUP_H

#include "allocator_vector_records.h"

struct Group005111E8 {
    struct Head { unsigned words[8]; } __attribute__((aligned(16)));
    Head head;
    AllocatorRecordVector records;

    Group005111E8(const Group005111E8& src) : head(src.head), records(src.records)
    {
        records.reserve(src.records.capacity());
    }
};

typedef std::vector<Group005111E8, RecordAllocator<Group005111E8> > AllocatorGroupVector;

#endif
