#include "common.h"

typedef struct Target Target;
typedef void *(*Callback)(Target *, void *, void *, void *, s64 *);
struct Target { Callback *methods; };

/* Slot 4 forwards to a class-specific selector. The seven US targets ignore
 * both trailing pointers. Only the final 64-bit field is initialized. */
typedef struct { s128 scratch; s64 value; } SelectionArgs;

void *func_004A2F90(Target *self, void *context, void *source) {
    SelectionArgs args;
    args.value = 0;
    return self->methods[6](self, context, source, &args.scratch, &args.value);
}

void *func_004A40C4(Target *self, void *context, void *source) {
    SelectionArgs args;
    args.value = 0;
    return self->methods[24](self, context, source, &args.scratch, &args.value);
}

void *func_004BBDD8(Target *self, void *context, void *source) {
    SelectionArgs args;
    args.value = 0;
    return self->methods[17](self, context, source, &args.scratch, &args.value);
}

void *func_004BC518(Target *self, void *context, void *source) {
    SelectionArgs args;
    args.value = 0;
    return self->methods[17](self, context, source, &args.scratch, &args.value);
}

void *func_004BCD2C(Target *self, void *context, void *source) {
    SelectionArgs args;
    args.value = 0;
#ifdef VERSION_SCPS_15096
    return self->methods[18](self, context, source, &args.scratch, &args.value);
#else
    return self->methods[14](self, context, source, &args.scratch, &args.value);
#endif
}

void *func_004BD058(Target *self, void *context, void *source) {
    SelectionArgs args;
    args.value = 0;
    return self->methods[18](self, context, source, &args.scratch, &args.value);
}

void *func_004BD760(Target *self, void *context, void *source) {
    SelectionArgs args;
    args.value = 0;
#ifdef VERSION_SCPS_15096
    return self->methods[14](self, context, source, &args.scratch, &args.value);
#else
    return self->methods[18](self, context, source, &args.scratch, &args.value);
#endif
}
