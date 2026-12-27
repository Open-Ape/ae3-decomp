#include "common.h"

void *operator_new(s32);
void GalleryItemEntity_construct(void *, void *);

void *GalleryItemEntity_create(void * arg0) {
    void *p = operator_new(0xC0);
    GalleryItemEntity_construct(p, arg0);
    return p;
}
