#include "common.h"

extern u8 D_0072BFB4;
extern u8 D_00713CC0[];

s32 fileReader(void);
s32 FileReader_getDefaultAllocator(s32);
s32 FileReader_load(s32, char *, s32, s32);
s32 FileReader_listDirectory(s32, void *, char *, void *);
s32 FileReader_free(s32, char *);
s32 FileList_construct(void *);
s32 FileList_destruct(void *);
s32 FileList_findSize(void *, char *);
void *FileList_findData(void *, char *);
void *operator_newArray(s32);
void *memcpy(void *, const void *, u32);

typedef struct {
    char *str0;
    char *str4;
    char *str8;
    s32 state;
    s32 res;
    void *data;
    s32 size;
} Obj;

static inline char *cstr(char **pp)
{
    char *p = *pp;
    p[((s32 *)p)[-3]] = D_0072BFB4;
    return *pp;
}

/* Loads the header file of a set of sounds in the background; called once per frame, and does nothing more once the
 * data is there. */
void SoundHdLoader_update(Obj *s)
{
    s32 h = fileReader();
    s32 r;
    u8 buf[16];

    switch (s->state) {
    case 1:
        { s32 a = FileReader_getDefaultAllocator(h); r = FileReader_load(h, cstr(&s->str4), a, 1); }
        s->res = r;
        if (r == 0) {
            s->state = 2;
        } else {
            s->state = 3;
        }
        break;
    case 2:
        { s32 a = FileReader_getDefaultAllocator(h); r = FileReader_load(h, cstr(&s->str4), a, 1); }
        s->res = r;
        if (r != 0) {
            s->state = 3;
        }
        break;
    case 3:
        FileList_construct(buf);
        FileReader_listDirectory(h, buf, cstr(&s->str8), D_00713CC0);
        s->size = FileList_findSize(buf, cstr(&s->str0));
        if (s->size > 0) {
            void *p = operator_newArray(s->size);
            s->data = p;
            memcpy(p, FileList_findData(buf, cstr(&s->str0)), s->size);
        }
        FileReader_free(h, cstr(&s->str4));
        s->state = 4;
        FileList_destruct(buf);
        break;
    }
}
