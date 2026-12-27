typedef unsigned long long UDItype;

UDItype udivmoddi4_umoddi3(UDItype n, UDItype d, UDItype *rp);

UDItype __umoddi3(UDItype u, UDItype v)
{
    UDItype w;

    udivmoddi4_umoddi3(u, v, &w);
    return w;
}
