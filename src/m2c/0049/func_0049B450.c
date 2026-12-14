// Text output: in mode 2 the string is sent as is; otherwise it is word-wrapped at 29 columns ('\n' resets the column,
// '\t' advances to the next multiple of 4, "$x?" escapes take no width, UTF-8 multi-byte characters take 2).
// Mode 0 sends the wrapped text, mode 1 appends it to the double-buffered log D_00635550 and keeps the last 20 lines.
// The tab block keeps (f32)(s32)(col / 4.0f) and the remainder in the FPU (cvt.w.s / cvt.s.w with no mfc1/mtc1), which
// EE GCC does not produce from C: the arithmetic there is written with asm helpers and register pins.
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 mode;
    s32 column;
    s32 timer;
} TextOut;

extern char D_00635550[2][0x4000];
extern s32 D_0063D550;

extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);
extern u32 strlen(const char *);
s32 func_0049B798(TextOut *o, s32 kind, const char *data, s32 size);

/* matching device: asm helper (the quotient truncated in the FPU) */
static inline f32 ftrunc_div(f32 a, f32 b)
{
    f32 x;
    __asm__("div.s %0,%1,%2" : "=f"(x) : "f"(a), "f"(b));
    __asm__("cvt.w.s %0,%0" : "+f"(x));
    __asm__("cvt.s.w %0,%0" : "+f"(x));
    return x;
}

void func_0049B450(TextOut *o, const char *str)
{
    char buf[256];
    char tmp[256];
    s32 i;
    s32 lines;
    s32 j;
    u8 c;

    switch (o->mode) {
    case 0:
    case 1:
        strcpy(buf, str);
        i = 0;
        while (buf[i] != 0) {
            c = buf[i];
            if (!(c & 0x80)) {
                switch ((s8)c) {
                case '\n':
                    o->column = 0;
                    i++;
                    break;
                case '\t': {
                    register s32 col asm("$15") = o->column; /* matching device: register pin */
                    f32 f = col;
                    f32 d = 4.0f;
                    register f32 q asm("$f2") = ftrunc_div(f, d); /* matching device: register pin */
                    q = q * d;
                    __asm__("sub.s %0,%1,%2" : "=f"(q) : "f"(f), "f"(q)); /* matching device: asm helper */
                    {
                        register f32 t asm("$f1"); /* matching device: register pin */
                        s32 n;
                        __asm__("cvt.w.s %0,%1" : "=f"(t) : "f"(q)); /* matching device: asm helper */
                        __asm__("addiu %0,%0,1" : "+r"(i) : "f"(t)); /* matching device: asm helper (i++ after cvt.w.s) */
                        __asm__("mfc1 %0,%1" : "=r"(n) : "f"(t), "r"(i)); /* matching device: asm helper */
                        o->column = col - n + 4;
                    }

                    break;
                }
                case '$':
                    i++;
                    switch (buf[i]) {
                    case 'A':
                    case 'C':
                    case 'H':
                        i += 2;
                        break;
                    case '$':
                        o->column++;
                        i++;
                        break;
                    }
                    break;
                default:
                    o->column++;
                    i++;
                    break;
                }
            } else {
                if ((c & 0xE0) == 0xC0) {
                    o->column += 2;
                    i += 2;
                } else if ((c & 0xF0) == 0xE0) {
                    o->column += 2;
                    i += 3;
                } else {
                    o->column += 2;
                    i += 4;
                }
            }
            if (o->column >= 0x1D) {
                strcpy(tmp, buf);
                tmp[i] = '\n';
                tmp[i + 1] = 0;
                strcpy(&tmp[i + 1], &buf[i]);
                strcpy(buf, tmp);
                o->column = 0;
            }
        }

        if (o->mode == 0) {
            func_0049B798(o, 1, buf, strlen(buf) + 1);
            break;
        }

        o->timer = 600;
        strcat(D_00635550[D_0063D550], buf);
        lines = 0;
        for (j = 0; D_00635550[D_0063D550][j] != 0; j++) {
            if (D_00635550[D_0063D550][j] == '\n') {
                lines++;
            }
        }
        for (j = 0; D_00635550[D_0063D550][j] != 0 && lines > 20; j++) {
            if (D_00635550[D_0063D550][j] == '\n') {
                lines--;
            }
        }
        if (j != 0) {
            char *b = D_00635550[0];
            char *dst = b + 0x4000;
            if (D_0063D550) dst = b;
            strcpy(dst, &D_00635550[D_0063D550][j]);
            D_0063D550 = !D_0063D550;
        }
        break;
    case 2:
        func_0049B798(o, 1, str, strlen(str) + 1);
        break;
    }
}
