/* matching device: -G8 loads the current player index through gp. */
#include "common.h"

/* Inferred from the 0x70-byte slots and the voice update in slot_on_se. */
typedef struct {
    u8 pad[12];
    s32 volume;
    u8 gap10[4];
    s32 factor14;
    u8 gap18[8];
    s32 factor20;
    u8 gap24[0x44];
    u8 *header;
    u8 *entry;
} Slot;

typedef struct {
    s32 bank, owner;
    u8 pad[0x2AC];
    Slot slots[16];
} Player;

s32 D_0072C61C;
extern s32 D_00746FB0[48];
Player *sh_getPointer(s32);
s32 Sg2Slot_listOfOwnerChannel(s32 *, s32, s32);
s32 Sg2Slot_setChannelPan(s32, s32);
s32 Sg2SlotHandle_toIndex(s32);
s32 Sg2Slot_setNoteVolume(s32, s32);
u64 __udivdi3(u64, u64);

void Sg2Midi_updateChannelMix(s32 channel)
{
    s32 list[48];
    Player *p = sh_getPointer(D_0072C61C);
    Slot *slot = &p->slots[channel];
    s32 i = Sg2Slot_listOfOwnerChannel(list, p->owner, channel) - 1;

    /* matching device: assign the countdown before forming the voice cursor. */
    asm("" : "+r"(i));
    for (; i >= 0; --i) {
        s32 volume = slot->volume;
        if (volume >= 128)
            volume = 127;
        if (volume <= 0)
            volume = 1;
        Sg2Slot_setChannelPan(list[i], volume);

        u8 *entry = (u8 *)D_00746FB0[Sg2SlotHandle_toIndex(list[i])];
        s64 value = slot->factor14;
        value *= slot->factor20;
        value *= slot->header[1];
        value *= entry[11];
        Sg2Slot_setNoteVolume(list[i], (s32)__udivdi3(value, 0x1F417F));
    }
}
