#include "mpeg2_stream.h"

extern Mpeg2Stream D_00772180;
void func_0024BBE4(DemoStream *stream);

/* Destroys the movie at the end of the program. */
void func_0031A3C8(void)
{
    func_0024BBE4(&D_00772180.stream);
    /* matching device: keep the last call from becoming a tail jump. */
    __asm__ volatile ("");
}
