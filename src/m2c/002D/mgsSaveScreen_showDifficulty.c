#include "common.h"

void Layout_setPictureTextureFrame(void *, int, f32);
/* Chooses the picture for the difficulty of one save file. */
void mgsSaveScreen_showDifficulty(void *self, int *p, int i, int v)
{
    p += i * 4;
    Layout_setPictureTextureFrame(self, p[92], (f32)v);
}
