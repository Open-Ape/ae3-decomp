#include "common.h"

/* Virtual slots 4 and 0x18 release the reference and return the clip length. */
struct Res_0027745C {
    virtual void v0();
    virtual void Release() throw();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual f32 Value() throw();
};

struct Ref_0027745C {
    Res_0027745C *p;
    ~Ref_0027745C()
    {
        if (p) {
            p->Release();
        }
    }
};

extern "C" void func_0025F5DC(Ref_0027745C *, s32) throw();

/* Inferred from the eight-byte column stride and the time field at 0x100. */
struct Cell_0027745C { u8 pad[0x1C]; s32 id; f32 time; };
struct Row_0027745C { u8 pad[8]; Cell_0027745C first; };

extern "C" s32 func_0027745C(u8 *self, u8 loop, s32 col, s32 row, f32 delta)
{
    s32 result = 0;
    s32 changed = 0;
    if (delta != 0.0f) {
        s32 offset = col * 8;
        u8 *base = self + row * 76;
        s32 id = *(s32 *)(base + offset + 0xFC);
        Row_0027745C *r = (Row_0027745C *)(base + 0xD8);
        if (id >= 0) {
            /* matching device: retain the byte displacement for the second cell lookup. */
            Cell_0027745C *cell = (Cell_0027745C *)(offset + (u32)(base + 0xE0));
            cell->time += delta;
            {
                Ref_0027745C ref;
                func_0025F5DC(&ref, id);
                f32 length = ref.p->Value();
                if (cell->time < 0.0f) {
                    if (loop)
                        cell->time += length;
                    else
                        cell->time = 0.0f;
                    changed = 1;
                }

                Cell_0027745C *current = (Cell_0027745C *)(offset + (u32)&r->first);
                if (length <= current->time) {
                    if (loop)
                        current->time -= length;
                    else
                        current->time = length;
                    changed = 1;
                }
            }
            result = changed;
        }
    }
    return result;
}
