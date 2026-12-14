/* matching device: x2.96 assembler with the x2.9-991111 compiler; volatile globals */
#include "common.h"

typedef struct SpuBlock {
    u32 address, size;
    struct SpuBlock *next;
} SpuBlock;

enum {
    SPU_RAM_START = 0x5010,
    SPU_RAM_RESERVED_END = 0x1c0000,
    SPU_RAM_END = 0x200000
};

extern SpuBlock *blocks __asm__("D_0069E348");
extern SpuBlock *first __asm__("D_0069E34C");
extern SpuBlock *last __asm__("D_0069E350");
extern volatile int capacity __asm__("D_0069E354");
extern volatile int fullRam __asm__("D_0069E358");
extern volatile u32 freeBytes __asm__("D_0069E35C");
extern volatile u32 endAddress __asm__("D_0069E360");
extern SpuBlock freeRegion __asm__("D_0069E368");
void bzero(void *, unsigned);

int sceSpu2MemInit(SpuBlock *storage, int count, int useFullRam)
{
    unsigned size;

    capacity = count + 1;
    fullRam = useFullRam;
    if (!storage)
        return -1;

    blocks = storage;
    bzero(blocks, capacity * sizeof(*blocks));

    blocks[0].address = 0x80000000u | SPU_RAM_START;
    endAddress = SPU_RAM_RESERVED_END;
    size = SPU_RAM_RESERVED_END - SPU_RAM_START;
    if (fullRam) {
        endAddress = SPU_RAM_END;
        size = SPU_RAM_END - SPU_RAM_START;
    }

    blocks[0].size = size;
    freeBytes = size;
    blocks[0].next = 0;
    first = blocks;
    last = &blocks[capacity - 1];
    freeRegion.size = size;
    freeRegion.address = SPU_RAM_START;
    return 0;
}

int sceSpu2MemQuit(void)
{
    bzero(blocks, capacity * sizeof(*blocks));
    last = 0;
    first = 0;
    return 0;
}
