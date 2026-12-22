#include "placeholder.h"

struct SelectorHandler {
    virtual void slot0();
    virtual void dispatch(void *, UnkVirtualRet *);
};

struct SelectorState { void *vtable; };

static inline __attribute__((always_inline))
SelectorState *enter(SelectorHandler *handler, void *context, UnkVirtualRet *source,
             signed char &ready, SelectorState &state, void *vtable) {
    handler->dispatch(context, source);
    if (!ready) {
        ready = 1;
        state.vtable = vtable;
    }
    return &state;
}

extern signed char D_0072CD68;
extern SelectorState D_0072D320;
extern char D_006AA108[];
extern signed char D_0072D178;
extern SelectorState D_0072D2E0;
extern char D_006AA0B0[];
extern signed char D_0072CF18;
extern SelectorState D_0072CD00;
extern char D_006A9898[];
extern signed char D_0072CDC0;
extern SelectorState D_0072D070;
extern char D_006AA058[];

extern "C" SelectorState *func_004BC5B0(SelectorHandler *handler, void *context, UnkVirtualRet *source, void *, s64 *) {
    switch (source->vfunc52()) {
    case 0:
        return enter(handler, context, source, D_0072CD68, D_0072D320, D_006AA108);
    case 1:
        return enter(handler, context, source, D_0072D178, D_0072D2E0, D_006AA0B0);
    case 2:
        return enter(handler, context, source, D_0072CF18, D_0072CD00, D_006A9898);
    case 3:
        return enter(handler, context, source, D_0072CDC0, D_0072D070, D_006AA058);
    default:
        return 0;
    }
}

extern signed char D_0072CD28;
extern SelectorState D_0072D350;
extern char D_006AA010[];
extern signed char D_0072CF10;
extern SelectorState D_0072CDA0;
extern char D_006A9FC8[];
extern signed char D_0072D048;
extern SelectorState D_0072D008;
extern char D_006A9F80[];
extern signed char D_0072D378;
extern SelectorState D_0072CDE0;
extern char D_006A9F38[];

extern "C" SelectorState *func_004BCDE8(SelectorHandler *handler, void *context, UnkVirtualRet *source, void *, s64 *) {
    switch (source->vfunc50()) {
    case 0:
        return enter(handler, context, source, D_0072CD28, D_0072D350, D_006AA010);
    case 1:
        return enter(handler, context, source, D_0072CF10, D_0072CDA0, D_006A9FC8);
    case 2:
        return enter(handler, context, source, D_0072D048, D_0072D008, D_006A9F80);
    case 3:
        return enter(handler, context, source, D_0072D378, D_0072CDE0, D_006A9F38);
    default:
        return 0;
    }
}

extern signed char D_0072CC28;
extern SelectorState D_0072CFA8;
extern char D_006A96E8[];
extern signed char D_0072CC40;
extern SelectorState D_0072CF98;
extern char D_006A9EE0[];
extern signed char D_0072CC58;
extern SelectorState D_0072CFC0;
extern char D_006A9690[];
extern signed char D_0072CC38;
extern SelectorState D_0072CEE8;
extern char D_006A9E88[];

extern "C" SelectorState *func_004BD0F0(SelectorHandler *handler, void *context, UnkVirtualRet *source, void *, s64 *) {
    switch (source->vfunc51()) {
    case 0:
        return enter(handler, context, source, D_0072CC28, D_0072CFA8, D_006A96E8);
    case 1:
        return enter(handler, context, source, D_0072CC40, D_0072CF98, D_006A9EE0);
    case 2:
        return enter(handler, context, source, D_0072CC58, D_0072CFC0, D_006A9690);
    case 3:
        return enter(handler, context, source, D_0072CC38, D_0072CEE8, D_006A9E88);
    default:
        return 0;
    }
}

extern signed char D_0072D248;
extern SelectorState D_0072D180;
extern char D_006A9588[];
extern signed char D_0072D168;
extern SelectorState D_0072CD88;
extern char D_006A9E30[];
extern signed char D_0072D0D0;
extern SelectorState D_0072D328;
extern char D_006A9DD8[];
extern signed char D_0072CE60;
extern SelectorState D_0072CDF0;
extern char D_006A9D80[];

extern "C" SelectorState *func_004BD7F8(SelectorHandler *handler, void *context, UnkVirtualRet *source, void *, s64 *) {
    switch (source->vfunc59()) {
    case 0:
        return enter(handler, context, source, D_0072D248, D_0072D180, D_006A9588);
    case 1:
        return enter(handler, context, source, D_0072D168, D_0072CD88, D_006A9E30);
    case 2:
        return enter(handler, context, source, D_0072D0D0, D_0072D328, D_006A9DD8);
    case 3:
        return enter(handler, context, source, D_0072CE60, D_0072CDF0, D_006A9D80);
    default:
        return 0;
    }
}
