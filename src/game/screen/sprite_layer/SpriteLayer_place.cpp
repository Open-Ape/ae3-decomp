/* matching device: needs the option -fforce-addr; SpriteLayer::draw matches only without it, all others with both. */
#include "game/screen/sprite_layer.h"

/* Links a sprite behind the mark of its priority, or in front of the next mark. */
void SpriteLayer::place(s32 priority, Sprite *sprite, u8 inFront)
{
    SpriteLink *link = &sprite->link;
    if (link->next) {
        link->previous->next = link->next;
        link->next->previous = link->previous;
    }
    if (inFront) {
        link->previous = &marks[priority];
        link->next = marks[priority].next;
        marks[priority].next->previous = link;
        marks[priority].next = link;
    } else {
        link->next = &marks[priority + 1];
        link->previous = marks[priority + 1].previous;
        marks[priority + 1].previous->next = link;
        marks[priority + 1].previous = link;
    }
}
