#include "common.h"

typedef struct { u128 a, b; } Name;
typedef struct { u8 pad[0x4C0]; u128 value; } Table;

extern const char D_00711D68[];
extern const char D_00711D80[];
void Octaword_fromText(Name *, const char *);
void func_00165578(u16 *, const Name *, u128);
void *func_001652F0(u16 *);
void func_00349B50(void *, const char *);

void func_0034823C(Table **self, s32 index)
{
    u16 ref[8];
    Name key;
    u8 * base = (u8 *)*self;
    u32 offset = (u32)index * 0x40;
    base += offset;
    u128 value = ((Table *)base)->value;

    Octaword_fromText(&key, D_00711D68);
    func_00165578(ref, &key, value);
    ((u8 *)func_001652F0(ref))[1] = 1;
    func_00349B50(self, D_00711D80);
}
