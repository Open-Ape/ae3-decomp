// func_005625D4: works out whether the dropped gadget is gone (func_00316FD0) or another one (the number at +0x18
// against func_00317140) and, unless the handler at +8 is D_00705730, then adds flag bit 0; when not busy and flag
// bit 0 or 1 is set returns 1, otherwise calls the pointer-to-member at +8. The Japanese version does not look at the
// number.
#include "dropped_gadget.h"

struct X;
typedef int (X::*Fn)(int);
struct X {
    int unk0;
    int unk4;
    Fn fn;
    int busy;
    int unk14;
    int gadget;
    bool IsOther() const;
};
extern "C" bool func_00316FD0(void);
extern "C" int func_00317140(void);
extern const Fn D_00705730;
inline bool X::IsOther() const { return fn != D_00705730; }
extern "C" int func_005625D4(X *self, int flags)
{
#ifdef VERSION_SCPS_15096
    if (self->IsOther() && !func_00316FD0())
        flags |= 1;
#else
    bool changed = !func_00316FD0();
    if (!changed) {
        if (self->gadget == DROPPED_NOTHING)
            self->gadget = func_00317140();
        else
            changed = self->gadget != func_00317140();
    }
    if (self->IsOther() && changed)
        flags |= 1;
#endif
    if (self->busy == 0 && ((flags & 1) == 1 || ((flags >> 1) & 1)))
        return 1;
    Fn &f = self->fn;
    return (self->*f)(flags);
}
