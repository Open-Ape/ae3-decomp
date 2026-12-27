#ifndef DEMO_STREAM_H
#define DEMO_STREAM_H

/* DemoStream: plays a scene ("demo") or a movie from one file, for C and C++.

   The file begins with a sector for the header. Blocks follow, each with pieces of data for several handlers
   (demo_handler.h). The stream reads the blocks into two or three buffers in turn. It shows each piece to its handler
   when the block has arrived, and again when the time of the piece has come. Sound comes from the same file: the sound
   library asks for it through DemoStream_onAudioRequest.

   The game's own texts give the class name, initialize and allocateBuffer, and what header ("str header"), map ("str
   map") and buffer ("demo stream buffer") are. The first piece of each block has the key "GroupOfDataInfo". All other
   names are inferred from the functions 0024BA80 to 0024CE28.

   Times are in units of 1/59.94 s, one field of an NTSC picture. */

#include "common.h"

/* What the stream is doing. The older class has no maps and opens its file in initialize. It has no states for these,
   so its numbers from STREAM_PRELOADING on are 4 lower. */
enum {
    STREAM_CLOSED,
    STREAM_READING_HEADER,
#ifndef VERSION_SCPS_15096
    STREAM_LOADING_MAP,  /* from the file into the memory of the IOP */
    STREAM_CLOSING_FILE, /* before the map goes the other way, through the main memory. Nothing sets this state. */
    STREAM_SENDING_MAP,  /* from the main memory to the IOP */
    STREAM_OPENING,
#endif
    STREAM_PRELOADING, /* the first blocks and sound data */
    STREAM_READY,      /* waits for DemoStream_play */
    STREAM_STARTING,   /* the sound plays, the handlers wait until it has come to startPosition */
    STREAM_PLAYING,
    STREAM_ENDED /* the end of the file or an error */
};

enum { DEMO_STREAM_MAGIC = 0x727473 }; /* "str" */

/* The first sector of the file. */
typedef struct DemoStreamHeader {
    s32 magic;
    s32 hasMaps; /* a map for each of the five European languages follows; the older class does not read this */
    s32 duration;
    s32 unk0C;
    s32 blockCount;
    s32 bufferSize; /* enough for each block */
    s32 firstSize;  /* size of the first block */
    s32 unk1C;
    s32 audioRate;
    s32 audioChannels;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 audioSize;
} DemoStreamHeader;

/* A piece of data for one handler. The data follow; the next piece begins at the next multiple of 16 bytes. */
typedef struct DemoChunk {
    u128 key; /* the name of the handler */
    s32 time; /* in the first piece of a block: when the block begins */
    s32 size; /* of the data */
    s32 unk18[2];
} DemoChunk;

/* The data of the first piece of a block. */
typedef struct DemoBlock {
    s32 duration;
    s32 count;    /* pieces after the first one */
    s32 nextSize; /* size of the next block */
} DemoBlock;

typedef struct DemoBuffer {
    DemoChunk first;
    DemoBlock block;
} DemoBuffer;

typedef struct DemoStream {
    struct DemoStream *previous, *next; /* in the list of all streams, D_0072D440 */
    s32 state;
    s32 request;      /* number of the file request for all but the sound data; -1: none */
    s32 audioRequest; /* the same for the sound data */
    s32 file;         /* number of the open file; -1: none */
#ifndef VERSION_SCPS_15096
    s32 transfer; /* number of the DMA transfer of the map to the IOP; -1: none. The older class has no maps. */
#endif
    DemoStreamHeader *header;
#ifndef VERSION_SCPS_15096
    void *map;    /* the map for the language of the game, 0x1000 bytes; only STREAM_CLOSING_FILE uses it */
    void *iopMap; /* the same in the memory of the IOP, where the file is opened with it */
#endif
    u8 *buffer; /* one piece of memory for everything from here to workspace */
    struct AudioHeader *audioHeader;
    struct AudioWork *audioWork; /* for the sound library */
    DemoBuffer *buffers[3];
    u8 *workspace[2]; /* two sectors in front of the buffers; no use is known */
    DemoBlock *block; /* the block that is playing */
    DemoChunk *chunk; /* its next piece; 0: the block is over and the next one has not arrived */
    s32 bufferIndex;  /* the buffer of the last request */
    s32 unk54;        /* set to 0; no use is known */
    s32 nextSize;     /* size of the next block */
    s32 duration;     /* of the whole file */
    s32 time;         /* vertical blanks since the start: 59.94 in a second, or 50 */
#ifndef VERSION_SCPS_15096
    s32 scaledTime; /* the same in units of 1/59.94 s; the older class does not know 50 Hz */
#endif
    s32 unk68;       /* set from unk30 and later from unk2C of the header; no use is known */
    s32 blockTime;   /* when the block begins */
    s32 position;    /* pieces of the block that the handlers have got */
    s32 processed;   /* blocks that have arrived */
    s32 bufferCount; /* how many of the buffers are in use */
#ifdef __cplusplus
    bool hasAudio, reading;
#else
    _Bool hasAudio, reading;
#endif
    f32 volume;
    s32 startPosition; /* STREAM_STARTING ends when the sound has come to this position; 0: play at once */
#ifndef VERSION_SCPS_15096
    char path[256]; /* the older class does not keep the path */
#endif

#ifdef __cplusplus
    /* MpegDemoScene_update tests the state through functions like these. */
    bool isReady() const { return state == STREAM_READY; }
    bool isEnded() const { return state == STREAM_ENDED; }
    bool initialize(const char *path, bool large);
    void allocateBuffer();
#endif
} DemoStream;

#endif
