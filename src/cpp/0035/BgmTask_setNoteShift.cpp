#include "common.h"

extern "C" volatile int BgmTask_doNothing__0035D610(...) __asm__("BgmTask_doNothing");
extern "C" s32 Sg2Sequence_setParam(s32, s32, s32, s32);

/* Shifts all notes of the music up or down, probably in semitones; 0 is the original key. */
extern "C" void BgmTask_setNoteShift(u8 *arg0, s32 arg1) {
  u8 **new_var;
  int new_var2;
  new_var = (u8 **) (((u8 *) arg0) + 0x14);
  BgmTask_doNothing__0035D610();
  new_var2 = *((s32 *) (((u8 *) (*new_var)) + 0xC));
  Sg2Sequence_setParam(new_var2, 8, arg1 + 0x40, 0);
}
