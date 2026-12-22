/* newlib's memset with the SDK's 16-byte loop: 32 bytes at a time when the area is 16-byte aligned, then 8 bytes at a
   time, then byte by byte. */
typedef unsigned int block __attribute__((mode(TI)));
typedef unsigned int size_t;

void *memset(void *m, int c, size_t n)
{
    char *s = (char *)m;

    if (!(n < 8) && !((int)m & 15)) {
        /* matching device: fixed registers for the byte, the pattern and the length test. */
        unsigned long *a = (unsigned long *)m;
        register unsigned long ch asm("$9");
        register unsigned long pair asm("$8");
        register unsigned long word asm("$3");
        register int small asm("$10");
        int last;

        /* matching device: an empty asm that uses a value keeps its computation before this point. */
        __asm__("" : : "r"(a));
        ch = c & 0xff;
        small = n < 32;
        pair = ch;
        __asm__("" : "=r"(pair) : "0"(pair), "r"(small));
        word = pair << 8;
        pair = word | ch;
        /* matching device: this compiler has no C form for the instruction that repeats a halfword. */
        __asm__("pcpyh %0,%1" : "=r"(word) : "r"(pair));
        if (!small) {
            register block pattern asm("$8");

            /* matching device: likewise for doubling a 64-bit value into 128 bits. */
            __asm__("pcpyld %0,%1,%1" : "=r"(pattern) : "r"(word));
            do {
                *(block *)a = pattern;
                n -= 32;
                a += 2;
                last = n < 32;
                *(block *)a = pattern;
                /* matching device: the pointer advances in the branch delay slot. */
                __asm__("" : : "r"(last));
                a += 2;
            } while (!last);
        }
        last = n < 8;
        goto test;
        do {
            *a = word;
            __asm__("" : : "r"(a));
            n -= 8;
            a++;
            last = n < 8;
        test:
            /* matching device: the padding of a short loop, written out so that it is counted before the delay slot
               is filled. */
            __asm__("nop" : : "r"(last));
            __asm__("nop" : : "r"(last));
        } while (!last);
        s = (char *)a;
    }
    n--;
    if (n != 0xffffffff) {
        do {
            *s = (char)c;
            n--;
            s++;
            __asm__("nop");
            __asm__("nop");
        } while (n != 0xffffffff);
    }
    return m;
}
