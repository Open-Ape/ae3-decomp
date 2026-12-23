typedef unsigned int size_t;
typedef unsigned long long bitmask_type;

extern "C" {

extern void *malloc(size_t);
extern void *memset(void *, int, size_t);
extern int DIntr(void);
extern int EIntr(void);
extern void func_0041B5E8(void) __attribute__((noreturn));

extern int D_00759690;
extern char D_007596A0[64][1024];
extern bitmask_type D_007696A0;

void *__cxa_allocate_exception(size_t thrown_size)
{
    void *ret;

    thrown_size += 0x50;
    ret = malloc(thrown_size);

    if (!ret) {
        bitmask_type used;
        unsigned int which;

        D_00759690 = DIntr();
        used = D_007696A0;
        which = 0;

        if (thrown_size > 1024)
            goto failed;
        while (used & 1) {
            used >>= 1;
            if (++which >= 64)
                goto failed;
        }

        D_007696A0 |= (bitmask_type)1 << which;
        ret = &D_007596A0[which][0];

    failed:;
        if (D_00759690)
            EIntr();
        if (!ret)
            func_0041B5E8();
    }

    memset(ret, 0, 0x50);
    return (char *)ret + 0x50;
}

}
