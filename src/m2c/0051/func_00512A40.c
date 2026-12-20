#include "common.h"

/* The packed handle uses a four-byte unaligned copy. */
typedef struct { u8 data[4]; } Handle;
typedef struct { u128 a, b; } Name;
typedef struct { u128 rows[4]; } Matrix;
typedef struct { struct Node *root; } List;

/* Layout inferred from the event list, handle and state accesses. */
typedef struct {
    u8 pad[0x20];
    Name name;
    s32 repeat;
    u8 pad44[12];
    u8 source[0x30];
    List events;
    Handle slot;
    s32 state;
    u8 active;
} Object;

s32 func_002601BC(List *, s32 *, f32);
void func_00441F40(Matrix *);
s32 func_00260000(void *, Matrix *, s32, f32);
s32 func_001651E4(Handle *);
void *func_001652A8(Handle *);
void func_0015DF6C(void *, Matrix *);
Handle *func_0016563C(Handle *, const Name *, Matrix *);
void func_001653D0(Handle *);
void func_0016525C(Handle *, s32);

void func_00512A40(Object *p, f32 time)
{
    Matrix matrix;
    Handle h;
    Name name;
    s32 state;

    if (func_002601BC(&p->events, &state, time)) {
        s32 event = state;
        if (event == 1) {
            func_00441F40(&matrix);
            if (func_00260000(p->source, &matrix, 0, time)) {
                Handle *slot = &p->slot;
                if (func_001651E4(slot))
                    func_0015DF6C(func_001652A8(slot), &matrix);
                else if (p->repeat || !p->active) {
                    name = p->name;
                    func_0016563C(&h, &name, &matrix);
                    *slot = h;
                    p->active = event;
                    func_001653D0(slot);
                }
            }
        } else {
            if (func_001651E4(&p->slot)) {
                if (state == 2)
                    func_0016525C(&p->slot, 1);
                else
                    func_0016525C(&p->slot, 3);
            }
            p->active = 0;
        }
    }
    /* The event lookup can leave the output untouched on an empty list. */
    __builtin_memcpy(&p->state, &state, sizeof(state));
}
