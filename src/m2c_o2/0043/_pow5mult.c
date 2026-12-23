typedef unsigned int __ULong;

typedef struct _Bigint {
    struct _Bigint *_next;
    int _k, _maxwds, _sign, _wds;
    __ULong _x[1];
} _Bigint;

struct _reent {
    char pad[0x48];
    _Bigint *_p5s;
};

extern _Bigint *_multadd(struct _reent *, _Bigint *, int, int);
extern _Bigint *_multiply(struct _reent *, _Bigint *, _Bigint *);
extern _Bigint *_i2b(struct _reent *, int);
extern void _Bfree(struct _reent *, _Bigint *);
extern const int D_0072B1D8[3];

_Bigint *_pow5mult(struct _reent *ptr, _Bigint *b, int k)
{
    _Bigint *b1, *p5, *p51;
    int i;

    if ((i = k & 3) != 0)
        b = _multadd(ptr, b, D_0072B1D8[i - 1], 0);

    if (!(k >>= 2))
        return b;
    if (!(p5 = ptr->_p5s)) {
        p5 = ptr->_p5s = _i2b(ptr, 625);
        p5->_next = 0;
    }
    for (;;) {
        if (k & 1) {
            b1 = _multiply(ptr, b, p5);
            _Bfree(ptr, b);
            b = b1;
        }
        if (!(k >>= 1))
            break;
        if (!(p51 = p5->_next)) {
            p51 = p5->_next = _multiply(ptr, p5, p5);
            p51->_next = 0;
        }
        p5 = p51;
    }
    return b;
}
