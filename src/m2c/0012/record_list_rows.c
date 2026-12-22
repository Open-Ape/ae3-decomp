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
s32 func_0012FAB8(void *);
Record *func_0012FAC8(void *, s32);
Record *func_0012FB3C(void *);
void func_0038C6B4(void *);
void func_0038D9CC(void *, s32);
void func_0038DAC8(void *, s32, s32);
void func_0038DE20(void *, f32, f32, f32);
s32 func_0038E4BC(void *, const char *);
void func_0038EC34(void *, s32, f32, f32);

/* matching device: the scaled index is the first operand of the address sum. */
static inline void **row_slot(void **rows, s32 index) {
    return (void **)(index * 4 + (s32)rows);
}

/* Updates the visible rows of the record list, their colours and the scroll bar. */
void func_00124AA0(RecordList *list) {
    s32 count;
    s32 i;

    func_0038D9CC(list->model, 8);
    if (list->mode != 3) {
        count = func_0012FAB8(D_006A5AAC) - list->top;
    } else {
        count = 1;
    }
    if (count >= 7) {
        f32 y;

        count = 7;
        y = 0.24f / func_0012FAB8(D_006A5AAC) * (list->top + list->cursor);
        
        func_0038EC34(list->model, func_0038E4BC(list->model, "scroll_anim"), 0.0f, y + -0.086f);
        func_0038EC34(list->model, func_0038E4BC(list->model, "scroll_base"), 0.0f, y + -0.086f);
    } else {
        func_0038DAC8(list->model, func_0038E4BC(list->model, "scroll_anim"), 8);
        func_0038DAC8(list->model, func_0038E4BC(list->model, "scroll_base"), 8);
    }
    for (i = 0; i < count; i++) {
        void **row;
        Record *record = func_0012FAC8(D_006A5AAC, list->top + i);

        if (list->mode == 3) {
            record = func_0012FB3C(D_006A5AAC);
        }
        row = row_slot(list->row, i);
        func_0038D9CC(*row, 8);
        if (record->rank >= 10) {
            func_0038DE20(*row, 1.0f, 1.0f, 1.0f);
        } else if (record->rank == 0) {
            func_0038DE20(*row, 0.9294117f, 0.062745094f, 0.49019605f);
        } else if (record->rank == 1) {
            func_0038DE20(*row, 0.062745094f, 0.6352941f, 0.9294117f);
        } else if (record->rank == 2) {
            func_0038DE20(*row, 0.0745098f, 0.8313725f, 0.57647055f);
        } else {
            func_0038DE20(*row, 0.0f, 0.0f, 0.0f);
        }
    }
    func_0038C6B4(list->motion);
}
