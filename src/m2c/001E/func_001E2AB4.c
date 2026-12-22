#include "common.h"

/* Layout inferred from the stores and the low RGBA word returned by func_003B11D0. */
typedef struct {
    char name[0x20];
    s32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
    f32 unk30;
    f32 unk34;
    f32 unk38;
#ifdef VERSION_SCPS_15096
    u64 color;
#else
    f32 unk3C;
    s32 color;
#endif
    s32 unk44;
    s32 unk48;
    s32 unk4C;
    s16 unk50;
    u8 unk52;
    u8 pad53;
    f32 unk54;
    f32 unk58;
#ifdef VERSION_SCPS_15096
    u64 unk5C;
    u64 unk60;
    u64 unk64;
    u64 unk68;
    u64 unk6C;
#else
    s32 unk5C;
    s32 unk60;
    s32 unk64;
    s32 unk68;
    s32 unk6C;
#endif
    u8 unk70;
    u8 unk71;
    u8 pad72[2];
    s32 unk74;
    s32 unk78;
    s32 unk7C;
    s32 unk80;
    s32 unk84;
    s32 unk88;
} Item;

u8 *func_001EA804(void);
unsigned long func_003B11D0(s32, s32, s32, s32, f32);
char *strcpy(char *, const char *);

#ifdef VERSION_SCPS_15096
void func_001E2AB4(Item *arg)
{
    Item *item = arg;
    f32 one = 1.0f;
    f32 pos = -250.0f;
    f32 zero = 0.0f;
    f32 size = 32.0f;

    item->unk30 = size;
    item->unk38 = zero;
    item->unk20 = 0;
    item->unk24 = pos;
    arg->unk28 = pos;
    item->unk34 = zero;
    item->unk2C = size;
    item->color = func_003B11D0(0x80, 0x80, 0x80, 0x80, one);
    strcpy(item->name, (const char *)func_001EA804());

    item->unk4C = 8;
    item->unk58 = one;
    item->unk54 = one;
    item->unk50 = 3;
    item->unk48 = 0xFF;
    item->unk70 = 0;
    item->unk52 = 1;
    item->unk74 = 0;
    item->unk78 = 2;
    item->unk44 = 0;
    item->unk71 = 1;
    item->unk84 = 0x10;
    item->unk7C = 0;
    item->unk6C = 0xFF;
    item->unk68 = 0xFF;
    item->unk64 = 0xFF;
    item->unk60 = 0xFF;
    item->unk5C = 0xFF;
    item->unk80 = 0;
    item->unk88 = 0;
}
#else
void func_001E2AB4(Item *arg)
{
    Item *item = arg;
    f32 zero = 0.0f;
    f32 one = 1.0f;

    item->unk38 = zero;
    item->unk34 = zero;
    item->unk20 = 0;
    item->unk24 = -250.0f;
    arg->unk28 = -250.0f;
    item->unk30 = 32.0f;
    item->unk2C = 32.0f;
    item->color = func_003B11D0(0x80, 0x80, 0x80, 0x80, one);
    strcpy(item->name, (const char *)func_001EA804());

    item->unk4C = 8;
    item->unk3C = zero;
    item->unk58 = one;
    item->unk54 = one;
    item->unk50 = 3;
    item->unk52 = 1;
    item->unk74 = 0;
    item->unk78 = 2;
    item->unk44 = 0;
    item->unk71 = 1;
    item->unk84 = 0x10;
    item->unk48 = 0xFF;
    item->unk7C = 0;
    item->unk6C = 0xFF;
    item->unk68 = 0xFF;
    item->unk64 = 0xFF;
    item->unk60 = 0xFF;
    item->unk5C = 0xFF;
    item->unk80 = 0;
    item->unk88 = 0;
    item->unk70 = 0;
}
#endif
