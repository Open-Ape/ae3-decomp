/* matching device: -O2 -fno-strict-aliasing for instruction selection and scheduling */
#include "common.h"

typedef struct { int data; u16 a, b; u8 c; } Input;
typedef struct { int data; int a, b, c, d; } Output;

/* Describes the vertex data of a model node for the packet functions; without data only the address is set to 0. */
void I3dVertexStream_setSource(Output *out, Input **self)
{
    Input *src = *self;
    if (!src) {
        out->data = 0;
        return;
    }
    out->data = src->data;
    out->a = src->a;
    out->b = src->b;
    out->c = src->c;
    out->d = 0;
}
