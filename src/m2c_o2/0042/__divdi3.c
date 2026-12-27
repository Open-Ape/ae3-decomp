typedef int SItype __attribute__((mode(SI)));
typedef unsigned int USItype __attribute__((mode(SI)));
typedef int DItype __attribute__((mode(DI)));
typedef unsigned int UDItype __attribute__((mode(DI)));
typedef int word_type __attribute__((mode(__word__)));

struct DWstruct { SItype low, high; };
typedef union { struct DWstruct s; DItype ll; } DWunion;

UDItype udivmoddi4_divdi3(UDItype n, UDItype d, UDItype *rp);

static inline DItype __negdi2(DItype u)
{
    DWunion w;
    DWunion uu;

    uu.ll = u;

    w.s.low = -uu.s.low;
    w.s.high = -uu.s.high - ((USItype)w.s.low > 0);

    return w.ll;
}

DItype __divdi3(DItype u, DItype v)
{
    word_type c = 0;
    DWunion uu, vv;
    DItype w;

    uu.ll = u;
    vv.ll = v;

    if (uu.s.high < 0)
        c = ~c,
        uu.ll = __negdi2(uu.ll);
    if (vv.s.high < 0)
        c = ~c,
        vv.ll = __negdi2(vv.ll);

    w = udivmoddi4_divdi3(uu.ll, vv.ll, (UDItype *)0);
    if (c)
        w = __negdi2(w);

    return w;
}
