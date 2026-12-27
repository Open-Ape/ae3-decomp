typedef int SItype __attribute__ ((mode (SI)));
typedef unsigned int USItype __attribute__ ((mode (SI)));
typedef int DItype __attribute__ ((mode (DI)));
typedef unsigned int UDItype __attribute__ ((mode (DI)));
typedef int word_type __attribute__ ((mode (__word__)));

struct DWstruct { SItype low, high; };
typedef union { struct DWstruct s; DItype ll; } DWunion;

UDItype udivmoddi4_moddi3(UDItype n, UDItype d, UDItype *rp);

DItype __moddi3(DItype u, DItype v)
{
    word_type c = 0;
    DWunion uu, vv;
    DItype w;

    uu.ll = u;
    vv.ll = v;

    if (uu.s.high < 0) {
        DWunion t;
        c = ~c;
        t.s.low = -uu.s.low;
        t.s.high = -uu.s.high - ((USItype)t.s.low > 0);
        uu.ll = t.ll;
    }
    if (vv.s.high < 0) {
        DWunion t;
        t.s.low = -vv.s.low;
        t.s.high = -vv.s.high - ((USItype)t.s.low > 0);
        vv.ll = t.ll;
    }

    (void) udivmoddi4_moddi3(uu.ll, vv.ll, (UDItype *)&w);
    if (c) {
        DWunion ww, t;
        ww.ll = w;
        t.s.low = -ww.s.low;
        t.s.high = -ww.s.high - ((USItype)t.s.low > 0);
        w = t.ll;
    }

    return w;
}
