#pragma interface
#include "common.h"

extern "C" void func_002801EC(void *, void *) throw();
extern "C" void func_001793B4(void *) throw();
extern "C" void func_0018AA4C(void *) throw();
extern "C" void func_0018AC68(void *) throw();
extern "C" void func_0018B238(void *) throw();
extern "C" void func_0018A634() throw();
extern "C" void *func_004A7418() throw();
extern "C" void func_004A91C4(void *, void *) throw();
extern "C" void func_004A91BC(void *) throw();

struct B_00275BC4 {
    unsigned char raw[0x18];
    void *p18;
    ~B_00275BC4() throw();
};

struct C_006A6A68 {
    virtual ~C_006A6A68() throw();
    unsigned char raw[0xC];
};

struct M58_004B2934 {
    unsigned char raw[0x78];
    ~M58_004B2934() throw() { func_004A91BC(this); }
};

struct Blob_004B2934 {
    s32 raw[4];
};

struct Entity {
    virtual ~Entity() {}
};

struct EnemyEntity : Entity {
    virtual ~EnemyEntity() { func_004A91C4(func_004A7418(), this); }
    unsigned char reserved_4[0x54];
    M58_004B2934 m58;
};

struct EnemyEntity_default : EnemyEntity {
    virtual ~EnemyEntity_default();
    C_006A6A68 mD0;
    Blob_004B2934 *blobE0;
    B_00275BC4 *modelE4;
    void *pE8;
    void *pEC;
    unsigned char padF0[0x20];
    void *p110;
    unsigned char pad114[0x110];
    char *buf224;
    s32 pad228;
    void *p22C;
    unsigned char pad230[0x770];
    bool ownsBlob;
};

EnemyEntity_default::~EnemyEntity_default() {
    delete[] buf224;
    if (ownsBlob) {
        delete blobE0;
    }
    if (p22C != 0) {
        func_002801EC(modelE4->p18, p22C);
    }
    func_001793B4(&mD0);
    delete modelE4;
    func_0018AA4C(pE8);
    func_0018AC68(pEC);
    if (p110 != 0) {
        func_0018B238(p110);
    }
    func_0018A634();
}
