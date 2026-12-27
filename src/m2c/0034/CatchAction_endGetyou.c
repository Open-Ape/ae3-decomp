#include "common.h"

typedef struct { u8 pad[0x18]; s32 f18; } C;
typedef struct { u8 pad[0x40C]; C *f40C; } B;
typedef struct { u8 pad[0x20]; B *f20; u8 pad2[0x12C]; u8 b150; } S;
void stageCommand_endGetyou(s32);

/* Reports the end of the catch scene to the stage, distinguishing a cancelled catch, a monkey capture and the player
 * being caught. */
void CatchAction_endGetyou(S *p, u8 flag) {
    if (p->b150 != 0) {
        s32 m = 0;
        if (flag) {
            m = 2;
            if (p->f20->f40C->f18 != 20) {
                m = 1;
            }
        }
        stageCommand_endGetyou(m);
        p->b150 = 0;
    }
}
