#ifndef AE3_POLYMORPHIC_VECTOR_RECORDS_H
#define AE3_POLYMORPHIC_VECTOR_RECORDS_H

// These vtables are supplied by the original object files.
#pragma interface
#include "allocator_vector_records.h"

struct RecordWords0051C52C { unsigned lanes[4]; } __attribute__((aligned(16)));

struct RecordBase0051C52C {
    RecordLanes00510FE0 first, second;
    RecordWords0051C52C third;
    bool flag;
    void* value;
    virtual ~RecordBase0051C52C() {}
};

struct Record0051A980 : RecordBase0051C52C { RecordWords0051C52C extra; };
struct Record0051AC10 : RecordBase0051C52C { RecordWords0051C52C extra; };
struct Record0051AEA0 : RecordBase0051C52C {};
struct Record0051B10C : RecordBase0051C52C { RecordWords0051C52C fourth, fifth; };
struct Record0051B398 : RecordBase0051C52C {
    RecordWords0051C52C fourth, fifth;
    float x, y;
};

#endif
