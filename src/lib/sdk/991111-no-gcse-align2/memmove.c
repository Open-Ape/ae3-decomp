/* newlib's memmove with the SDK's 16-byte loop. */
typedef unsigned int block __attribute__((mode(TI)));
typedef unsigned int size_t;

void *memmove(void *dst0, const void *src0, size_t n)
{
    unsigned char *dst = dst0;
    const unsigned char *src = src0;

    if (src < dst) {
        /* matching device: keep the end of the source in the register
           shared with the forward block pointer. */
        register const unsigned char *limit asm("$7") = src + n;

        if (dst < limit) {
            size_t stop, end;

            /* matching device: load -1 once for both tests in the backward copy. */
            __asm__("" : "=r"(stop) : "0"(-1));
            dst += n;
            n--;
            if (n == stop)
                goto done;
            src = limit;
            end = stop;
            do {
                *--dst = *--src;
                n--;
            } while (n != end);
            return dst0;
        }
    }

    if (n >= 32 && !(((int)src | (int)dst) & 15)) {
        /* matching device: pin the block pointers so each advances in
           16-byte steps. Use -malign-loops=2 to avoid loop padding. */
        register block *d asm("$7") = (block *)dst;
        register const block *s asm("$5") = (const block *)src;
        unsigned long *wd;
        const unsigned long *ws;
        int last_pair, last_word;

        do {
            /* matching device: reuse the byte pointer register for the first load. */
            register block first asm("$3") = *s++;

            *d++ = first;
            n -= 32;
            last_pair = n < 32;
            *d++ = *s++;
        } while (!last_pair);

        wd = (unsigned long *)d;
        ws = (const unsigned long *)s;
        if (n >= 8) {
            do {
                *wd = *ws++;
                n -= 8;
                last_word = n < 8;
                /* matching device: advance the destination in the delay slot. */
                __asm__("" : : "r"(last_word));
                wd++;
            } while (!last_word);
        }
        dst = (unsigned char *)wd;
        src = (const unsigned char *)ws;
    }

    {
        size_t stop;

        n--;
        /* matching device: materialize -1 after the decrement, then copy
           it in the delay slot for use throughout the byte loop. */
        __asm__("" : "=r"(stop) : "0"(-1), "r"(n));
        if (n != stop) {
            size_t end = stop;

            do {
                *dst++ = *src++;
                n--;
            } while (n != end);
        }
    }
done:
    return dst0;
}
