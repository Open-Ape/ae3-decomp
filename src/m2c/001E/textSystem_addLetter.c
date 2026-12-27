#include "common.h"

#ifdef VERSION_SCPS_15096
void *FrontFntPkt_addLetter(s32 *, s32, char *);
#else
void *FrontFntPkt_addLetter(s32 *, s32);
#endif
extern s32 *D_0063F92C;
extern u8 D_0072BFB4;

#ifdef VERSION_SCPS_15096
/* Adds a letter to those that are drawn in this frame; gives its sprite for place and color, or 0 if there is no room
 * or no font. */
void *textSystem_addLetter(s32 arg0, char **name) {
    char *text = *name;
    text[((s32 *)text)[-3]] = D_0072BFB4;
    char *data = *name;
    return FrontFntPkt_addLetter(D_0063F92C, arg0, data);
}
#else
/* Adds a letter to those that are drawn in this frame; gives its sprite for place and color, or 0 if there is no room
 * or no font. */
void *textSystem_addLetter(s32 arg0) {
    return FrontFntPkt_addLetter(D_0063F92C, arg0);
}
#endif
