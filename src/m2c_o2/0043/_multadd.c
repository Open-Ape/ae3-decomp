typedef unsigned int __ULong;

typedef struct _Bigint {
    struct _Bigint *_next;
    int _k, _maxwds, _sign, _wds;
    __ULong _x[1];
} _Bigint;

struct _reent;

extern _Bigint *_Balloc(struct _reent *, int);
extern void _Bfree(struct _reent *, _Bigint *);
/* Declared with a non-standard type, as in the neighbouring libc file
   func_00432A30.c: the library was built without builtin memcpy, and this
   keeps GCC from treating the call as __builtin_memcpy. */
extern int memcpy(void *, void *, unsigned int);

_Bigint *_multadd(struct _reent *ptr, _Bigint *b, int m, int a)
{
    int i, wds;
    __ULong *x, y;
    __ULong xi, z;
    _Bigint *b1;

    wds = b->_wds;
    x = b->_x;
    i = 0;
    do {
        xi = *x;
        y = (xi & 0xffff) * m + a;
        z = (xi >> 16) * m + (y >> 16);
        a = (int)(z >> 16);
        *x++ = (z << 16) + (y & 0xffff);
    } while (++i < wds);
    if (a) {
        if (wds >= b->_maxwds) {
            b1 = _Balloc(ptr, b->_k + 1);
            memcpy(&b1->_sign, &b->_sign, b->_wds * sizeof(int) + 2 * sizeof(int));
            _Bfree(ptr, b);
            b = b1;
        }
        b->_x[wds++] = a;
        b->_wds = wds;
    }
    return b;
}
