#include "common.h"
typedef struct { s128 lo, hi; } Name;

typedef struct {
    u8 pad[0x20];
    Name third, key;
    u8 pad60[0x30];
    u8 enabled;
    u8 pad91[0xF];
    Name first, second;
    u8 padE0[0x90];
    Name copy;
} Request;

void func_004E16AC(Request *);
void *GeneratorEntity_create(Request *);
extern Name D_00708CB0;

void func_00318148(const Name *a, const Name *b, const Name *c)
{
    Request r;
    func_004E16AC(&r);
    r.copy = D_00708CB0;
    r.key = D_00708CB0;
    r.first = *a;
    r.second = *b;
    r.third = *c;
    r.enabled = 1;
    GeneratorEntity_create(&r);
}
