#ifndef MPEG2_STREAM_H
#define MPEG2_STREAM_H

/* Mpeg2Stream: a movie, for C and C++. A DemoStream reads the file, and Sony's MPEG library decodes the pictures into
   three textures in turn.

   The stream is a member and not a base class: the game makes and destroys it with the copies of the constructor and
   the destructor for complete objects (0024BB00 and 0024BBE4), which a derived class would not call.

   The game's own text gives the class name and initialize. The other names are inferred from the functions 00319CDC to
   0031A240. */

#include "demo_stream.h"

#ifdef __cplusplus
extern "C" void DemoStream_construct(DemoStream *) throw(); /* the constructor of DemoStream */
#endif

typedef struct Mpeg2Stream {
    DemoStream stream;
    void *work;         /* memory for the decoder */
    u64 decoder[9];     /* sceMpeg of the library */
    s32 textures[3];    /* numbers in the list of textures */
    void *pictures[3];  /* the memory of the three textures */
    s32 decodeIndex;    /* the texture for the next picture */
    s32 showIndex;      /* the texture to show next */
    s32 nextTime;       /* when the next picture has to be decoded */
    s32 raw8;           /* 1: the decoder writes pictures in the RAW8 format */
    s32 texture;        /* number of the texture to show now; -1: none */
    s32 width, height;
    s32 macroblocks;    /* in one picture */
#ifdef __cplusplus
    bool interlaced;

    Mpeg2Stream() throw() { DemoStream_construct(&stream); work = 0; raw8 = 0; }
    void initialize(const char *path, int width, int height, bool interlaced);
#else
    _Bool interlaced;
#endif
} Mpeg2Stream;

#ifdef __cplusplus
extern "C" {
extern Mpeg2Stream D_00772180;
extern s8 D_0072D390; /* set when D_00772180 has been made */
int atexit(void (*)());
}
inline void *operator new(unsigned int, void *place) { return place; }

/* The one movie of the game, made on the first use. atExit destroys it at the end of the program; the game has two
   copies of that function, 0021AF60 and 0031A3C8. */
template <void (*atExit)()> static inline Mpeg2Stream &getMovie()
{
    if (!D_0072D390) {
        new (&D_00772180) Mpeg2Stream;
        D_0072D390 = 1;
        atexit(atExit);
    }
    return D_00772180;
}
#endif

#endif
