/* matching device: needs the option -fforce-addr; SpriteLayer::draw matches only without it, all others with both. */
#include "game/screen/sprite_layer.h"

/* The list with its marks only. */
void SpriteLayer::clearList()
{
    for (s32 i = 0; i < SPRITE_PRIORITIES + 1; i++) {
        marks[i].previous = &marks[i - 1];
        marks[i].next = &marks[i + 1];
        marks[i].sprite = 0;
    }
    marks[0].previous = 0;
    marks[SPRITE_PRIORITIES].next = 0;
}
