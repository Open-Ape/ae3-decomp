// Cursor of a button grid: reads the pad, moves the selected index with wrap-around by one entry or one row, plays
// the move, confirm or cancel sound and places the cursor model on the selected point.
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct Name { v4si a, b; };
struct Point { f32 x, y; };
struct Cursor;

/* The constructor func_002A7E20 fills the three names, 50 points and the fields after them. */
struct Grid {
    Name move, confirm, cancel;
    Point point[50];
    s32 index, count, columns, delay;
    f32 scale;
    s32 result;
    Cursor *cursor;
};

extern "C" {
extern u8 D_00699D38[];
s32 func_0038AA78(void *, s32);
void func_0038C44C(Cursor *, f32, f32, f32);
void func_0038C638(Cursor *);
void func_00362178(const Name &);
}

static inline bool IsZero(const v4si &v)
{
    s32 result;
    v4si equal = __builtin_mips5900_pceqw(v, (v4si)(u128)0);
    /* matching device: reduce the four word results to one flag; volatile keeps the later zero assignment behind it,
       so that assignment can fill the branch delay slot. */
    __asm__ __volatile__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(equal));
    return result;
}

static inline bool HasName(const v4si &a, const v4si &b)
{
    bool empty = IsZero(a) && IsZero(b);
    return !empty;
}

/* matching device: the same test with its result cleared after the first half is read. */
static inline bool HasNameLate(const v4si &a, const v4si &b)
{
    s32 first = IsZero(a);
    bool empty = false;
    if (first)
        empty = IsZero(b) != 0;
    return !empty;
}

extern "C" void func_002A7F4C(Grid *g)
{
    if (g->cursor) {
        u8 *pad = D_00699D38;
        if (!g->result) {
            s32 old = g->index;
            s32 key = func_0038AA78(pad, g->delay);
            s32 button = func_0038AA78(pad, 0);
            if (key == 4)
                g->index++;
            else if (key == 3)
                g->index--;
            g->index = (g->index + g->count) % g->count;
            if (g->columns > 0) {
                if (key == 2)
                    g->index += g->columns;
                else if (key == 1)
                    g->index -= g->columns;
                s32 total = (g->count + g->columns - 1) / g->columns * g->columns;
                if (g->index >= total)
                    g->index -= total;
                if (g->index < 0)
                    g->index += total;
                if (g->index >= g->count)
                    g->index = g->count - 1;
            }
            if (g->index != old && HasName(g->move.a, g->move.b))
                func_00362178(g->move);
            if (button == 6) {
                g->result = 1;
                if (HasNameLate(g->confirm.a, g->confirm.b))
                    func_00362178(g->confirm);
            } else if (button == 5) {
                g->result = 2;
                if (HasNameLate(g->cancel.a, g->cancel.b))
                    func_00362178(g->cancel);
            }
        }
        func_0038C44C(g->cursor, g->point[g->index].x, g->point[g->index].y, g->scale);
        func_0038C638(g->cursor);
    } else if (g->result == 3) {
        func_0038C44C(0, g->point[0].x, g->point[0].y, g->scale);
        func_0038C638(g->cursor);
    }
}
