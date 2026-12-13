#ifndef AE3_RECORD_VECTOR_OWNERS_H
#define AE3_RECORD_VECTOR_OWNERS_H

#include "record_vector_groups.h"
#include "polymorphic_vector_records.h"
#include "matrix_pair_record.h"

typedef std::vector<Record0051A980, RecordAllocator<Record0051A980> > Vector0051A980;
typedef std::vector<Record0051AC10, RecordAllocator<Record0051AC10> > Vector0051AC10;
typedef std::vector<Record0051B10C, RecordAllocator<Record0051B10C> > Vector0051B10C;
typedef std::vector<Record0051AEA0, RecordAllocator<Record0051AEA0> > Vector0051AEA0;
typedef std::vector<Record0051B398, RecordAllocator<Record0051B398> > Vector0051B398;
typedef std::vector<Record0051A594, RecordAllocator<Record0051A594> > Vector0051A594;

namespace std {
template<> void Vector0051A594::_M_insert_aux(iterator, const Record0051A594&);
template<> void Vector0051A980::reserve(size_type);
template<> void Vector0051AC10::reserve(size_type);
template<> void Vector0051B10C::reserve(size_type);
template<> void Vector0051AEA0::reserve(size_type);
template<> void Vector0051B398::reserve(size_type);
}

typedef unsigned TreeQuad __attribute__((mode(TI)));
struct RecordTree0051CA54 {
    TreeQuad center;
    TreeQuad extent;
    std::vector<Record0051A594*> entries;
    bool hasChildren;
    RecordTree0051CA54* children[8];

    RecordTree0051CA54();
    ~RecordTree0051CA54();
};

struct RecordVectors0051CAD4 {
    Vector0051A980 records0051A980;
    Vector0051AC10 records0051AC10;
    Vector0051B10C records0051B10C;
    Vector0051AEA0 records0051AEA0;
    Vector0051B398 records0051B398;
    Vector0051A594 records0051A594;
    RecordTree0051CA54* tree;
    RecordVectors0051CAD4();
    ~RecordVectors0051CAD4() { delete tree; }
};

struct Record002678C4 {
    ~Record002678C4();
};

typedef std::vector<Record002678C4*> RecordPointers;
namespace std {
template<> void RecordPointers::reserve(size_type);
}

struct RecordCollections0051C784 {
    RecordPointers first;
    RecordPointers second;

    RecordCollections0051C784()
    {
        first.reserve(128);
        second.reserve(8);
    }
};

struct RecordSub0026C944 {
    void* field0;
    RecordSub0026C944();
    ~RecordSub0026C944();
};

struct RecordSub00279118 {
    void* field0;
    RecordSub00279118();
    ~RecordSub00279118();
};

struct RecordOwner0027F67C;
struct Member0051B638;
struct RecordSub0027EE78 {
    RecordOwner0027F67C* owner;
    std::vector<Member0051B638*> records;

    RecordSub0027EE78(RecordOwner0027F67C* owner) : owner(owner) {}
    ~RecordSub0027EE78();
};

struct PolymorphicRecordMember {
    virtual ~PolymorphicRecordMember();
};

namespace std {
template<> _Vector_base<Record002678C4*, allocator<Record002678C4*> >::~_Vector_base();
template<> _Vector_base<Record0051B7FC, allocator<Record0051B7FC> >::~_Vector_base();
template<> void __destroy_aux(Record0051B7FC*, Record0051B7FC*, __false_type);
}
typedef std::vector<Record0051B7FC> LargeRecords;
struct RecordOwner0027F67C {
    TreeQuad name[2];
    unsigned field20;
    RecordCollections0051C784* pointers;
    RecordVectors0051CAD4* collection;
    RecordSub0026C944* member2c;
    RecordSub00279118* member30;
    LargeRecords* records;
    unsigned field38;
    unsigned field3c;
    unsigned long long field40;
    PolymorphicRecordMember* member48;
    unsigned* member4c;
    RecordSub0027EE78* member50;
    unsigned field54;
    long long field58;
    unsigned char color[4];
    bool enabled;
};

#endif
