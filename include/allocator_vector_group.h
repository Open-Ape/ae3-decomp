#ifndef AE3_ALLOCATOR_VECTOR_GROUP_H
#define AE3_ALLOCATOR_VECTOR_GROUP_H

#include "allocator_vector_records.h"

struct MotStreamNode {
    struct Head { unsigned words[8]; } __attribute__((aligned(16)));
    Head head;
    AllocatorRecordVector records;

    MotStreamNode(const MotStreamNode& src) : head(src.head), records(src.records)
    {
        records.reserve(src.records.capacity());
    }
};

typedef std::vector<MotStreamNode, RecordAllocator<MotStreamNode> > AllocatorGroupVector;

#endif
