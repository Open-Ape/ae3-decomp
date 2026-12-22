// Copy constructors of the four records that extend RecordBase0051C52C.
// polymorphic_vector_records.h leaves them implicit. They are declared here so that each one is emitted by itself.
#include "allocator_vector_records.h"

// The vtables are supplied by the original object files.
#pragma interface

struct RecordWords0051C52C { unsigned lanes[4]; } __attribute__((aligned(16)));

struct RecordBase0051C52C {
    RecordLanes00510FE0 first, second;
    RecordWords0051C52C third;
    bool flag;
    void* value;
    virtual ~RecordBase0051C52C() {}
};

struct Record0051A980 : RecordBase0051C52C {
    RecordWords0051C52C extra;
    Record0051A980(const Record0051A980& source);
};

struct Record0051AC10 : RecordBase0051C52C {
    RecordWords0051C52C extra;
    Record0051AC10(const Record0051AC10& source);
};

struct Record0051B10C : RecordBase0051C52C {
    RecordWords0051C52C fourth, fifth;
    Record0051B10C(const Record0051B10C& source);
};

struct Record0051B398 : RecordBase0051C52C {
    RecordWords0051C52C fourth, fifth;
    float x, y;
    Record0051B398(const Record0051B398& source);
};

Record0051A980::Record0051A980(const Record0051A980& source) : RecordBase0051C52C(source), extra(source.extra) {}

Record0051AC10::Record0051AC10(const Record0051AC10& source) : RecordBase0051C52C(source), extra(source.extra) {}

Record0051B10C::Record0051B10C(const Record0051B10C& source)
    : RecordBase0051C52C(source), fourth(source.fourth), fifth(source.fifth) {}

Record0051B398::Record0051B398(const Record0051B398& source)
    : RecordBase0051C52C(source), fourth(source.fourth), fifth(source.fifth), x(source.x), y(source.y) {}
