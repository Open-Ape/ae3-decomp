#include "mpeg2_stream.h"

extern Mpeg2Stream D_00772180;
void DemoStream_destruct(DemoStream *stream);

/* Destroys the movie at the end of the program. */
void mpeg2Stream_destroyMovie(void)
{
    DemoStream_destruct(&D_00772180.stream);
    /* matching device: keep the last call from becoming a tail jump. */
    __asm__ volatile ("");
}
