#include "common.h"

#define D4_QWC_MASK (*(volatile s32 *)0x1000B400)
#define IPU_CMD (*(volatile s32 *)0x10002000)
#define IPU_CTRL (*(volatile s32 *)0x10002010)
#define IPU_IN_FIFO (*(volatile s128 *)0x10007010)

/* Command data for the input FIFO. */
extern volatile s128 D_0062EBB0;
extern volatile s128 D_0062EBC0;
extern volatile s128 D_0062EBD0;
extern volatile s128 D_0062EBE0;
extern volatile s128 D_0062EBF0;
extern volatile s128 D_0062EC00;
extern volatile s128 D_0062EC10;

/* Resets the image decoder and loads its default tables through the input FIFO. */
void func_00100BEC(void) {
    D4_QWC_MASK = 1;
    IPU_CTRL = 0x40000000;
    while (IPU_CTRL < 0) {
    }
    IPU_CMD = 0;
    while (IPU_CTRL < 0) {
    }
    IPU_IN_FIFO = D_0062EBB0;
    IPU_IN_FIFO = D_0062EBC0;
    IPU_IN_FIFO = D_0062EBD0;
    IPU_IN_FIFO = D_0062EBE0;
    IPU_IN_FIFO = D_0062EBF0;
    IPU_IN_FIFO = D_0062EBF0;
    IPU_IN_FIFO = D_0062EBF0;
    IPU_IN_FIFO = D_0062EBF0;
    IPU_CMD = 0x50000000;
    while (IPU_CTRL < 0) {
    }
    IPU_CMD = 0x58000000;
    while (IPU_CTRL < 0) {
    }
    IPU_IN_FIFO = D_0062EC00;
    IPU_IN_FIFO = D_0062EC10;
    IPU_CMD = 0x60000000;
    while (IPU_CTRL < 0) {
    }
    IPU_CMD = 0x90000000;
    while (IPU_CTRL < 0) {
    }
    IPU_CTRL = 0x40000000;
    while (IPU_CTRL < 0) {
    }
    IPU_CMD = 0;
    while (IPU_CTRL < 0) {
    }
}
