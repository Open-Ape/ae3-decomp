/*
 * The memory of the C library: malloc, free and their relatives. This is Doug Lea's allocator of 2001, version 2.7.0 or 2.7.1
 * (http://gee.cs.oswego.edu/dl/html/malloc.html explains how it works), set up for the game:
 *   - alignment 16, no mapped regions, pages of 4096 bytes
 *   - all memory comes from one block of 0x270000 bytes, which dlmalloc_morecore asks the game's MemoryManager for
 *   - the public functions switch interrupts off around the real work
 * The functions with names such as mALLOc are the bodies; the names are those of the original source.
 *
 * In short: memory is divided into chunks that lie one behind the other. A free chunk is in one of the lists ("bins") for its
 * size, or it is the last one, "top". Small freed chunks go to the "fastbins" first, where they are not joined with their
 * neighbours; malloc_consolidate does that later.
 */
#include "game/system/dlmalloc_heap.h"

/*
 * A piece of memory, used or free. The user gets the address of `fd`. `previous_size` is part of the memory of the chunk before
 * as long as that one is in use, so a used chunk costs only 4 bytes.
 */
typedef struct MallocChunk {
    u32 previous_size;      /* 0x0: size of the chunk before this one, if that is free */
    u32 size;               /* 0x4: of this chunk with these 8 bytes, a multiple of 16; the lowest two bits are flags */
    struct MallocChunk *fd;        /* 0x8: next in the list of its bin; only in a free chunk */
    struct MallocChunk *bk;        /* 0xC: previous in the list of its bin; only in a free chunk */
} MallocChunk;

/* The flags in MallocChunk::size. */
enum {
    PREV_INUSE = 1,         /* the chunk before this one is in use */
    IS_MMAPPED = 2,         /* a mapped region; never set here */
    SIZE_BITS = PREV_INUSE | IS_MMAPPED
};

/* The flags in MallocState::max_fast. */
enum {
    ANYCHUNKS_BIT = 1,      /* something has been freed since the start */
    FASTCHUNKS_BIT = 2      /* something is in the fastbins */
};

enum {
    MORECORE_CONTIGUOUS_BIT = 1 /* in MallocState::morecore_properties: new memory follows the old one directly */
};

enum {
    MALLOC_ALIGNMENT = 16,
    MALLOC_ALIGN_MASK = MALLOC_ALIGNMENT - 1,
    MINSIZE = 16,           /* smallest chunk */
    NFASTBINS = 11,         /* chunks up to 96 bytes, one bin for each 8 bytes */
    NBINS = 96,             /* 32 for one size each, then 64 for ranges of sizes; bin 1 holds chunks not sorted in yet */
    MIN_LARGE_SIZE = 0x100, /* from here on a bin holds several sizes */
    BITS_PER_MAP = 32,
    MAX_FAST_SIZE = 80,     /* upper limit for M_MXFAST */
    DEFAULT_MMAP_THRESHOLD = 0x40000,
    DEFAULT_TRIM_THRESHOLD = 0x40000,
    FASTBIN_CONSOLIDATION_THRESHOLD = 0x20000, /* freeing a chunk of this size empties the fastbins */
    PAGE_SIZE = 0x1000
};

typedef struct MallocState {
    u32 max_fast;               /* 0x000: largest chunk for the fastbins, and two flags; 0: not set up yet */
    MallocChunk *fastbins[NFASTBINS]; /* 0x004: single lists */
    MallocChunk *top;           /* 0x030: the last chunk, which grows with new memory */
    MallocChunk *last_remainder; /* 0x034: what the last split of a small request left over */
    MallocChunk *bins[NBINS * 2]; /* 0x038: first and last chunk of each bin; see bin_at */
    u32 binmap[NBINS / BITS_PER_MAP + 1]; /* 0x338: one bit for each bin, 0: surely empty */
    u32 trim_threshold;         /* 0x348 */
    u32 top_pad;                /* 0x34C: what to ask dlmalloc_morecore for beyond the need */
    u32 mmap_threshold;         /* 0x350 */
    s32 n_mmaps;                /* 0x354 */
    s32 n_mmaps_max;            /* 0x358 */
    s32 max_n_mmaps;            /* 0x35C */
    u32 pagesize;               /* 0x360 */
    u32 morecore_properties;    /* 0x364 */
    u32 mmapped_mem;            /* 0x368 */
    u32 sbrked_mem;             /* 0x36C: bytes got from dlmalloc_morecore */
    u32 max_sbrked_mem;         /* 0x370 */
    u32 max_mmapped_mem;        /* 0x374 */
    u32 max_total_mem;          /* 0x378 */
} MallocState;

typedef struct FILE FILE;

/* The start of the C library's struct _reent. */
typedef struct LibraryState {
    s32 errorNumber;
    FILE *input, *output, *error;
} LibraryState;

/* The C++ function MemoryManager_allocate_dlmalloc(unsigned int). */
void *_Z31MemoryManager_allocate_dlmallocj(u32 size);

/* What dlmalloc_morecore has done; it counts the requests. */
enum {
    MORECORE_NOTHING_GIVEN,     /* the block has not been given yet */
    MORECORE_MAIN_GIVEN,        /* everything but the reserve is given */
    MORECORE_REFUSED_ALIGNMENT, /* refused the small request that follows the first one */
    MORECORE_REFUSED_ONCE,      /* the memory was full once: that request failed */
    MORECORE_RESERVE_GIVEN      /* the reserve is given too; nothing more comes */
};
extern s32 dlmalloc_morecoreStep;
extern u8 *dlmalloc_memory;
extern MallocState dlmalloc_state;
extern LibraryState *_impure_ptr;

/* Switches interrupts off; whether they were on. */
s32 DIntr(void);
s32 EIntr(void);
s32 fprintf(FILE *file, const char *format, ...);
void *memcpy(void *to, const void *from, u32 size);
void *memset(void *memory, s32 value, u32 size);

s32 largebin_index(u32 size) __attribute__((const));
void malloc_init_state(MallocState *av);
void *sYSMALLOc(u32 nb, MallocState *av);
void *mALLOc(u32 bytes);
void fREe(void *mem);
void malloc_consolidate(MallocState *av);
void *rEALLOc(void *oldmem, u32 bytes);
void *mEMALIGn(u32 alignment, u32 bytes);
void *cALLOc(u32 n, u32 elem_size);
void cFREe(void *mem);
void **iCALLOc(u32 n, u32 elem_size, void **chunks);
void **iCOMALLOc(u32 n, u32 *sizes, void **chunks);
void **iALLOc(u32 n_elements, u32 *sizes, s32 opts, void **chunks);
void *vALLOc(u32 bytes);
void *pVALLOc(u32 bytes);
s32 mTRIm(u32 pad);
u32 mUSABLe(void *mem);
MallocInfo mALLINFo(void);
void mSTATs(void);
s32 mALLOPt(s32 param_number, s32 value);

#define MORECORE_FAILURE ((char *)-1)

#define chunk2mem(p) ((void *)((u8 *)(p) + 8))
#define mem2chunk(mem) ((MallocChunk *)((u8 *)(mem) - 8))
#define chunk_at_offset(p, s) ((MallocChunk *)((u8 *)(p) + (s)))
#define chunksize(p) ((p)->size & ~SIZE_BITS)
/* the size word of the chunk that a user's address belongs to */
#define size_word(mem) (((u32 *)(mem))[-1])
/* the size of the chunk for a request: 4 bytes more, rounded up to 16 */
#define request2size(req) \
    (((req) + 4 + MALLOC_ALIGN_MASK < MINSIZE) ? MINSIZE : ((req) + 4 + MALLOC_ALIGN_MASK) & ~MALLOC_ALIGN_MASK)
/* requests so large that request2size would overflow */
#define REQUEST_OUT_OF_RANGE(req) ((req) >= (u32)(-2 * MINSIZE))
/* A bin is used as if it were a chunk of which only fd and bk exist. */
#define bin_at(m, i) ((MallocChunk *)((char *)&((m)->bins[(i) << 1]) - 8))
#define unsorted_chunks(m) bin_at(m, 1)
#define initial_top(m) unsorted_chunks(m)
#define fastbin_index(size) (((size) >> 3) - 2)

/*
 * Where the allocator gets its memory (MORECORE), in the manner of sbrk: gives `size` more bytes and returns their start, or -1
 * if there are none; with 0 it returns the present end. Really the whole block is given at the first request, except the last
 * 0x4000 bytes. When the memory is full for the first time, that request fails; at the next one the 0x4000 bytes are given,
 * whatever size was asked for (a larger request would run past the block). Probably meant as a reserve for the error message.
 */
void *dlmalloc_morecore(s32 size)
{
    void *start;
    s32 step;

    if (dlmalloc_memory == 0)
        dlmalloc_memory = (u8 *)_Z31MemoryManager_allocate_dlmallocj(0x270000);
    if (size != 0) {
        step = dlmalloc_morecoreStep;
        if (step == MORECORE_NOTHING_GIVEN) {
            start = dlmalloc_memory;
            dlmalloc_morecoreStep = MORECORE_MAIN_GIVEN;
        } else if (step == MORECORE_MAIN_GIVEN) {
            start = (void *)-1;
            dlmalloc_morecoreStep = MORECORE_REFUSED_ALIGNMENT;
        } else if (step == MORECORE_REFUSED_ALIGNMENT) {
            start = (void *)-1;
            dlmalloc_morecoreStep = MORECORE_REFUSED_ONCE;
        } else if (step == MORECORE_REFUSED_ONCE) {
            dlmalloc_morecoreStep = MORECORE_RESERVE_GIVEN;
            start = dlmalloc_memory + 0x26C000;
        } else {
            start = (void *)-1;
        }
        return start;
    }
    return dlmalloc_memory + (dlmalloc_morecoreStep < MORECORE_RESERVE_GIVEN ? 0x26C000 : 0x270000);
}

/* Called before each return of 0 for lack of memory (MALLOC_FAILURE_ACTION). Empty in the finished game. */
void dlmalloc_onFailure(void)
{
}

/* An empty function of the memory allocator that nothing calls; probably a hook that is switched off in the finished
 * game. */
/* Empty, and nothing calls it. */
void dlmalloc_doNothing(void)
{
}

void *malloc(u32 bytes)
{
    s32 enabled = DIntr();
    void *memory = mALLOc(bytes);
    if (enabled)
        EIntr();
    return memory;
}

void free(void *memory)
{
    s32 enabled = DIntr();
    fREe(memory);
    if (enabled) {
        EIntr();
        /* matching device: keeps the last call from becoming a jump. */
        asm("");
    }
}

void *realloc(void *memory, u32 bytes)
{
    s32 enabled = DIntr();
    void *result = rEALLOc(memory, bytes);
    if (enabled)
        EIntr();
    return result;
}

void *memalign(u32 alignment, u32 bytes)
{
    s32 enabled = DIntr();
    void *memory = mEMALIGn(alignment, bytes);
    if (enabled)
        EIntr();
    return memory;
}

void *valloc(u32 bytes)
{
    s32 enabled = DIntr();
    void *memory = vALLOc(bytes);
    if (enabled)
        EIntr();
    return memory;
}

void *pvalloc(u32 bytes)
{
    s32 enabled = DIntr();
    void *memory = pVALLOc(bytes);
    if (enabled)
        EIntr();
    return memory;
}

void *calloc(u32 count, u32 size)
{
    s32 enabled = DIntr();
    void *memory = cALLOc(count, size);
    if (enabled)
        EIntr();
    return memory;
}

void **independent_calloc(u32 count, u32 size, void **chunks)
{
    s32 enabled = DIntr();
    void **result = iCALLOc(count, size, chunks);
    if (enabled)
        EIntr();
    return result;
}

void **independent_comalloc(u32 count, u32 *sizes, void **chunks)
{
    s32 enabled = DIntr();
    void **result = iCOMALLOc(count, sizes, chunks);
    if (enabled)
        EIntr();
    return result;
}

void cfree(void *memory)
{
    s32 enabled = DIntr();
    cFREe(memory);
    if (enabled) {
        EIntr();
        /* matching device: keeps the last call from becoming a jump. */
        asm("");
    }
}

s32 malloc_trim(u32 pad)
{
    s32 enabled = DIntr();
    s32 result = mTRIm(pad);
    if (enabled)
        EIntr();
    return result;
}

u32 malloc_usable_size(void *memory)
{
    s32 enabled = DIntr();
    u32 size = mUSABLe(memory);
    if (enabled)
        EIntr();
    return size;
}

void malloc_stats(void)
{
    s32 enabled = DIntr();
    mSTATs();
    if (enabled) {
        EIntr();
        /* matching device: keeps the last call from becoming a jump. */
        asm("");
    }
}

MallocInfo mallinfo(void)
{
    MallocInfo info;
    MallocInfo unused; /* the stack frame of the original has room for a second one */
    s32 enabled = DIntr();
    info = mALLINFo();
    if (enabled)
        EIntr();
    return info;
}

s32 mallopt(s32 option, s32 value)
{
    s32 enabled = DIntr();
    s32 result = mALLOPt(option, value);
    if (enabled)
        EIntr();
    return result;
}

/* The bin for chunks of 0x100 bytes and more: four bins for each power of 2. The highest bit is found without a loop. */
s32 largebin_index(u32 size)
{
    u32 x = size >> 8;
    if (x > 0xFFFF)
        return NBINS - 1;
    u32 n = ((x - 0x100) >> 16) & 8;
    x <<= n;
    u32 m = ((x - 0x1000) >> 16) & 4;
    x <<= m;
    n += m;
    m = ((x - 0x4000) >> 16) & 2;
    u32 y = x << m;
    n += m;
    x = y >> 14;
    s32 e = (x & ~(y >> 15)) - n;
    s32 result = ((e + 13) << 2) + ((size >> (e + 19)) & 3);
    return result + 32;
}

/* Makes all bins empty and sets the parameters. malloc_consolidate calls it at the very first request. */
void malloc_init_state(MallocState *av)
{
    s32 i;
    for (i = 1; i < NBINS; ++i) {
        av->bins[i * 2] = av->bins[i * 2 + 1] = bin_at(av, i);
    }
    av->top_pad = 0;
    av->n_mmaps_max = 0;
    av->mmap_threshold = DEFAULT_MMAP_THRESHOLD;
    av->trim_threshold = DEFAULT_TRIM_THRESHOLD;
    av->morecore_properties |= MORECORE_CONTIGUOUS_BIT;
    av->max_fast = (av->max_fast & SIZE_BITS) | 0x50;
    av->top = initial_top(av);
    av->pagesize = PAGE_SIZE;
}

/* Gets more memory for a chunk of `nb` bytes when top is too small, and cuts the chunk from it. */
void *sYSMALLOc(u32 nb, MallocState *av)
{
    MallocChunk *old_top;
    u32 old_size;
    char *old_end;
    long size;
    char *brk;              /* start of the new memory */
    long correction;
    char *snd_brk;          /* its end, after the second request */
    u32 front_misalign;
    u32 end_misalign;
    char *aligned_brk;
    MallocChunk *p;
    MallocChunk *remainder;
    u32 remainder_size;
    u32 sum;
    u32 pagemask = av->pagesize - 1;

    /* The fastbins may hold enough: join their chunks and try again. */
    if (av->max_fast & FASTCHUNKS_BIT) {
        malloc_consolidate(av);
        return mALLOc(nb - MALLOC_ALIGN_MASK);
    }

    old_top = av->top;
    old_size = chunksize(old_top);
    old_end = (char *)old_top + old_size;

    brk = snd_brk = MORECORE_FAILURE;

    size = nb + av->top_pad + MINSIZE;
    if (av->morecore_properties & MORECORE_CONTIGUOUS_BIT)
        size -= old_size;
    size = (size + pagemask) & ~pagemask;

    if (size > 0)
        brk = (char *)dlmalloc_morecore(size);

    if (brk != MORECORE_FAILURE) {
        av->sbrked_mem += size;

        if (brk == old_end && snd_brk == MORECORE_FAILURE) {
            /* It follows the old memory directly. */
            old_top->size = (size + old_size) | PREV_INUSE;
        } else {
            front_misalign = 0;
            end_misalign = 0;
            correction = 0;
            aligned_brk = brk;

            if ((av->morecore_properties & MORECORE_CONTIGUOUS_BIT) && old_size != 0 && brk < old_end)
                av->morecore_properties &= ~MORECORE_CONTIGUOUS_BIT;

            if (av->morecore_properties & MORECORE_CONTIGUOUS_BIT) {
                if (old_size != 0)
                    av->sbrked_mem += brk - old_end;

                /* A second request brings both ends to where they belong. */
                front_misalign = (u32)(brk + 8) & MALLOC_ALIGN_MASK;
                if (front_misalign > 0) {
                    correction = MALLOC_ALIGNMENT - front_misalign;
                    /* matching device: two equal arms keep the compiler from joining the two calculations. */
                    if (old_size)
                        aligned_brk = brk + correction;
                    else
                        aligned_brk = brk + correction;
                }

                correction += old_size;
                end_misalign = (u32)(brk + size + correction);
                correction += ((end_misalign + pagemask) & ~pagemask) - end_misalign;

                snd_brk = (char *)dlmalloc_morecore(correction);

                if (snd_brk == MORECORE_FAILURE) {
                    correction = 0;
                    snd_brk = (char *)dlmalloc_morecore(0);
                    if (snd_brk != MORECORE_FAILURE)
                        av->sbrked_mem += snd_brk - brk - size;
                } else if (snd_brk < brk) {
                    snd_brk = brk + size;
                    correction = 0;
                    av->morecore_properties &= ~MORECORE_CONTIGUOUS_BIT;
                }
            } else {
                if (snd_brk == MORECORE_FAILURE) {
                    snd_brk = (char *)dlmalloc_morecore(0);
                    av->sbrked_mem += snd_brk - brk - size;
                }
            }

            if (snd_brk != MORECORE_FAILURE) {
                av->top = (MallocChunk *)aligned_brk;
                av->top->size = (snd_brk - aligned_brk + correction) | PREV_INUSE;
                av->sbrked_mem += correction;

                /* The old top does not touch the new one: close it with two tiny used chunks and free it. */
                if (old_size != 0) {
                    old_size = (old_size - 12) & ~MALLOC_ALIGN_MASK;
                    old_top->size = old_size | PREV_INUSE;
                    chunk_at_offset(old_top, old_size)->size = 4 | PREV_INUSE;
                    chunk_at_offset(old_top, old_size + 4)->size = 4 | PREV_INUSE;
                    if (old_size >= MINSIZE) {
                        u32 trim_threshold = av->trim_threshold;
                        av->trim_threshold = (u32)-1;
                        fREe(chunk2mem(old_top));
                        av->trim_threshold = trim_threshold;
                    }
                }
            }
        }

        sum = av->sbrked_mem;
        if (sum > av->max_sbrked_mem)
            av->max_sbrked_mem = sum;

        sum += av->mmapped_mem;
        if (sum > av->max_total_mem)
            av->max_total_mem = sum;

        p = av->top;
        size = chunksize(p);

        if ((u32)size >= (u32)(nb + MINSIZE)) {
            remainder_size = size - nb;
            remainder = chunk_at_offset(p, nb);
            av->top = remainder;
            p->size = nb | PREV_INUSE;
            remainder->size = remainder_size | PREV_INUSE;
            return chunk2mem(p);
        }
    }

    dlmalloc_onFailure();
    return 0;
}

/* Gives unused pages at the end back and keeps `pad` bytes. 1 if something was given back. Nothing calls it: mTRIm and fREe
 * were compiled without giving memory back. */
s32 sYSTRIm(u32 pad, MallocState *av)
{
    u32 pagesize = av->pagesize;
    s32 top_size = chunksize(av->top);
    s32 extra = ((top_size - pad - MINSIZE + (pagesize - 1)) / pagesize - 1) * pagesize;
    if (extra > 0) {
        char *current_brk = (char *)dlmalloc_morecore(0);
        if (current_brk == (char *)av->top + top_size) {
            dlmalloc_morecore(-extra);
            char *new_brk = (char *)dlmalloc_morecore(0);
            if (new_brk != MORECORE_FAILURE) {
                s32 released = current_brk - new_brk;
                if (released != 0) {
                    av->sbrked_mem -= released;
                    av->top->size = (top_size - released) | PREV_INUSE;
                    return 1;
                }
            }
        }
    }
    return 0;
}

/*
 * matching device: FIELD(p, f) is p->f, but the address of the field is calculated first, as a step of its own. BINMAP does
 * the same with an address inside of the state. The original was probably compiled in a way that did this everywhere.
 */
#define FIELD(p, f) \
    (((MallocChunk *)((char *)({ MallocChunk *chunk = (p); __typeof__(&chunk->f) address = &chunk->f; address; }) + \
                      -(s32) & ((MallocChunk *)0)->f))->f)
#define BINMAP(m, k) (((u32 *)({ (char *)(m) + 8; }))[(k) + (0x338 - 8) / 4])

#define UNSORTED_BIN 1      /* the chunks that are not sorted in yet */
#define first_in_bin(m, i) ((m)->bins[(i) * 2])
#define last_in_bin(m, i) ((m)->bins[(i) * 2 + 1])
#define next_bin(b) ((MallocChunk *)((char *)(b) + 8))
#define in_smallbin_range(size) ((u32)(size) < MIN_LARGE_SIZE)
#define smallbin_index(size) (((u32)(size)) >> 3)
#define mark_bin(m, i) (BINMAP(m, (i) >> 5) |= (1U << ((i) & 31)))
#define set_head(p, s) ((p)->size = (s))
#define set_foot(p, s) (chunk_at_offset(p, s)->previous_size = (s))
#define set_inuse_bit_at_offset(p, s) (chunk_at_offset(p, s)->size |= PREV_INUSE)

/*
 * The body of malloc. Looks for a chunk in this order: the fastbin and the small bin of exactly this size; the chunks not
 * sorted in yet, which go to their bins on the way; the best fit in the large bin; the next larger bin that has something;
 * top. A chunk that is too large is split, and the rest goes to the chunks not sorted in.
 */
void *mALLOc(u32 bytes)
{
    MallocState *av = &dlmalloc_state;
    u32 nb;                 /* size of the chunk to find */
    u32 idx;
    MallocChunk *bin;
    MallocChunk *victim;    /* the chunk under consideration */
    u32 size;
    s32 victim_index;
    MallocChunk *remainder;
    u32 remainder_size;
    u32 block;              /* word of the binmap */
    u32 bit;
    u32 map;
    MallocChunk *fwd;
    MallocChunk *bck;

    if (REQUEST_OUT_OF_RANGE(bytes)) {
        dlmalloc_onFailure();
        return 0;
    }
    nb = request2size(bytes);

    if (!(av->max_fast & ANYCHUNKS_BIT)) {
        if (av->max_fast == 0)
            malloc_consolidate(av);
        goto use_top;
    }

    if (nb <= av->max_fast) {
        MallocChunk **fb = &av->fastbins[fastbin_index(nb)];
        if ((victim = *fb) != 0) {
            *fb = victim->fd;
            return chunk2mem(victim);
        }
    }

    if (in_smallbin_range(nb)) {
        idx = smallbin_index(nb);
        bin = bin_at(av, idx);
        if ((victim = last_in_bin(av, idx)) != bin) {
            bck = victim->bk;
            FIELD(bin, bk) = bck;
            bck->fd = bin;
            set_inuse_bit_at_offset(victim, nb);
            return chunk2mem(victim);
        }
    } else {
        idx = largebin_index(nb);
        if (av->max_fast & FASTCHUNKS_BIT)
            malloc_consolidate(av);
    }

    /* The chunks that are not sorted in yet. */
    while ((victim = last_in_bin(av, UNSORTED_BIN)) != unsorted_chunks(av)) {
        bck = victim->bk;
        size = victim->size & ~SIZE_BITS;

        if (in_smallbin_range(nb) && bck == unsorted_chunks(av) && victim == av->last_remainder && size > nb + MINSIZE) {
            remainder_size = size - nb;
            remainder = chunk_at_offset(victim, nb);
            last_in_bin(av, UNSORTED_BIN) = first_in_bin(av, UNSORTED_BIN) = remainder;
            av->last_remainder = remainder;
            remainder->bk = remainder->fd = unsorted_chunks(av);
            set_head(victim, nb | PREV_INUSE);
            set_head(remainder, remainder_size | PREV_INUSE);
            set_foot(remainder, remainder_size);
            return chunk2mem(victim);
        }

        unsorted_chunks(av)->bk = bck;
        bck->fd = unsorted_chunks(av);

        if (size == nb) {
            set_inuse_bit_at_offset(victim, size);
            return chunk2mem(victim);
        }

        if (in_smallbin_range(size)) {
            victim_index = smallbin_index(size);
            bck = bin_at(av, victim_index);
            fwd = first_in_bin(av, victim_index);
        } else {
            /* A large bin is sorted, the largest chunk first. */
            victim_index = largebin_index(size);
            bck = bin_at(av, victim_index);
            fwd = first_in_bin(av, victim_index);
            if (fwd != bck) {
                if (size < bck->bk->size) {
                    fwd = bck;
                    bck = last_in_bin(av, victim_index);
                } else if (size >= MIN_LARGE_SIZE) {
                    size |= PREV_INUSE;
                    while (size < fwd->size)
                        fwd = fwd->fd;
                    bck = fwd->bk;
                }
            }
        }

        victim->bk = bck;
        victim->fd = fwd;
        fwd->bk = victim;
        bck->fd = victim;
        mark_bin(av, victim_index);
    }

    /* The large bin of this size, from the smallest chunk on. */
    if (!in_smallbin_range(nb)) {
        bin = bin_at(av, idx);
        for (victim = last_in_bin(av, idx); victim != bin; victim = victim->bk) {
            size = victim->size & ~SIZE_BITS;
            if (size >= nb) {
                remainder_size = size - nb;
                void *mem = chunk2mem(victim);
                fwd = victim->fd;
                bck = victim->bk;
                fwd->bk = bck;
                bck->fd = fwd;
                if (remainder_size < MINSIZE) {
                    set_inuse_bit_at_offset(victim, size);
                    return mem;
                } else {
                    remainder = chunk_at_offset(victim, nb);
                    last_in_bin(av, UNSORTED_BIN) = FIELD(unsorted_chunks(av), fd) = remainder;
                    remainder->bk = remainder->fd = unsorted_chunks(av);
                    set_head(victim, nb | PREV_INUSE);
                    set_head(remainder, remainder_size | PREV_INUSE);
                    set_foot(remainder, remainder_size);
                    return mem;
                }
            }
        }
    }

    /* The next larger bin that is not empty, with the help of the binmap. */
    ++idx;
    bin = bin_at(av, idx);
    block = idx >> 5;
    map = BINMAP(av, block);
    bit = 1U << (idx & 31);

    for (;;) {
        if (bit > map || bit == 0) {
            do {
                if (++block >= NBINS / BITS_PER_MAP)
                    goto use_top;
            } while ((map = BINMAP(av, block)) == 0);
            bin = bin_at(av, block << 5);
            bit = 1;
        }

        while ((bit & map) == 0) {
            bin = next_bin(bin);
            bit <<= 1;
        }

        victim = bin->bk;

        if (victim == bin) {
            BINMAP(av, block) = map &= ~bit;
            bin = next_bin(bin);
            bit <<= 1;
        } else {
            size = victim->size & ~SIZE_BITS;
            remainder_size = size - nb;
            bck = victim->bk;
            bin->bk = bck;
            bck->fd = bin;
            if (remainder_size < MINSIZE) {
                set_inuse_bit_at_offset(victim, size);
                return chunk2mem(victim);
            } else {
                remainder = chunk_at_offset(victim, nb);
                last_in_bin(av, UNSORTED_BIN) = first_in_bin(av, UNSORTED_BIN) = remainder;
                remainder->fd = remainder->bk = unsorted_chunks(av);
                if (in_smallbin_range(nb))
                    av->last_remainder = remainder;
                set_head(victim, nb | PREV_INUSE);
                set_head(remainder, remainder_size | PREV_INUSE);
                set_foot(remainder, remainder_size);
                return chunk2mem(victim);
            }
        }
    }

use_top:
    victim = av->top;
    size = victim->size & ~SIZE_BITS;
    if (size >= nb + MINSIZE) {
        remainder_size = size - nb;
        remainder = chunk_at_offset(victim, nb);
        av->top = remainder;
        set_head(victim, nb | PREV_INUSE);
        set_head(remainder, remainder_size | PREV_INUSE);
        return chunk2mem(victim);
    }
    return sYSMALLOc(nb, av);
}

/* The body of free. A small chunk goes to its fastbin; any other is joined with free neighbours and goes to the chunks not
 * sorted in yet, or becomes part of top. */
void fREe(void *mem)
{
    MallocState *av = &dlmalloc_state;
    MallocChunk *p;
    u32 head;
    u32 size;
    MallocChunk **fb;
    MallocChunk *nextchunk;
    u32 nextsize;
    u32 prevsize;
    s32 nextinuse;
    MallocChunk *fwd;

    if (mem != 0) {
        p = mem2chunk(mem);
        head = size_word(mem);
        size = head & ~SIZE_BITS;

        if (size <= av->max_fast) {
            av->max_fast |= ANYCHUNKS_BIT | FASTCHUNKS_BIT;
            fb = &av->fastbins[fastbin_index(size)];
            *(MallocChunk **)mem = *fb;
            *fb = p;
        } else if (!(head & IS_MMAPPED)) {
            av->max_fast |= ANYCHUNKS_BIT;
            nextchunk = chunk_at_offset(p, size);
            nextsize = chunksize(nextchunk);

            if (!(size_word(mem) & PREV_INUSE)) {
                MallocChunk *bck;
                prevsize = ((u32 *)mem)[-2];
                p = (MallocChunk *)((u8 *)p - prevsize);
                size += prevsize;
                fwd = p->fd;
                bck = p->bk;
                fwd->bk = bck;
                bck->fd = fwd;
            }

            if (nextchunk != av->top) {
                nextinuse = chunk_at_offset(nextchunk, nextsize)->size & PREV_INUSE;
                nextchunk->size = nextsize;
                if (!nextinuse) {
                    MallocChunk *bck;
                    fwd = nextchunk->fd;
                    bck = nextchunk->bk;
                    fwd->bk = bck;
                    bck->fd = fwd;
                    size += nextsize;
                }
                fwd = unsorted_chunks(av)->fd;
                p->bk = unsorted_chunks(av);
                p->fd = fwd;
                fwd->bk = p;
                p->size = size | PREV_INUSE;
                unsorted_chunks(av)->fd = p;
                chunk_at_offset(p, size)->previous_size = size;
            } else {
                size += nextsize;
                av->top = p;
                p->size = size | PREV_INUSE;
            }

            if (size >= FASTBIN_CONSOLIDATION_THRESHOLD) {
                if (av->max_fast & FASTCHUNKS_BIT)
                    malloc_consolidate(av);
            }
        }
    }
}

/* Empties the fastbins: joins each chunk with its free neighbours and puts it to the chunks not sorted in yet. The first call
 * of all sets the allocator up instead. */
void malloc_consolidate(MallocState *av)
{
    MallocChunk **fb;
    MallocChunk **maxfb;
    MallocChunk *p;
    MallocChunk *nextp;
    MallocChunk *unsorted_bin;
    MallocChunk *first_unsorted;
    MallocChunk *nextchunk;
    u32 size;
    u32 nextsize;
    u32 prevsize;
    s32 nextinuse;
    MallocChunk *bck;
    MallocChunk *fwd;

    if (av->max_fast != 0) {
        av->max_fast &= ~FASTCHUNKS_BIT;
        unsorted_bin = unsorted_chunks(av);
        maxfb = &av->fastbins[fastbin_index(av->max_fast)];
        fb = &av->fastbins[0];
        do {
            if ((p = *fb) != 0) {
                *fb = 0;
                do {
                    nextp = p->fd;
                    size = p->size & ~PREV_INUSE;
                    nextchunk = chunk_at_offset(p, size);
                    nextsize = chunksize(nextchunk);
                    if (!(p->size & PREV_INUSE)) {
                        prevsize = p->previous_size;
                        size += prevsize;
                        p = (MallocChunk *)((u8 *)p - prevsize);
                        fwd = p->fd;
                        bck = p->bk;
                        fwd->bk = bck;
                        bck->fd = fwd;
                    }
                    if (nextchunk != av->top) {
                        nextinuse = chunk_at_offset(nextchunk, nextsize)->size & PREV_INUSE;
                        nextchunk->size = nextsize;
                        if (!nextinuse) {
                            size += nextsize;
                            fwd = nextchunk->fd;
                            bck = nextchunk->bk;
                            fwd->bk = bck;
                            bck->fd = fwd;
                        }
                        first_unsorted = unsorted_bin->fd;
                        unsorted_bin->fd = p;
                        first_unsorted->bk = p;
                        p->size = size | PREV_INUSE;
                        p->bk = unsorted_bin;
                        p->fd = first_unsorted;
                        chunk_at_offset(p, size)->previous_size = size;
                    } else {
                        size += nextsize;
                        p->size = size | PREV_INUSE;
                        av->top = p;
                    }
                } while ((p = nextp) != 0);
            }
        } while (fb++ != maxfb);
    } else {
        malloc_init_state(av);
    }
}

/* The body of realloc. Stays in place if the chunk is large enough or can grow into top or a free neighbour; otherwise it
 * moves. What is too much is freed. */
void *rEALLOc(void *oldmem, u32 bytes)
{
    MallocState *av = &dlmalloc_state;
    u32 nb;
    MallocChunk *oldp;
    u32 oldsize;
    MallocChunk *newp;
    u32 newsize;
    void *newmem;
    MallocChunk *next;
    MallocChunk *remainder;
    u32 remainder_size;
    MallocChunk *bck;
    MallocChunk *fwd;
    u32 copysize;
    u32 ncopies;
    u32 *s;
    u32 *d;
    void *result;

    if (oldmem == 0)
        return mALLOc(bytes);

    if (REQUEST_OUT_OF_RANGE(bytes))
        goto fail;
    nb = request2size(bytes);

    oldp = mem2chunk(oldmem);
    oldsize = size_word(oldmem) & ~SIZE_BITS;

    if (size_word(oldmem) & IS_MMAPPED)
        goto fail;

    if (oldsize >= nb) {
        newp = oldp;
        newsize = oldsize;
    } else {
        next = chunk_at_offset(oldp, oldsize);
        if (next == av->top && (newsize = oldsize + chunksize(next)) >= nb + MINSIZE) {
            size_word(oldmem) = (size_word(oldmem) & PREV_INUSE) | nb;
            av->top = chunk_at_offset(oldp, nb);
            av->top->size = (newsize - nb) | PREV_INUSE;
            result = oldmem;
            goto out;
        } else if (next != av->top && !(chunk_at_offset(next, next->size & ~PREV_INUSE)->size & PREV_INUSE) &&
                   (newsize = oldsize + chunksize(next)) >= nb) {
            newp = oldp;
            fwd = next->fd;
            bck = next->bk;
            fwd->bk = bck;
            bck->fd = fwd;
        } else {
            newmem = mALLOc(nb - MALLOC_ALIGN_MASK);
            if (newmem == 0) {
                result = 0;
                goto out;
            }
            newp = mem2chunk(newmem);
            newsize = size_word(newmem) & ~SIZE_BITS;
            if (newp == next) {
                /* The new chunk is the neighbour: nothing has to move after all. */
                newsize += oldsize;
                newp = oldp;
            } else {
                copysize = oldsize - 4;
                s = (u32 *)oldmem;
                d = (u32 *)newmem;
                ncopies = copysize / 4;
                if (ncopies > 9) {
                    memcpy(d, s, copysize);
                } else {
                    d[0] = s[0];
                    d[1] = s[1];
                    d[2] = s[2];
                    if (ncopies > 4) {
                        d[3] = s[3];
                        d[4] = s[4];
                        if (ncopies > 6) {
                            d[5] = s[5];
                            d[6] = s[6];
                            if (ncopies > 8) {
                                d[7] = s[7];
                                d[8] = s[8];
                            }
                        }
                    }
                }
                fREe(oldmem);
                result = chunk2mem(newp);
                goto out;
            }
        }
    }

    remainder_size = newsize - nb;
    if (remainder_size < MINSIZE) {
        newp->size = (newp->size & PREV_INUSE) | newsize;
        chunk_at_offset(newp, newsize)->size |= PREV_INUSE;
    } else {
        remainder = chunk_at_offset(newp, nb);
        newp->size = (newp->size & PREV_INUSE) | nb;
        remainder->size = remainder_size | PREV_INUSE;
        chunk_at_offset(remainder, remainder_size)->size |= PREV_INUSE;
        fREe(chunk2mem(remainder));
    }
    result = chunk2mem(newp);
    goto out;

fail:
    dlmalloc_onFailure();
    result = 0;
out:
    return result;
}

/* The body of memalign: takes a chunk that is large enough for every case and frees what lies before and behind. */
void *mEMALIGn(u32 alignment, u32 bytes)
{
    u32 nb;
    char *m;
    MallocChunk *p;
    char *brk;              /* the chunk at the first aligned address */
    MallocChunk *newp;
    u32 newsize;
    u32 leadsize;
    MallocChunk *remainder;
    u32 remainder_size;
    u32 size;

    if (alignment <= MALLOC_ALIGNMENT)
        return mALLOc(bytes);
    if (alignment < MINSIZE)
        alignment = MINSIZE;
    if ((alignment & (alignment - 1)) != 0) {
        u32 power = MALLOC_ALIGNMENT * 2;
        while (power < alignment)
            power <<= 1;
        alignment = power;
    }
    if (REQUEST_OUT_OF_RANGE(bytes)) {
        dlmalloc_onFailure();
        return 0;
    }
    nb = request2size(bytes);
    m = (char *)mALLOc(nb + alignment + MINSIZE);
    if (m == 0)
        return 0;
    p = mem2chunk(m);
    if (((u32)m % alignment) != 0) {
        brk = (char *)(((u32)(m + alignment - 1) & -alignment) - 8);
        if ((u32)(brk - (char *)p) < MINSIZE)
            brk += alignment;
        newp = (MallocChunk *)brk;
        leadsize = brk - (char *)p;
        newsize = (size_word(m) & ~SIZE_BITS) - leadsize;
        if (size_word(m) & IS_MMAPPED) {
            newp->previous_size = p->previous_size + leadsize;
            newp->size = newsize | IS_MMAPPED;
            return chunk2mem(newp);
        }
        newp->size = newsize | PREV_INUSE;
        chunk_at_offset(newp, newsize)->size |= PREV_INUSE;
        size_word(m) = (size_word(m) & PREV_INUSE) | leadsize;
        fREe(m);
        p = newp;
    }
    if (!(p->size & IS_MMAPPED)) {
        size = chunksize(p);
        if (size > nb + MINSIZE) {
            remainder_size = size - nb;
            remainder = chunk_at_offset(p, nb);
            remainder->size = remainder_size | PREV_INUSE;
            p->size = (p->size & PREV_INUSE) | nb;
            fREe(chunk2mem(remainder));
        }
    }
    return chunk2mem(p);
}

/* The body of calloc. */
void *cALLOc(u32 n, u32 elem_size)
{
    void *mem = mALLOc(n * elem_size);
    if (mem != 0) {
        u32 *d = (u32 *)mem;
        u32 size = size_word(d);
        u32 clearsize;
        if (!(size & IS_MMAPPED)) {
            clearsize = (size & ~SIZE_BITS) - 4;
            u32 nclears = clearsize / 4;
            if (nclears > 9) {
                memset(d, 0, clearsize);
            } else {
                d[0] = 0;
                d[1] = 0;
                d[2] = 0;
                if (nclears > 4) {
                    d[3] = 0;
                    d[4] = 0;
                    if (nclears > 6) {
                        d[5] = 0;
                        d[6] = 0;
                        if (nclears > 8) {
                            d[7] = 0;
                            d[8] = 0;
                        }
                    }
                }
            }
        } else {
            clearsize = (size & ~SIZE_BITS) - 8;
            memset(d, 0, clearsize);
        }
    }
    return mem;
}

void cFREe(void *mem)
{
    fREe(mem);
}

/* The options of iALLOc. */
enum {
    IALLOC_SAME_SIZE = 1,   /* sizes[0] is for all elements */
    IALLOC_CLEAR = 2
};

void **iCALLOc(u32 n, u32 elem_size, void **chunks)
{
    u32 size = elem_size;
    return iALLOc(n, &size, IALLOC_SAME_SIZE | IALLOC_CLEAR, chunks);
}

void **iCOMALLOc(u32 n, u32 *sizes, void **chunks)
{
    return iALLOc(n, sizes, 0, chunks);
}

/* Several elements from one chunk that is then divided, so that each can be freed by itself. Returns the array of their
 * addresses: `chunks`, or if that is 0 another piece of the same memory. */
void **iALLOc(u32 n_elements, u32 *sizes, s32 opts, void **chunks)
{
    MallocState *av = &dlmalloc_state;
    u32 element_size;
    u32 contents_size;
    u32 array_size;
    void *mem;
    MallocChunk *p;
    u32 remainder_size;
    void **marray;
    MallocChunk *array_chunk;
    s32 mmx;
    u32 size;
    u32 i;

    if (av->max_fast == 0)
        malloc_consolidate(av);

    if (chunks != 0) {
        if (n_elements == 0)
            return chunks;
        marray = chunks;
        array_size = 0;
    } else {
        if (n_elements == 0)
            return (void **)mALLOc(0);
        marray = 0;
        array_size = request2size(n_elements * sizeof(void *));
    }

    if (opts & IALLOC_SAME_SIZE) {
        element_size = request2size(*sizes);
        contents_size = n_elements * element_size;
    } else {
        element_size = 0;
        contents_size = 0;
        for (i = 0; i != n_elements; ++i)
            contents_size += request2size(sizes[i]);
    }

    size = contents_size + array_size - MALLOC_ALIGN_MASK;

    /* No mapped region, which could not be divided. */
    mmx = av->n_mmaps_max;
    av->n_mmaps_max = 0;
    mem = mALLOc(size);
    av->n_mmaps_max = mmx;
    if (mem == 0)
        return 0;

    p = mem2chunk(mem);
    remainder_size = size_word(mem) & ~SIZE_BITS;

    if (opts & IALLOC_CLEAR)
        memset(mem, 0, remainder_size - 4 - array_size);

    if (marray == 0) {
        array_chunk = chunk_at_offset(p, contents_size);
        marray = (void **)chunk2mem(array_chunk);
        array_chunk->size = (remainder_size - contents_size) | PREV_INUSE;
        remainder_size = contents_size;
    }

    for (i = 0;; ++i) {
        marray[i] = chunk2mem(p);
        if (i != n_elements - 1) {
            if (element_size != 0)
                size = element_size;
            else
                size = request2size(sizes[i]);
            remainder_size -= size;
            p->size = size | PREV_INUSE;
            p = chunk_at_offset(p, size);
        } else {
            p->size = remainder_size | PREV_INUSE;
            break;
        }
    }
    return marray;
}

void *vALLOc(u32 bytes)
{
    MallocState *av = &dlmalloc_state;
    if (av->max_fast == 0)
        malloc_consolidate(av);
    return mEMALIGn(av->pagesize, bytes);
}

void *pVALLOc(u32 bytes)
{
    MallocState *av = &dlmalloc_state;
    if (av->max_fast == 0)
        malloc_consolidate(av);
    u32 pagesize = av->pagesize;
    return mEMALIGn(pagesize, (bytes + pagesize - 1) & -pagesize);
}

/* The body of malloc_trim. Gives nothing back, it only joins the chunks of the fastbins. */
s32 mTRIm(u32 pad)
{
    malloc_consolidate(&dlmalloc_state);
    return 0;
}

/* The body of malloc_usable_size: what the user may write to at this address, 0 if it is free. */
u32 mUSABLe(void *mem)
{
    if (mem != 0) {
        MallocChunk *p = mem2chunk(mem);
        u32 size = size_word(mem);
        if (size & IS_MMAPPED)
            return (size & ~SIZE_BITS) - 8;
        if (chunk_at_offset(p, size & ~PREV_INUSE)->size & PREV_INUSE)
            return (size & ~SIZE_BITS) - 4;
    }
    return 0;
}

/* The body of mallinfo: goes through all bins and counts. */
MallocInfo mALLINFo(void)
{
    MallocState *av = &dlmalloc_state;
    MallocInfo mi;
    u32 i;
    MallocChunk *b;
    MallocChunk *p;
    u32 avail;
    u32 fastavail;
    s32 nblocks;
    s32 nfastblocks;

    if (av->top == 0)
        malloc_consolidate(av);

    avail = chunksize(av->top);
    nblocks = 1;

    nfastblocks = 0;
    fastavail = 0;

    /* matching device: a loop with goto; in a for loop the compiler would step an address instead of the index. */
    i = 0;
next_fastbin:
    for (p = *(MallocChunk **)((char *)av + (i << 2) + 4); p != 0; p = p->fd) {
        ++nfastblocks;
        fastavail += chunksize(p);
    }
    if (++i < NFASTBINS)
        goto next_fastbin;

    avail += fastavail;

    for (i = 1; i < NBINS; ++i) {
        b = bin_at(av, i);
        for (p = av->bins[(i << 1) + 1]; p != b; p = p->bk) {
            ++nblocks;
            avail += chunksize(p);
        }
    }

    mi.smblks = nfastblocks;
    mi.ordblks = nblocks;
    mi.fordblks = avail;
    mi.uordblks = av->sbrked_mem - avail;
    mi.arena = av->sbrked_mem;
    mi.hblks = av->n_mmaps;
    mi.hblkhd = av->mmapped_mem;
    mi.fsmblks = fastavail;
    mi.keepcost = chunksize(av->top);
    mi.usmblks = av->max_total_mem;
    return mi;
}

/* The body of malloc_stats: prints three numbers to the error output. */
void mSTATs(void)
{
    MallocInfo info = mALLINFo();
    fprintf(_impure_ptr->error, "max system bytes = %10u\n", info.usmblks);
    fprintf(_impure_ptr->error, "system bytes     = %10u\n", info.arena + info.hblkhd);
    fprintf(_impure_ptr->error, "in use bytes     = %10u\n", info.uordblks + info.hblkhd);
}

/* The body of mallopt: sets one of the parameters. 1 if it was accepted. */
s32 mALLOPt(s32 param_number, s32 value)
{
    MallocState *av = &dlmalloc_state;

    malloc_consolidate(av);
    switch (param_number) {
    case M_MXFAST:
        if ((u32)value <= MAX_FAST_SIZE) {
            av->max_fast = ((u32)value == 0 ? 8 : request2size((u32)value)) | (av->max_fast & SIZE_BITS);
            return 1;
        }
        return 0;
    case M_TRIM_THRESHOLD:
        av->trim_threshold = value;
        return 1;
    case M_TOP_PAD:
        av->top_pad = value;
        return 1;
    case M_MMAP_THRESHOLD:
        av->mmap_threshold = value;
        return 1;
    case M_MMAP_MAX:
        if (value != 0)
            return 0;
        av->n_mmaps_max = value;
        return 1;
    default:
        return 0;
    }
}
