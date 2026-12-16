#include "common.h"
#include "m2c_macros.h"

typedef struct Self Self;
typedef s32 (*Notify)(void **, void *, s32);
typedef s32 (*Update)(void **, void *);

s32 func_0017D074(void *);
void func_0017D92C(Self *);
s32 func_0018273C(s32);
s128 func_00186FBC(void *, s128 *, s32);
void func_00194814(void *);
void func_00276234(void *, s128 *);

s32 func_00195C40(u8 *self, void *event)
{
    s128 input;
    s128 result;
    s32 *items;
    s32 id;
    s32 i = 0;
    s32 count;
    void **handler;
    void **receiver;
    u8 *part;

    handler = M2C_FIELD(event, void ***, 4);
    M2C_FIELD(*handler, Notify *, 0x1C)(handler, event, M2C_FIELD(event, s32 *, 0));
    receiver = M2C_FIELD(self, void ***, 0x444);
    M2C_FIELD(*receiver, Update *, 0x40)(receiver, self + 0x444);

    input = M2C_FIELD(M2C_FIELD(self, void **, 0x14), s128 *, 0x40);
    result = func_00186FBC(self + 0x350, &input, 1);
    func_00276234(M2C_FIELD(self, void **, 0x14), &result);
    func_00194814(M2C_FIELD(self, void **, 0x14));
    __asm__ volatile("" : : "r"(i)); /* matching device: keep the loop counter live across setup. */
    func_0017D074(self + 0x780);
    func_0017D074(self + 0x7D8);
    do {
        part = self + i * 0xD0;
        ++i;
        func_0017D92C((Self *)(part + 0x510));
    } while (i < 3);

    count = 0;
    if (M2C_FIELD(self, s32 *, 0x8D0)) {
        items = (s32 *)(self + 0x8D4);
        do {
            id = *items++;
            if (id) {
                func_0018273C(id);
            }
            ++count;
        } while (M2C_FIELD(self, s32 *, 0x8D0) && count < 16);
    }
    return 0;
}
