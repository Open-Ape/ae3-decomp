/* DWARF exception-handling pointer decoder (libgcc unwind-pe): reads one value at p in the given encoding,
   stores it in *val and returns the position after it. */
typedef unsigned int u32_t;
typedef int s32_t;
typedef unsigned long long u64_t;
typedef long long s64_t;

union Unaligned {
    void *ptr;
    unsigned int u2 __attribute__((mode(HI)));
    u32_t u4;
    u64_t u8;
    signed int s2 __attribute__((mode(HI)));
    s32_t s4;
    s64_t s8;
} __attribute__((packed));

extern const unsigned char *read_uleb128_00424628(const unsigned char *p, u64_t *val);
extern const unsigned char *read_sleb128_00424660(const unsigned char *p, s64_t *val);
extern void func_00428B28(void) __attribute__((noreturn));

const unsigned char *read_encoded_value_with_base_004246B8(unsigned char encoding, u32_t base, const unsigned char *p, u32_t *val)
{
    union Unaligned *u = (union Unaligned *)p;
    u32_t result;

    if (encoding == 0x50) {
        u32_t a = (u32_t)p;
        a = (a + 3) & -4;
        result = *(u32_t *)a;
        p = (const unsigned char *)(a + 4);
    } else {
        switch (encoding & 0xF) {
        case 0:
            result = (u32_t)u->ptr;
            p += 4;
            break;
        case 1: {
            u64_t tmp;
            p = read_uleb128_00424628(p, &tmp);
            result = tmp;
            break;
        }
        case 9: {
            s64_t tmp;
            p = read_sleb128_00424660(p, &tmp);
            result = tmp;
            break;
        }
        case 2:
            result = u->u2;
            p += 2;
            break;
        case 3:
            result = u->u4;
            p += 4;
            break;
        case 4:
            result = u->u8;
            p += 8;
            break;
        case 10:
            result = u->s2;
            p += 2;
            break;
        case 11:
            result = u->s4;
            p += 4;
            break;
        case 12:
            result = u->s8;
            p += 8;
            break;
        default:
            func_00428B28();
        }
        if (result != 0) {
            result += ((encoding & 0x70) == 0x10) ? (u32_t)u : base;
            if (encoding & 0x80)
                result = *(u32_t *)result;
        }
    }
    *val = result;
    return p;
}
