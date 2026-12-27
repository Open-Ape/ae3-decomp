#include "common.h"

typedef struct {
    void *data;
    s32 id, request, width, height;
    u8 ready, pending;
    u8 pad[2];
} Entry;

extern Entry D_0063F1B0[2];
extern f32 game_pictureTime;
extern s32 D_0063F1E0;
extern f32 D_0063F1E8;
void PictureShow_startNextDecode(void);
void Ipicture_update(Entry *);
void drawTexture(s32, s32, s32, s32, s32, s32, u8);

/* Shows a slide show in the middle of the screen: once per second it changes to the other buffer, if that is ready,
 * and decodes the next picture. */
/* matching device: keep the draw call inside the frame with -fno-optimize-sibling-calls. */
void PictureShow_update(void)
{
    s32 i;
    s32 width, height;
    Entry *current;

    for (i = 0; i < 2; ++i)
        Ipicture_update(&D_0063F1B0[i]);
    D_0063F1E8 -= game_pictureTime;
    if (D_0063F1E8 < 0.0f && D_0063F1B0[D_0063F1E0 ^ 1].ready) {
        PictureShow_startNextDecode();
        D_0063F1E0 ^= 1;
        D_0063F1E8 = 1.0f;
    }
    current = &D_0063F1B0[D_0063F1E0];
    if (current->ready) {
        /* The original reads width and height before they are set when a ready entry has no data. */
        if (current->data) {
            width = current->width;
            height = current->height;
        }
        drawTexture(current->id, (2048 - width / 2) * 16, (2048 - height / 2) * 16,
                      0x40808080, -1, 13, 0);
    }
}
