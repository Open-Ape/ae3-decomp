#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
void Entity_construct_base(void *, const char *, s32, const s128 *, s32);
void IReviveEntity_construct(char *, int);

extern u8 ReviveEntity_vtable[];
extern const char D_0071BD60[];

void *ReviveEntity_create(const s128 *src)
{
    volatile u8 reserved[16]; /* matching device: preserve the 16-byte stack slot. */
    u8 *object = _Znwj(0xB0);
    char *link;

    Entity_construct_base(object, D_0071BD60, 0xB0, src + 2, 5);
    M2C_FIELD(object, s32 *, 0xA4) = 0;
    M2C_FIELD(object, s128 *, 0x60) = src[0];
    M2C_FIELD(object, s32 *, 0xA8) = 0;
    M2C_FIELD(object, s32 *, 0xAC) = 0;
    M2C_FIELD(object, void **, 0) = ReviveEntity_vtable;
    M2C_FIELD(object, s128 *, 0x70) = src[1];
    M2C_FIELD(object, s128 *, 0x80) = src[2];
    M2C_FIELD(object, s128 *, 0x90) = src[3];

    link = _Znwj(4);
    IReviveEntity_construct(link, (int)object);
    M2C_FIELD(object, char **, 0xA0) = link;
    return object;
}
