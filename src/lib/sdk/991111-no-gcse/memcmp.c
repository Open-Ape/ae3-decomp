/* newlib's memcmp with the SDK's 16-byte loop. */
typedef unsigned int block __attribute__((mode(TI)));
typedef unsigned int size_t;

int memcmp(const void *m1, const void *m2, size_t n)
{
    const unsigned char *s1 = m1;
    const unsigned char *s2 = m2;

    if (n >= 16 && !(((int)s1 | (int)s2) & 15)) {
        int last;

        do {
            /* matching device: keep the quadwords in separate registers.
               Reuse the second register for the next pointer and read
               the low half of the difference in place. */
            register block first asm("$3") = *(const block *)s1;
            register block second asm("$2") = *(const block *)s2;
            register block x asm("$8");
            register long hi asm("$10");
            register long diff asm("$9");
            register long lo asm("$8");
            register const unsigned char *next asm("$2");

            last = n < 32;
            s1 += 16;

            /* matching device: the compiler cannot compare two 128-bit values.
               Extract the high half with the length test in the unused lane.
               The extra input keeps the pointer addition before the extract. */
            __asm__("pxor %0,%1,%2" : "=r"(x) : "r"(second), "r"(first));
            next = s2 + 16;
            __asm__("pcpyud %0,%1,%2" : "=r"(hi) : "r"(x), "r"(last), "r"(next));
            __asm__("" : "=r"(lo) : "0"(x));
            diff = hi | lo;

            /* matching device: keep the conditional move ahead of the branch.
               The empty equal path puts the rollback in the taken delay slot. */
            __asm__("" : : "r"(diff));
            s2 = diff ? s2 : next;
            __asm__("" : : "r"(s2));
            if (!diff)
                __asm__("");
            if (diff) {
                s1 -= 16;
                break;
            }
            n -= 16;
        } while (!last);
    }
    while (n--) {
        if (*s1 != *s2)
            return *s1 - *s2;
        s1++;
        s2++;
    }
    return 0;
}
