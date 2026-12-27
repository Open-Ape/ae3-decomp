typedef unsigned int size_t;
struct _reent;

typedef struct malloc_chunk {
    size_t prev_size;
    size_t size;
    struct malloc_chunk *fd;
    struct malloc_chunk *bk;
} *mchunkptr;
typedef struct malloc_chunk *mbinptr;

extern mbinptr __malloc_av_[];
struct mallinfo { int arena; int ordblks; int smblks; int hblks; int hblkhd; int usmblks; int fsmblks; int uordblks; int fordblks; int keepcost; };
extern unsigned long __malloc_top_pad;
extern char *__malloc_sbrk_base;
extern unsigned long D_006A1730;
extern unsigned long D_006A1738;
extern struct mallinfo __malloc_current_mallinfo;

#define av_ __malloc_av_
#define sbrk_top_pad __malloc_top_pad
#define sbrk_base __malloc_sbrk_base
#define max_sbrked_mem D_006A1730
#define max_total_mem D_006A1738
#define sbrked_mem (__malloc_current_mallinfo.arena)

void _free_r(struct _reent *, void *);
void *_sbrk_r(struct _reent *, int);

#define SIZE_SZ 4
#define MALLOC_ALIGNMENT 16
#define MALLOC_ALIGN_MASK 15
#define MINSIZE 16
#define PREV_INUSE 1
#define bin_at(i) ((mbinptr)((char *)&(av_[2 * (i) + 2]) - 2 * SIZE_SZ))
#define top (bin_at(0)->fd)
#define initial_top ((mchunkptr)(bin_at(0)))
#define chunksize(p) ((p)->size & ~3)
#define chunk2mem(p) ((void *)((char *)(p) + 2 * SIZE_SZ))
#define set_head(p, s) ((p)->size = (s))
#define set_head_size(p, s) ((p)->size = (((p)->size & PREV_INUSE) | (s)))
#define chunk_at_offset(p, s) ((mchunkptr)(((char *)(p)) + (s)))

void malloc_extend_top(struct _reent *reent_ptr, size_t nb)
{
    char *brk;
    size_t front_misalign;
    size_t correction;
    char *new_brk;
    size_t top_size;

    mchunkptr old_top = top;
    size_t old_top_size = chunksize(old_top);
    char *old_end = (char *)(chunk_at_offset(old_top, old_top_size));

    size_t sbrk_size = nb + sbrk_top_pad + MINSIZE;
    unsigned long pagesz = 4096;

    if (sbrk_base != (char *)(-1))
        sbrk_size = (sbrk_size + (pagesz - 1)) & ~(pagesz - 1);

    brk = (char *)_sbrk_r(reent_ptr, sbrk_size);

    if (brk == (char *)(-1) || (brk < old_end && old_top != initial_top))
        return;

    sbrked_mem += sbrk_size;

    if (brk == old_end && ((unsigned long)old_end & (pagesz - 1)) == 0) {
        top_size = sbrk_size + old_top_size;
        set_head(top, top_size | PREV_INUSE);
    } else {
        if (sbrk_base == (char *)(-1))
            sbrk_base = brk;
        else
            sbrked_mem += brk - (char *)old_end;

        front_misalign = (unsigned long)chunk2mem(brk) & MALLOC_ALIGN_MASK;
        if (front_misalign > 0) {
            correction = (MALLOC_ALIGNMENT) - front_misalign;
            brk += correction;
        } else
            correction = 0;

        correction += pagesz - ((unsigned long)(brk + sbrk_size) & (pagesz - 1));

        new_brk = (char *)_sbrk_r(reent_ptr, correction);
        if (new_brk == (char *)(-1)) {
            correction = 0;
            new_brk = brk;
        }
        sbrked_mem += correction;

        top = (mchunkptr)brk;
        top_size = new_brk - brk + correction;
        set_head(top, top_size | PREV_INUSE);

        if (old_top != initial_top) {
            if (old_top_size < MINSIZE) {
                set_head(top, PREV_INUSE);
                return;
            }
            old_top_size = (old_top_size - 3 * SIZE_SZ) & ~MALLOC_ALIGN_MASK;
            set_head_size(old_top, old_top_size);
            chunk_at_offset(old_top, old_top_size)->size = SIZE_SZ | PREV_INUSE;
            chunk_at_offset(old_top, old_top_size + SIZE_SZ)->size = SIZE_SZ | PREV_INUSE;
            if (old_top_size >= MINSIZE)
                _free_r(reent_ptr, chunk2mem(old_top));
        }
    }

    if ((unsigned long)sbrked_mem > (unsigned long)max_sbrked_mem)
        max_sbrked_mem = sbrked_mem;
    if ((unsigned long)(sbrked_mem) > (unsigned long)max_total_mem)
        max_total_mem = sbrked_mem;
}
