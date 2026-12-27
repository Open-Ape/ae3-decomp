/*
 * The queue of pictures for the IPU, the picture decoder of the PlayStation 2 (see the header). Two DMA channels serve it: 4
 * brings the packed picture, 3 takes the finished one away. Two interrupts drive it: channel 3 is ready when a picture is
 * finished, and the IPU itself after each command.
 */
#include "game/system/ipu_queue.h"

/* Registers of the hardware. */
#define IPU_CMD (*(volatile s32 *)0x10002000)       /* takes a command */
#define IPU_CTRL (*(volatile s32 *)0x10002010)      /* below 0 while the IPU works */
#define IPU_IN_FIFO (*(volatile s128 *)0x10007010)  /* data for the IPU */
#define D3_CHCR (*(volatile u32 *)0x1000B000)       /* channel 3, from the IPU: control */
#define D3_MADR (*(volatile u32 *)0x1000B010)       /* address */
#define D3_QWC (*(volatile u32 *)0x1000B020)        /* length in units of 16 bytes */
#define D4_CHCR (*(volatile s32 *)0x1000B400)       /* channel 4, to the IPU */
#define D4_MADR (*(volatile u32 *)0x1000B410)
#define D4_QWC (*(volatile u32 *)0x1000B420)

enum {
    IPU_CTRL_RESET = 0x40000000,
    IPU_CTRL_I_PICTURE = 0x01000000,    /* a picture that needs no other one */
    IPU_CTRL_START_CODE = 0x8000,       /* found a start code: the picture is at its end */

    IPU_CMD_BCLR = 0,                   /* empty the input */
    IPU_CMD_SETIQ_INTRA = 0x50000000,   /* load the quantiser table for pictures that stand alone */
    IPU_CMD_SETIQ_NON_INTRA = 0x58000000,
    IPU_CMD_SETVQ = 0x60000000,         /* load the table of 16 colours */
    IPU_CMD_SETTH = 0x90000000,         /* limits for transparent colours, here 0 */
    IPU_CMD_BDEC_INTRA_RESET = 0x0C,    /* with IPU_COMMAND_BDEC, in the highest byte: a macroblock that stands alone,
                                           begin the DC values anew */

    DMA_FROM_MEMORY = 1,
    DMA_START = 0x100,

    DMA_CHANNEL_FROM_IPU = 3,
    INTERRUPT_IPU = 8
};

extern "C" {

/* The quantiser table for pictures that stand alone, the standard one of MPEG-2, in the order of the zigzag scan. */
extern volatile s128 ipu_intraTable0, ipu_intraTable1, ipu_intraTable2, ipu_intraTable3;
/* A quarter of the table for the others: 16 everywhere. */
extern volatile s128 ipu_nonIntraTable;
/* 16 colours for the command that reduces a picture; the queue never gives that command. */
extern volatile s128 ipu_colorTable0, ipu_colorTable1;

extern IpuJob *ipuQueue_jobs;
extern u8 *ipuQueue_freeJobs;           /* numbers of the free jobs, from ipuQueue_usedCount on */
extern s32 ipuQueue_usedCount;
extern s32 ipuQueue_capacity;
extern volatile s32 ipuQueue_newest;    /* the job added last, -1: the ring is empty */
extern volatile s32 ipuQueue_current;   /* the job that runs, -1: none */
extern s32 ipuQueue_last;               /* the newest job when ipuQueue_run was called: stop after it */
extern s32 ipuQueue_dmaHandler, ipuQueue_intHandler;
extern volatile u32 ipuQueue_control;   /* IPU_CTRL and IPU_CMD of the job that runs */
extern volatile u32 ipuQueue_command;

s32 DIntr();                            /* switches interrupts off; whether they were on */
s32 EIntr();
s32 AddIntcHandler(s32 cause, s32 (*handler)(), s32 next);
s32 AddDmacHandler(s32 channel, s32 (*handler)(), s32 next);
s32 RemoveIntcHandler(s32 cause, s32 handler);
s32 RemoveDmacHandler(s32 channel, s32 handler);
s32 EnableIntc(s32 cause);
s32 EnableDmac(s32 channel);
s32 DisableIntc(s32 cause);
s32 DisableDmac(s32 channel);

static inline void waitForIpu()
{
    while (IPU_CTRL < 0) {
    }
}

/* Resets the IPU and loads its tables. */
void ipu_reset()
{
    D4_CHCR = DMA_FROM_MEMORY;
    IPU_CTRL = IPU_CTRL_RESET;
    waitForIpu();
    IPU_CMD = IPU_CMD_BCLR;
    waitForIpu();
    IPU_IN_FIFO = ipu_intraTable0;
    IPU_IN_FIFO = ipu_intraTable1;
    IPU_IN_FIFO = ipu_intraTable2;
    IPU_IN_FIFO = ipu_intraTable3;
    IPU_IN_FIFO = ipu_nonIntraTable;
    IPU_IN_FIFO = ipu_nonIntraTable;
    IPU_IN_FIFO = ipu_nonIntraTable;
    IPU_IN_FIFO = ipu_nonIntraTable;
    IPU_CMD = IPU_CMD_SETIQ_INTRA;
    waitForIpu();
    IPU_CMD = IPU_CMD_SETIQ_NON_INTRA;
    waitForIpu();
    IPU_IN_FIFO = ipu_colorTable0;
    IPU_IN_FIFO = ipu_colorTable1;
    IPU_CMD = IPU_CMD_SETVQ;
    waitForIpu();
    IPU_CMD = IPU_CMD_SETTH;
    waitForIpu();
    IPU_CTRL = IPU_CTRL_RESET;
    waitForIpu();
    IPU_CMD = IPU_CMD_BCLR;
    waitForIpu();
}

/* Takes a finished job out of the ring. Returns the one to do next, -1 if this was the last one that ipuQueue_run saw. */
s32 ipuQueue_remove(s32 index)
{
    IpuJob *jobs = ipuQueue_jobs;
    IpuJob *job = &jobs[index];
    s32 next = job->links.next;
    s32 previous = job->links.previous;
    IpuJob *after = &jobs[next];
    IpuJob *before = &jobs[previous];

    if (next == index) {
        next = -1;
        ipuQueue_newest = next;
    } else {
        /* matching device: separate link updates from the head calculation. */
        asm volatile("" ::: "t7");
        before->links.next = next;
        after->links.previous = previous;
        s32 test = ipuQueue_newest;
        s32 newest = ipuQueue_newest;
        /* matching device: if (test == index) newest = previous, without a branch and with both reads kept. */
        asm("movz %0,%1,%2" : "+r"(newest) : "r"(previous), "r"(test ^ index));
        ipuQueue_newest = newest;
    }
    job->links.previous = 255;
    job->links.next = 255;
    return ipuQueue_last == index ? -1 : next;
}

/* Gives the IPU a picture: sets both DMA channels, then the command. */
void ipuQueue_startJob(IpuJob *job)
{
    D4_CHCR = DMA_FROM_MEMORY;
    IPU_CMD = IPU_CMD_BCLR;
    waitForIpu();
    D4_MADR = job->input;
    D4_QWC = job->inputLength;
    D4_CHCR = DMA_START | DMA_FROM_MEMORY;
    ipuQueue_control = (job->pictureFlags << 16) | IPU_CTRL_I_PICTURE;
    IPU_CTRL = ipuQueue_control;
    D3_MADR = (u32)job->output;
    D3_QWC = job->outputLength;
    D3_CHCR = DMA_START;
    u32 command = job->command;
    u32 kind = command & 0xF0;
    if ((u8)kind == IPU_COMMAND_BDEC)
        ipuQueue_command = ((kind | IPU_CMD_BDEC_INTRA_RESET) << 24) | ((command & 0xF) << 16);
    else
        ipuQueue_command = (u8)kind << 24;
    IPU_CMD = ipuQueue_command;
}

/* Interrupt of DMA channel 3: the picture is finished. Goes on to the next job. */
s32 ipuQueue_onOutputDone()
{
    if (ipuQueue_current >= 0) {
        ipuQueue_current = ipuQueue_remove(ipuQueue_current);
        if (ipuQueue_current >= 0)
            ipuQueue_startJob(&ipuQueue_jobs[ipuQueue_current]);
    }
    asm volatile("sync");
    asm volatile("ei");
    return 0;
}

/* Interrupt of the IPU: a command is finished. IPU_COMMAND_BDEC decodes only one macroblock, so it is given again until the
 * picture is at its end; then the next job begins. For IPU_COMMAND_IDEC there is nothing to do. */
s32 ipuQueue_onCommandDone()
{
    if ((ipuQueue_command & 0xF0000000) == IPU_COMMAND_BDEC << 24) {
        if (IPU_CTRL & IPU_CTRL_START_CODE) {
            ipuQueue_command = 0;
            return ipuQueue_onOutputDone();
        }
        IPU_CTRL = ipuQueue_control;
        IPU_CMD = ipuQueue_command;
    }
    asm volatile("sync");
    asm volatile("ei");
    return 0;
}

void ipuQueue_init(void *memory, s32 capacity)
{
    ipuQueue_usedCount = 0;
    ipuQueue_capacity = capacity;
    ipuQueue_jobs = (IpuJob *)memory;
    ipuQueue_freeJobs = (u8 *)memory + capacity * sizeof(IpuJob);
    ipuQueue_current = -1;
    for (s32 i = 0; i < capacity; i++)
        ipuQueue_freeJobs[i] = i;
}

void ipuQueue_open()
{
    ipu_reset();
    ipuQueue_dmaHandler = AddDmacHandler(DMA_CHANNEL_FROM_IPU, ipuQueue_onOutputDone, 0);
    ipuQueue_intHandler = AddIntcHandler(INTERRUPT_IPU, ipuQueue_onCommandDone, 0);
    EnableDmac(DMA_CHANNEL_FROM_IPU);
    EnableIntc(INTERRUPT_IPU);
}

void ipuQueue_close()
{
    DisableDmac(DMA_CHANNEL_FROM_IPU);
    DisableIntc(INTERRUPT_IPU);
    RemoveDmacHandler(DMA_CHANNEL_FROM_IPU, ipuQueue_dmaHandler);
    RemoveIntcHandler(INTERRUPT_IPU, ipuQueue_intHandler);
}

s32 ipuQueue_add(u32 input, void *output, u16 inputLength, u16 outputLength, u8 command, u8 pictureFlags)
{
    s32 result = -1;

    if (ipuQueue_usedCount < ipuQueue_capacity) {
        s32 enabled = DIntr();
        u8 index = ipuQueue_freeJobs[ipuQueue_usedCount];
        IpuJob *job = &ipuQueue_jobs[index];
        job->command = command;
        job->pictureFlags = pictureFlags;
        job->input = input;
        job->output = output;
        job->inputLength = inputLength;
        job->outputLength = outputLength;
        if (ipuQueue_newest < 0) {
            job->links.previous = index;
            job->links.next = index;
        } else {
            IpuJob *jobs = ipuQueue_jobs;
            IpuJob *newest = &jobs[ipuQueue_newest];
            u8 oldest = newest->links.next;
            IpuJob *first = &jobs[oldest];
            job->links.previous = (u8)ipuQueue_newest;
            job->links.next = oldest;
            newest->links.next = index;
            first->links.previous = index;
        }
        ipuQueue_newest = index;
        ipuQueue_usedCount += 1;
        if (enabled)
            EIntr();
        result = index;
    }
    return result;
}

void ipuQueue_run()
{
    if (ipuQueue_newest < 0)
        return;
    s32 enabled = DIntr();
    if (ipuQueue_current < 0) {
        IpuJob *newest = &ipuQueue_jobs[ipuQueue_newest];
        ipuQueue_current = newest->links.next;
        ipuQueue_last = ipuQueue_newest;
        ipuQueue_startJob(&ipuQueue_jobs[ipuQueue_current]);
    }
    if (enabled)
        EIntr();
}

s32 ipuQueue_release(s32 job)
{
    s32 result = 0;

    if (ipuQueue_usedCount == 0 || job < 0 || job >= ipuQueue_capacity)
        return -1;
    s32 enabled = DIntr();
    IpuJobLinks *links = &ipuQueue_jobs[job].links;
    if (links->both == IPU_JOB_NOT_LINKED) {
        ipuQueue_usedCount--;
        ipuQueue_freeJobs[ipuQueue_usedCount] = job;
    } else {
        result = -1;
    }
    if (enabled)
        EIntr();
    return result;
}

s32 ipuQueue_isDone(s32 job)
{
    if (job < 0 || job >= ipuQueue_capacity)
        return -1;
    s32 enabled = DIntr();
    IpuJobLinks *links = &ipuQueue_jobs[job].links;
    s32 done = links->both == IPU_JOB_NOT_LINKED;
    if (enabled)
        EIntr();
    return done;
}

}
