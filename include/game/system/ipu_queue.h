#ifndef GAME_SYSTEM_IPU_QUEUE_H
#define GAME_SYSTEM_IPU_QUEUE_H

#include "common.h"

/*
 * A queue of pictures for the IPU, the picture decoder of the PlayStation 2. IpicStream puts the packed
 * pictures of the films into it, Ipicture single ones; main starts it once a frame, and the interrupts do the rest: when a picture is ready, the
 * next one begins.
 *
 * The life of a job: ipuQueue_add takes a free one and links it into the ring of waiting jobs; ipuQueue_run lets the IPU work
 * through the ring; a finished job leaves the ring, and ipuQueue_isDone answers 1; ipuQueue_release makes it free again.
 */

/* How a picture is decoded; the upper half of IpuJob::command. */
enum {
    IPU_COMMAND_IDEC = 0x10,    /* a whole picture to 32-bit colours */
    IPU_COMMAND_BDEC = 0x20     /* macroblock by macroblock to brightness and colour, 16 bits each; the lower half is the
                                   quantiser step for the start */
};

union IpuJobLinks {
    struct {
        u8 previous;        /* number of the job added before this one; of the last one for the first */
        u8 next;            /* number of the job added after this one; of the first one for the last */
    };
    u16 both;               /* IPU_JOB_NOT_LINKED: finished */
};

enum { IPU_JOB_NOT_LINKED = 0xFFFF };

struct IpuJob {
    IpuJobLinks links;      /* 0x0 */
    u8 command;             /* 0x2: IPU_COMMAND_... */
    u8 pictureFlags;        /* 0x3: bits 16 to 23 of IPU_CTRL: precision of the DC values, scan order, tables, MPEG-1 */
    u16 inputLength;        /* 0x4: in units of 16 bytes */
    u16 outputLength;       /* 0x6: in units of 16 bytes */
    u32 input;              /* 0x8: address of the packed picture */
    void *output;           /* 0xC: address for the finished picture */
};

extern "C" {

/* Sets the memory for `capacity` jobs: 17 bytes for each, 16 for the job and 1 for the list of free ones. */
void ipuQueue_init(void *memory, s32 capacity);

/* Reset the IPU and install the interrupt handlers, and remove them again. MovieSystem counts its users and calls them for
 * the first and the last one. */
void ipuQueue_open();
void ipuQueue_close();

/* Puts a picture into the queue. Returns the number of the job, -1 if all are taken. */
s32 ipuQueue_add(u32 input, void *output, u16 inputLength, u16 outputLength, u8 command, u8 pictureFlags);

/* Starts the queue if it stands still and has something to do. What is added later has to wait for the next call. Besides main,
 * IpicStream and Ipicture call it when they end and still wait for a picture. */
void ipuQueue_run();

/* 1 if the job is finished, 0 if it waits or runs, -1 for a number that does not exist. */
s32 ipuQueue_isDone(s32 job);

/* Makes a finished job free again. 0, or -1 if it is not finished or does not exist. */
s32 ipuQueue_release(s32 job);

}

#endif
