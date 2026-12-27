/* matching device: -fno-strict-aliasing for instruction scheduling and register allocation. */
#include "common.h"
#include "m2c_macros.h"

typedef struct { u128 a, b; } Name;
Name Octaword_fromText(const char *);
s32 sound_playAt(void *, s128, s32, s32, u8, s32, u8, f32);
void MGSItemanEntity_removeItem();
extern const char D_006FA848[];

/* Plays the sound for a taken item; an item that comes back is only hidden, all others are deleted. */
void MGSItemanEntity_takeCurrent(void *arg0) {
    Name name;
    s32 temp_t7;
    void *temp_t6;

    if (M2C_FIELD(arg0, void **, 0x60) != NULL) {
        name = Octaword_fromText(D_006FA848);
        sound_playAt(&name, M2C_FIELD(M2C_FIELD(arg0, void **, 0x60), s128 *, 0), 0x40, 0x40, 0, 0, 0, 1.0f);
        temp_t6 = M2C_FIELD(arg0, void **, 0x60);
        temp_t7 = M2C_FIELD(temp_t6, s32 *, 0x34);
        if (temp_t7 & 1) {
            M2C_FIELD(temp_t6, s32 *, 0x34) = (s32) (temp_t7 | 0x8000);
            M2C_FIELD(M2C_FIELD(temp_t6, void **, 0x24), _Bool *, 0x30) = 0;
        } else {
            MGSItemanEntity_removeItem(arg0, temp_t6);
            M2C_FIELD(arg0, void **, 0x60) = (void *) M2C_FIELD(arg0, void **, 0x64);
        }
    }
}
