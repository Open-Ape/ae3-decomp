#include "common.h"

typedef struct {
    u8 pad[16];
    u128 values[6];
    const char *prefix;
    u32 mask;
} Options;

extern char *strstr(const char *, const char *);
extern const char D_006FA930[], D_006FA938[], D_006FA940[];
extern const char D_006FA950[], D_006FA960[], D_006FA970[];

/* Stores the position of a placeholder that is one of the six line points of the camera and notes in a mask which ones
 * were found. */
void MGSCameraLineVisitor_visit(Options *self, const char *text)
{
    const char *keys[6] = {
        D_006FA930, D_006FA938, D_006FA940, D_006FA950, D_006FA960, D_006FA970
    };
    s32 i;
    if (strstr(text, self->prefix) == text) {
        for (i = 0; i < 6; i++) {
            if (strstr(text, keys[i])) {
                self->values[i] = *(const u128 *)(text + 0x20);
                self->mask |= 1 << i;
                break;
            }
        }
    }
}
