#include "mpeg2_stream.h"

extern Mpeg2Stream D_00772180;
u8 func_0024BBE4(DemoStream *stream);

/* Destroys the movie at the end of the program. */
s32 func_0031A3C8(void)
{
    return func_0024BBE4(&D_00772180.stream);
}
