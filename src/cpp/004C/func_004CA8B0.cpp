/* Copies a text style member by member and returns the destination. */
#include "text_panel.h"

extern "C" TextStyle *func_004CA8B0(TextStyle *self, const TextStyle *other)
{
    self->color = other->color;
    self->savedColor = other->savedColor;
    self->colorChanged = other->colorChanged;
    self->x = other->x;
    self->y = other->y;
    self->width = other->width;
    self->height = other->height;
    self->spacing = other->spacing;
    self->leading = other->leading;
    self->sizeX = other->sizeX;
    self->sizeY = other->sizeY;
    self->dx = other->dx;
    self->dy = other->dy;
    self->field124 = other->field124;
    self->blinks = other->blinks;
    self->field12A = other->field12A;
    self->scaleX = other->scaleX;
    self->scaleY = other->scaleY;
    self->readingY = other->readingY;
    self->readingSpacing = other->readingSpacing;
    self->offsetX = other->offsetX;
    self->offsetY = other->offsetY;
    self->source = other->source;
    self->file = other->file;
    self->name = other->name;
    self->motion = other->motion;
    self->centred = other->centred;
    self->rate = other->rate;
    self->nextPagePlace = other->nextPagePlace;
    self->nextPageX = other->nextPageX;
    self->nextPageY = other->nextPageY;
    self->readingScale = other->readingScale;
    self->fadeStart = other->fadeStart;
    self->fadeStep = other->fadeStep;
    self->readingX = other->readingX;
#ifndef VERSION_SCPS_15096
    self->gap = other->gap;
#endif
    return self;
}
