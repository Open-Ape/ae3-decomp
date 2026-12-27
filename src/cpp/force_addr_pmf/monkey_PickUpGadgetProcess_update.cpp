// monkey_PickUpGadgetProcess_update: works out whether the dropped gadget is gone (droppedGadget_exists) or another one (the number at +0x18
// against droppedGadget_getKind) and, unless the handler at +8 is monkey_PickUpGadgetProcess_Step_Catch, then adds flag bit 0; when not busy and flag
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
extern "C" bool droppedGadget_exists(void);
extern "C" int droppedGadget_getKind(void);
extern const Fn monkey_PickUpGadgetProcess_Step_Catch;
inline bool X::IsOther() const { return fn != monkey_PickUpGadgetProcess_Step_Catch; }
extern "C" int monkey_PickUpGadgetProcess_update(X *self, int flags)
{
#ifdef VERSION_SCPS_15096
    if (self->IsOther() && !droppedGadget_exists())
        flags |= 1;
#else
    bool changed = !droppedGadget_exists();
    if (!changed) {
        if (self->gadget == DROPPED_NOTHING)
            self->gadget = droppedGadget_getKind();
        else
            changed = self->gadget != droppedGadget_getKind();
    }
    if (self->IsOther() && changed)
        flags |= 1;
#endif
    if (self->busy == 0 && ((flags & 1) == 1 || ((flags >> 1) & 1)))
        return 1;
    Fn &f = self->fn;
    return (self->*f)(flags);
}
