#include "common.h"

void *func_0041B800(s32);
void GalleryItemEntity_construct(void *, void *);

void *GalleryItemEntity_create(void * arg0) {
    void *p = func_0041B800(0xC0);
    GalleryItemEntity_construct(p, arg0);
    return p;
}
