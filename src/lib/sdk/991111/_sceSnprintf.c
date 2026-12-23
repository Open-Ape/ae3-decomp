/* _sceSnprintf: Sony libkernl printf core (put(arg, &size, c) per character; flags - + 0 space # . l h;
 * conversions o x X d i u e f s c p). Built with EE GCC 2.9-ee-991111 -O2 -G0. */
#include "common.h"

typedef char *va_list;
#define va_arg(ap, T) (ap += 8, *(T *)(ap - 8))

typedef int (*PutFunc)(void *, int *, int);

float dptofp(u64);
double fptodp(float);
int printfloat(PutFunc put, void *arg, int *psize, double x);

int _sceSnprintf(PutFunc put, void *arg, int size, const char *fmt, va_list ap)
{
    char buf[32];
    char pfx[32];
    char *bufend;
    int flags, width, prec, pfxlen;
    int count;
    int len, i, n;
    char c;
    char *p, *s, *str;
    const char *digits;
    u64 uv;
    s64 v;
    float f;
    int pad;

    bufend = &buf[31];
    count = 0;
    while (*fmt) {
        flags = 0;
        width = 0;
        prec = 0;
        pfxlen = 0;
        if (*fmt == '%') {
    again:
        fmt++;
        switch (*fmt) {
        case '-':
            flags |= 1;
            goto again;
        case '+':
            flags |= 2;
            goto again;
        case '0':
            flags |= 4;
            goto again;
        case '1': case '2': case '3': case '4': case '5':
        case '6': case '7': case '8': case '9':
            i = 0;
            do {
                i = i * 10 + (*fmt - '0');
                fmt++;
            } while (*fmt >= '0' && *fmt <= '9');
            width = i;
        digit_end:
            if (*fmt == 0)
                goto next;
            fmt--;
            goto again;
        case '.':
            flags |= 0x20;
            fmt++;
            if (*fmt == '*') {
                i = va_arg(ap, int);
                prec = (i > -2) ? i : -1;
                goto again;
            }
            i = 0;
            while (*fmt >= '0' && *fmt <= '9') {
                i = i * 10 + (*fmt - '0');
                fmt++;
            }
            prec = (i > -2) ? i : -1;
            goto digit_end;
        case ' ':
            flags |= 8;
            goto again;
        case '#':
            flags |= 0x10;
            goto again;
        case 'l':
            flags |= 0x40;
            goto again;
        case 'h':
            flags |= 0x80;
            goto again;
        case 'o':
            if (flags & 0x40)
                uv = va_arg(ap, u64);
            else if (flags & 0x80)
                uv = va_arg(ap, u16);
            else
                uv = va_arg(ap, u32);
            p = bufend;
            if (uv == 0) {
                if (!(flags & 0x20) || prec != 0)
                    *p-- = '0';
            } else {
                do {
                    *p-- = '0' + (uv & 7);
                    uv >>= 3;
                } while (uv != 0);
                if (flags & 0x10)
                    *p-- = '0';
            }
            s = p + 1;
            len = bufend - p;
            break;
        case 'x':
            digits = "0123456789abcdef";
            if (flags & 0x10) {
                pfx[0] = '0';
                pfx[1] = 'x';
                pfxlen = 2;
            }
            goto hex;
        case 'X':
            digits = "0123456789ABCDEF";
            if (flags & 0x10) {
                pfx[0] = '0';
                pfx[1] = 'X';
                pfxlen = 2;
            }
        hex:
            if (flags & 0x40)
                uv = va_arg(ap, u64);
            else if (flags & 0x80)
                uv = va_arg(ap, u16);
            else
                uv = va_arg(ap, u32);
            p = bufend;
            if (uv == 0) {
                pfxlen = 0;
                if (!(flags & 0x20) || prec != 0)
                    *p-- = '0';
            } else {
                do {
                    *p-- = digits[uv & 0xf];
                    uv >>= 4;
                } while (uv != 0);
            }
            s = p + 1;
            len = bufend - p;
            break;
        case 'd':
        case 'i':
            if (flags & 0x40)
                v = va_arg(ap, s64);
            else if (flags & 0x80)
                v = va_arg(ap, s16);
            else
                v = va_arg(ap, s32);
            p = bufend;
            if (v >= 0) {
                if (flags & 2) {
                    pfx[0] = '+';
                    pfxlen = 1;
                } else if (flags & 8) {
                    pfx[0] = ' ';
                    pfxlen = 1;
                }
            } else {
                pfx[0] = '-';
                pfxlen = 1;
            }
            if (v == 0) {
                if (!(flags & 0x20) || prec != 0)
                    *p-- = '0';
            } else {
                if (v < 0)
                    v = -v;
                while (v != 0) {
                    *p-- = '0' + v % 10;
                    v /= 10;
                }
            }
            s = p + 1;
            len = bufend - p;
            break;
        case 'u':
            if (flags & 0x40)
                uv = va_arg(ap, u64);
            else if (flags & 0x80)
                uv = va_arg(ap, u16);
            else
                uv = va_arg(ap, u32);
            p = bufend;
            if (uv == 0) {
                if (!(flags & 0x20) || prec != 0)
                    *p-- = '0';
            } else {
                do {
                    *p-- = '0' + uv % 10;
                    uv /= 10;
                } while (uv != 0);
            }
            s = p + 1;
            len = bufend - p;
            break;
        case 'e':
        case 'f':
            f = dptofp(va_arg(ap, u64));
            {
                float zero;
                /* matching device: no assembler hazard nop between this mtc1 and the c.eq.s */
                __asm__(".set noreorder\n\tmtc1 $0,%0\n\t.set reorder" : "=f"(zero));
                if (f == zero)
                    count += put(arg, &size, '0');
                else
                    count += printfloat(put, arg, &size, fptodp(f));
            }
            goto next;
        case 's':
            str = va_arg(ap, char *);
            if (str == 0) {
                put(arg, &size, '(');
                put(arg, &size, 'n');
                put(arg, &size, 'u');
                put(arg, &size, 'l');
                put(arg, &size, 'l');
                put(arg, &size, ')');
                goto next;
            }
            p = str;
            if (flags & 0x20) {
                i = 0;
                while (i < prec && *p++ != 0)
                    i++;
                len = i;
            } else {
                len = 0;
                while (*p != 0) {
                    p++;
                    len++;
                }
            }
            s = str;
            goto output;
        case 'c':
            v = va_arg(ap, char);
            p = bufend;
            flags |= 0x100;
            prec = 1;
            *p-- = v;
            s = p + 1;
            len = bufend - p;
            break;
        case 'p':
            digits = "0123456789abcdef";
            uv = va_arg(ap, u32);
            p = bufend;
            if (uv == 0) {
                if (!(flags & 0x20) || prec != 0)
                    *p-- = '0';
            } else {
                do {
                    *p-- = digits[uv & 0xf];
                    uv >>= 4;
                } while (uv != 0);
            }
            pfx[0] = '0';
            pfx[1] = 'x';
            pfxlen = 2;
            s = p + 1;
            len = bufend - p;
            break;
        default:
            if (*fmt == 0)
                goto next;
            p = bufend;
            flags |= 0x100;
            prec = 1;
            *p-- = *fmt;
            s = p + 1;
            len = bufend - p;
            break;
        }
    output:
        if (len < prec)
            prec -= len;
        else
            prec = 0;
        width = width - len - pfxlen - prec;
        p = s + len;
        if (flags & 0x100) {
            pad = ' ';
            if ((flags & 4) && width > 0)
                pad = '0';
        } else {
            pad = ' ';
            if ((flags & 0x24) == 4 && width > 0)
                pad = '0';
        }
        if (flags & 1) {
            for (i = 0; i < pfxlen; i++)
                count += put(arg, &size, pfx[i]);
            for (i = 0; i < prec; i++)
                count += put(arg, &size, '0');
            while (s < p)
                count += put(arg, &size, *s++);
            for (i = 0; i < width; i++)
                count += put(arg, &size, ' ');
        } else {
            if (flags & 4) {
                if (pad == '0') {
                    for (i = 0; i < pfxlen; i++)
                        count += put(arg, &size, pfx[i]);
                    for (i = 0; i < width; i++)
                        count += put(arg, &size, pad);
                } else {
                    for (i = 0; i < width; i++)
                        count += put(arg, &size, pad);
                    for (i = 0; i < pfxlen; i++)
                        count += put(arg, &size, pfx[i]);
                }
                for (i = 0; i < prec; i++)
                    count += put(arg, &size, '0');
                while (s < p)
                    count += put(arg, &size, *s++);
            } else {
                for (i = 0; i < width; i++)
                    count += put(arg, &size, pad);
                for (i = 0; i < pfxlen; i++)
                    count += put(arg, &size, pfx[i]);
                for (i = 0; i < prec; i++)
                    count += put(arg, &size, '0');
                while (s < p)
                    count += put(arg, &size, *s++);
            }
        }
        } else if (*fmt != 0) {
            count += put(arg, &size, *fmt);
        }
    next:
        if (*fmt)
            fmt++;
    }
    put(arg, &size, 0);
    return count;
}
