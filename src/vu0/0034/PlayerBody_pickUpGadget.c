/* matching device: -mvu0-use-vf1-vf31 enables the vector addition. */
#include "common.h"
#include "m2c_ee_packed.h"
#include "m2c_macros.h"

typedef float Float4 __attribute__((vector_size(16)));

void *effects_playScaled(void *, s128 *, s128, s128);
s32 *getStageValues(void);
s32 Costume_getAssignedGadget(s32, s32);
s32 Costume_getCurrentButton(void *);
void Costume_selectGadget(void *, u32);
s128 LostGadget_getPosition(void *);
void ModelHolder_setShown(void *, s32);
s32 droppedGadget_getGadget(s32);
void PlayerEffects_playSound(void *, const char *);
s32 player_getCostume(void);
void Octaword_fromText(s128 *, const char *);
void Variables_setText(s32 *, s128 *, void *);
extern const char D_00711510[], D_00711528[];

s32 PlayerBody_pickUpGadget(void *self, s32 id) {
    s128 storage[3];
    s32 *manager;
    s32 index;
    s32 current;
    s32 removed;
    void ***slot;
    void **object;
    void **item;
    void *node;
    void *owner;

    removed = 0;
    void *items = self + 0x404;

    slot = (void ***)((u32)id * sizeof(*slot) + (u32)items);
    object = *slot;
    if (object != NULL) {
        Octaword_fromText(storage + 1, D_00711510);
        s128 pos = LostGadget_getPosition(object);
        /* matching device: share t7 between the two vectors' zero lanes. */
        register s32 zero asm("t7") = 0;

        /* matching device: build the upper offset lanes in t5. */
        register s128 high asm("t5") = m2c_ee_ppacw_bits(zero, zero);
        /* matching device: keep the zero pair available before loading 5.0f. */
        __asm__("" : "+r"(high));
        /* matching device: use t6 for the bits of 5.0f. */
        register s32 five asm("t6") = 0x40A00000;
        /* matching device: use the loaded word directly in the offset pack. */
        __asm__("" : "+r"(five));
        /* matching device: pack the offset as (0, 5, 0, 0) in one EE register. */
        s128 offset = m2c_ee_ppacw_bits(high, m2c_ee_ppacw_bits(five, zero));
        Float4 lifted = __builtin_mips5900_vadd(15, (Float4)pos, (Float4)offset, (Float4)pos);
        /* matching device: reuse t6 for the bits of 0.5f. */
        register s32 half asm("t6") = 0x3F000000;
        s128 color;
        /* matching device: pack the upper half and zero lanes directly. */
        __asm__("ppacw %0,%1,%2" : "=r"(color) : "r"(zero), "r"(half));
        /* matching device: reuse t7 once the zero lane has been packed. */
        register s128 low asm("t7");
        /* matching device: duplicate the low two half lanes. */
        __asm__("ppacw %0,%1,%2" : "=r"(low) : "r"(half), "r"(half));
        color = m2c_ee_ppacw(color, low);
        effects_playScaled(storage, storage + 1, (s128)lifted, color);
        PlayerEffects_playSound(self + 0x3D0, D_00711528);
        manager = getStageValues();
        storage[1] = 0;
        storage[2] = 0;
        Variables_setText(manager, (s128 *)object + 7, storage + 1);
        storage[1] = 0;
        storage[2] = 0;
        Variables_setText(manager, (s128 *)object + 9, storage + 1);
        item = *slot;
        if (item != NULL) {
            M2C_FIELD(*item, void (**)(void **), 4)(item);
            *slot = NULL;
        }
        if (player_getCostume() == 0) {
            owner = M2C_FIELD(self, void **, 4);
            index = droppedGadget_getGadget(id);
            u32 off = (u32)index * sizeof(void *);
            u32 addr = M2C_FIELD(owner, u32 *, 0xC);
            node = *(void **)(addr + off);
            M2C_FIELD(node, s8 *, 0x76) = 0;
            ModelHolder_setShown(node, 1);
            ModelHolder_setShown(node, 0);
            current = Costume_getAssignedGadget((s32)owner, Costume_getCurrentButton(owner));
            if ((M2C_FIELD(owner, s32 *, 0x10) == 0) && (current == index)) {
                Costume_selectGadget(owner, current);
            }
        }
        removed = 1;
    }
    return removed;
}
