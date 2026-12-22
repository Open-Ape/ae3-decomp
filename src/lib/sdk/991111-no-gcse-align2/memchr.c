/* newlib's memchr with the SDK's 16-byte loop. */
typedef unsigned int size_t;
typedef unsigned int block __attribute__((mode(TI)));
#define ONES 0x0101010101010101UL
#define HIGHS 0x8080808080808080UL

/* matching device: one-instruction helpers for packed byte arithmetic
   and access to the two halves of a quadword. The extra inputs to DUP
   and PNOT order the mask expansion before the inversion. */
#define PXOR(a, b) ({ block r_; __asm__("pxor %0,%1,%2" : "=r"(r_) : "r"(a), "r"(b)); r_; })
#define DUP(a, after) ({ block r_; __asm__("pcpyld %0,%1,%1" : "=r"(r_) : "r"(a), "r"(after)); r_; })
#define PNOT(a, after) ({ block r_; __asm__("pnor %0,$0,%1" : "=r"(r_) : "r"(a), "r"(after)); r_; })
#define PSUBB(a, b) ({ block r_; __asm__("psubb %0,%1,%2" : "=r"(r_) : "r"(a), "r"(b)); r_; })
#define PAND(a, b) ({ block r_; __asm__("pand %0,%1,%2" : "=r"(r_) : "r"(a), "r"(b)); r_; })
#define HIGH64(a, b) ({ unsigned long r_; __asm__("pcpyud %0,%1,%2" : "=r"(r_) : "r"(a), "r"(b)); r_; })
#define LOW64(a) ({ unsigned long r_; __asm__("" : "=r"(r_) : "0"(a)); r_; })

void *memchr(const void *src0, int c, size_t n)
{
    const unsigned char *src = src0;
    unsigned long ch = c & 0xff;

    if (n >= 16 && !((int)src & 15)) {
        /* matching device: fix the scan pointer and the mask registers.
           Use -malign-loops=2 to keep the byte loop unpadded. */
        register const block *p asm("$7") = (const block *)src;
        register unsigned long shifted asm("$3");
        register unsigned long pair asm("$10");
        register unsigned long pattern asm("$2");
        unsigned long ones;
        register unsigned long highs asm("$3");
        register block repeated asm("$8");
        register block mask asm("$9");
        block tops;

        /* matching device: keep the shift before the constant and keep
           the addition from folding into a bitwise OR. */
        shifted = ch << 8;
        __asm__("" : : "r"(shifted));
        pattern = ONES;
        __asm__("" : "=r"(shifted) : "0"(shifted));
        pair = shifted + ch;
        highs = HIGHS;

        /* matching device: replicate the byte pair across the quadword.
           Keep the copy of ONES between the two mask expansions. */
        __asm__("pcpyh %0,%1" : "=r"(repeated) : "r"(pair), "r"(highs));
        __asm__("pcpyld %0,%1,%1" : "=r"(mask) : "r"(repeated));
        __asm__("" : "=r"(pattern) : "0"(pattern), "r"(mask));
        ones = pattern;
        tops = DUP(highs, ones);

        /* XOR turns each matching byte into zero. Test for zero bytes
           with (x - ones) & ~x & highs, then check both halves. */
        do {
            /* matching device: reuse the load register for the test
               and its low half, and the pair register for the ones. */
            register block x asm("$2");
            register block sub asm("$10");
            block inv;
            register block t asm("$2");
            register unsigned long lo asm("$2");
            unsigned long hi;

            x = PXOR(*p, mask);
            sub = DUP(ones, x);
            inv = PNOT(x, sub);
            t = PSUBB(x, sub);
            t = PAND(t, inv);
            t = PAND(t, tops);
            hi = HIGH64(t, mask);
            lo = LOW64(t);
            if (lo | hi)
                break;
            p++;
            n -= 16;
        } while (n >= 16);
        src = (const unsigned char *)p;
    }
    while (n--) {
        if (*src == ch)
            goto found;
        src++;
    }
    return 0;
found:
    return (void *)src;
}
