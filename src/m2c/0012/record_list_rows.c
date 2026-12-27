#include "common.h"

typedef struct {
    char unk0[0x6F];
    s8 rank;
    char unk70[0x90];
} Record;

typedef struct {
    void *model;
    s32 unk4;
    void *row[14];
    s32 mode;
    s32 unk44;
    s32 cursor;
    s32 top;
    char unk50[0xC];
    void *motion;
} RecordList;

extern void *D_006A5AAC;

/* matching device: the pointer types are inferred here; the definitions spell some of these arguments as integers. */
s32 FilmList_getCount(void *);
Record *FilmList_getFilm(void *, s32);
Record *FilmList_getCurrentFilm(void *);
void MenuPointer_draw(void *);
void Layout_setFlags(void *, s32);
void Layout_clearPictureFlags(void *, s32, s32);
void Layout_setColor(void *, f32, f32, f32);
s32 Layout_findPictureOrFirst(void *, const char *);
void Layout_setPictureOffset(void *, s32, f32, f32);

/* matching device: the scaled index is the first operand of the address sum. */
static inline void **row_slot(void **rows, s32 index) {
    return (void **)(index * 4 + (s32)rows);
}

/* Updates the visible rows of the record list, their colours and the scroll bar. */
void FilmListMenu_draw(RecordList *list) {
    s32 count;
    s32 i;

    Layout_setFlags(list->model, 8);
    if (list->mode != 3) {
        count = FilmList_getCount(D_006A5AAC) - list->top;
    } else {
        count = 1;
    }
    if (count >= 7) {
        f32 y;

        count = 7;
        y = 0.24f / FilmList_getCount(D_006A5AAC) * (list->top + list->cursor);
        
        Layout_setPictureOffset(list->model, Layout_findPictureOrFirst(list->model, "scroll_anim"), 0.0f, y + -0.086f);
        Layout_setPictureOffset(list->model, Layout_findPictureOrFirst(list->model, "scroll_base"), 0.0f, y + -0.086f);
    } else {
        Layout_clearPictureFlags(list->model, Layout_findPictureOrFirst(list->model, "scroll_anim"), 8);
        Layout_clearPictureFlags(list->model, Layout_findPictureOrFirst(list->model, "scroll_base"), 8);
    }
    for (i = 0; i < count; i++) {
        void **row;
        Record *record = FilmList_getFilm(D_006A5AAC, list->top + i);

        if (list->mode == 3) {
            record = FilmList_getCurrentFilm(D_006A5AAC);
        }
        row = row_slot(list->row, i);
        Layout_setFlags(*row, 8);
        if (record->rank >= 10) {
            Layout_setColor(*row, 1.0f, 1.0f, 1.0f);
        } else if (record->rank == 0) {
            Layout_setColor(*row, 0.9294117f, 0.062745094f, 0.49019605f);
        } else if (record->rank == 1) {
            Layout_setColor(*row, 0.062745094f, 0.6352941f, 0.9294117f);
        } else if (record->rank == 2) {
            Layout_setColor(*row, 0.0745098f, 0.8313725f, 0.57647055f);
        } else {
            Layout_setColor(*row, 0.0f, 0.0f, 0.0f);
        }
    }
    MenuPointer_draw(list->motion);
}
