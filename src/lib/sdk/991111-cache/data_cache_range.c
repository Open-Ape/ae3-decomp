/* matching device: -malign-loops=2 with the x030926 assembler; asm body (sync/cache loop), register pins */
/* EE data-cache index operations. The low address bit selects the way. */
#define READ_TAG(way, index, tag)                                             \
    __asm__ volatile(".set push\n\t.set noreorder\n\t"                         \
                     "sync\n\tcache 0x10," #way "(%1)\n\tsync\n\t"             \
                     "mfc0 %0,$28\n\t.set pop"                                \
                     : "=r"(tag) : "r"(index) : "memory")

#define VISIT_WAY(way, op)                                                    \
    do {                                                                      \
        unsigned tag;                                                         \
        register unsigned below __asm__("$2");                                \
        register unsigned above __asm__("$3");                                \
        READ_TAG(way, index, tag);                                            \
        tag = (tag & page_mask) + index;                                      \
        above = end < tag;                                                    \
        __asm__("" : "+r"(above));                                            \
        below = tag < start;                                                  \
        __asm__("" : "+r"(below), "+r"(above));                               \
        if (!below && !above)                                                 \
            __asm__ volatile("sync\n\tcache " #op "," #way "(%0)\n\tsync"     \
                             : : "r"(index) : "memory");                      \
    } while (0)

#define CACHE_RANGE(name, op)                                                 \
    void name(unsigned start, unsigned end)                                   \
    {                                                                         \
        register int index __asm__("$6") = 0;                                 \
        register unsigned page_mask __asm__("$7") = 0xfffff000u;              \
        __asm__ volatile(".p2align 3" : : "r"(index), "r"(page_mask));        \
        do {                                                                  \
            VISIT_WAY(0, op);                                                 \
            VISIT_WAY(1, op);                                                 \
            __asm__ volatile("sync" : : : "memory");                          \
            index += 64;                                                      \
        } while (index < 4096);                                               \
    }

CACHE_RANGE(_sceSDC, 0x14) /* Index writeback and invalidate. */
CACHE_RANGE(_sceIDC, 0x16) /* Index invalidate. */
