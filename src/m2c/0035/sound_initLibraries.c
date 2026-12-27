#include "common.h"
#include "m2c_macros.h"

M2C_UNK Sg2MemInit();
M2C_UNK sdpr2_init();
M2C_UNK sg2_setSpdifMode();
M2C_UNK sg2_initSpuCold();
M2C_UNK sg2_setTickRate();
M2C_UNK Sg2Callbacks_init();
M2C_UNK sg2_initTransfer();
M2C_UNK Sg2Reverb_setEndAddress();
M2C_UNK Sg2Reverb_setMode();
M2C_UNK Sg2Reverb_setDepth();
M2C_UNK Sg2Reverb_setDelay();
M2C_UNK Sg2Reverb_setFeedback();
M2C_UNK Sg2Reverb_apply();
M2C_UNK sg2_setMasterVolumeMax();
M2C_UNK Sg2Reverb_init();
M2C_UNK Sg2Mod_init();
M2C_UNK Sg2Iop_init();
M2C_UNK Sg2Sep_init();
M2C_UNK Sg2Slot_setVolumeShift();
M2C_UNK Sg2Slot_init();
M2C_UNK Sg2Sequence_init();
M2C_UNK vab_clearAllSlots();
M2C_UNK EnableIntc();
extern s32 game_tvSystem;

/* Starts the sound libraries when the sound system is made: picture rate of the television, memory, volumes and echo,
 * and the interrupt for the sound thread. */
void sound_initLibraries(void) {
#ifndef VERSION_SCPS_15096
    M2C_UNK var_a0;
#endif

    Sg2Callbacks_init(0);
    Sg2Iop_init(0);
    sg2_initSpuCold(0);
#ifdef VERSION_SCPS_15096
    sg2_setTickRate(0x3C);
#else
    var_a0 = 0x32;
    switch (game_tvSystem) {
    case 0:
    case 2:
        var_a0 = 0x3C;
    case 1:
        break;
    default:
        goto block_5;
    }
    sg2_setTickRate(var_a0);
block_5:
#endif
    Sg2Reverb_init(0);
    Sg2Mod_init(0);
    Sg2Sep_init(0);
    Sg2Sequence_init(0);
    Sg2Slot_init(0);
    sg2_initTransfer(0);
    vab_clearAllSlots(0);
    Sg2MemInit();
    sg2_setSpdifMode(0x880);
    _ZN11SoundStream4initEv();
    EnableIntc(3);
    Sg2Reverb_setEndAddress(0, 0x1FFFFF);
    Sg2Reverb_setEndAddress(1, 0x1DFFFF);
    Sg2Reverb_setMode(0, 0x104);
    Sg2Reverb_setMode(1, 0x104);
    Sg2Reverb_setDepth(0, 0x1E);
    Sg2Reverb_setDepth(1, 0x1E);
    Sg2Reverb_setFeedback(0, 0);
    Sg2Reverb_setFeedback(1, 0);
    Sg2Reverb_setDelay(0, 0);
    Sg2Reverb_setDelay(1, 0);
    Sg2Reverb_apply(0);
    Sg2Reverb_apply(1);
    Sg2Slot_setVolumeShift(0);
    sg2_setMasterVolumeMax();
    sdpr2_init(0);
    return;
}
