#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

/* Slot two returns a record with a byte at offset four. The callback
   at 0x58 takes this subobject and the inverted byte at 0x5C. */
typedef void (*Callback)(void *, s32);
typedef struct Entry Entry;
struct Entry {
    u8 *(**vt)(Entry *, s128);
};

void *_Znwj(u32);
s32 func_0020B468(char *);
s32 EntityHandle_isValid(void *);
QuadwordPair Octaword_fromText(const char *);
void EntityState_construct_base(void *, const QuadwordPair *);
void func_003781D0(void *, void *);
void Timer_set(f32 *, f32);
void Timer_advance(f32 *, f32);
extern u8 VInterpolate_vtable[];
extern s128 D_007158D0;
extern const char D_007158E0[];

void VStop_006B4210_onUpdate(void *self)
{
    QuadwordPair name;
    /* matching device: keep the zero in f20 across the constructor calls. */
    register f32 zero asm("$f20");
    u8 *node;
    void *owner;

    Timer_advance((f32 *)(self + 0x40), 1.0f);
    owner = M2C_FIELD(self, void **, 0x14);
    if (M2C_FIELD(owner, s32 *, 0x640) == 0) {
        if (EntityHandle_isValid(owner + 0x460)) {
            Entry *entry = (Entry *)func_0020B468(M2C_FIELD(self, char **, 0x14) + 0x460);
            u8 value = entry->vt[2](entry, D_007158D0)[4];
            void *current = M2C_FIELD(self, void **, 0x14);
            if (M2C_FIELD(current, u8 *, 0x475) != value) {
                /* matching device: schedule the byte store between the two callback loads. */
                __asm__("sb %1,1141(%2)" : "=m"(M2C_FIELD(current, u8 *, 0x475))
                        : "r"(value), "r"(current));
                Callback call = *M2C_FIELD(current, Callback **, 0x58);
                u32 arg = M2C_FIELD(current, u8 *, 0x5C) == 0;
                /* matching device: delay zero initialization until both operands are ready. */
                __asm__("" : "+r"(arg) : "r"(call) : "$f20");
                zero = 0.0f;
                call(current + 0x58, arg);
                goto create;
            }
        }
    } else if (M2C_FIELD(self, s32 *, 0x44) != M2C_FIELD(owner, s32 *, 0x644)) {
        zero = 0.0f;

create:
        node = _Znwj(0x50);
        name = Octaword_fromText(D_007158E0);
        EntityState_construct_base(node, &name);
        M2C_FIELD(node, u8 **, 0) = VInterpolate_vtable;
        Timer_set((f32 *)(node + 0x44), zero);
        M2C_FIELD(node, f32 *, 0x40) = zero;
        func_003781D0(self, node);
    }
}
