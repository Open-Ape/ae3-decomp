#include "cinema_state.h"

typedef struct Dialog {
    void (**methods)(struct Dialog *);
} Dialog;

extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_00254E68(void *, const char *);
extern void func_00254FF0(void *);
extern void func_0028AE48(Dialog *);
extern void func_0028B560(Dialog *, int, int, char *, char *, char *);
extern int func_0028E3CC(Dialog *);
extern const char *func_0028E500(Dialog *);
extern s32 **func_00497C90(int);
extern void func_00125F60(void *, int, void *, int, float);
extern void _ZdlPv(void *);
extern int sprintf(char *, const char *, ...);
extern _Bool func_00288498(int, int, int);
extern void func_00288530(int);
extern void func_0026CD6C(float);
extern s32 func_0012FB3C(void *);
extern void *D_006A5AAC;
extern void func_00128F08(void);
extern Dialog *D_0072F1D8;
extern void *D_0072F1DC;
extern u8 D_0072F1E0;
extern char D_006C6690[], D_006C66A0[], D_00631AB8[];
extern char D_006C66A8[], D_006C6668[];

void func_00127E84(void)
{
    if (start(cinema())) {
        Dialog *dialog;
        void *buffer;
        func_0026CD6C(0.2f);
        D_0072F1E0 = 0;
        func_00288498(21, 16, 0);
        buffer = _Znwj(0x40);
        func_00254E68(buffer, D_006C6690);
        D_0072F1DC = buffer;
#ifdef VERSION_SCPS_15096
        dialog = _Znwj(0x620);
#else
        dialog = _Znwj(0x760);
#endif
        func_0028AE48(dialog);
        D_0072F1D8 = dialog;
        func_0028B560(dialog, 0, 21, D_006C6690, D_006C66A0, D_00631AB8);
        func_00125F60(func_00497C90(0), 2, D_006C6668, 0, -1.0f);
    }
    cinema();
    if (in_phase(cinema(), 1)) {
        if (!func_0028E3CC(D_0072F1D8)) {
            /* matching device: retain the original buffer before forming the text address. */
            register char *text asm("s0") = (char *)func_0012FB3C(D_006A5AAC);
            __asm__("" : "+r"(text));
            text += 4;
            sprintf(text, D_006C66A8, func_0028E500(D_0072F1D8));
            D_0072F1E0 = 1;
        }
    }
    cinema();
    if (in_phase(cinema(), 3)) {
        if (D_0072F1E0) {
            Dialog *dialog = D_0072F1D8;
            void *buffer;
            if (dialog)
                dialog->methods[1](dialog);
            buffer = D_0072F1DC;
            if (buffer) {
                func_00254FF0(buffer);
                _ZdlPv(buffer);
            }
            func_00288530(21);
            func_0013296C(cinema(), func_00128F08);
        }
    }
}
