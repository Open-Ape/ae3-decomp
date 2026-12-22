/* matching device: -fno-builtin preserves the instruction order. */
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
extern void func_00125E90(void *, int);
extern unsigned strlen(const char *);
extern s32 func_0012FB3C(void *);
extern void *D_006A5AAC;
extern void func_0013DC80(void);
extern Dialog *D_00632700;
extern void *D_00632704;
extern u8 D_00730780;
extern char D_006C9990[], D_006C99A0[], D_00632708[];
extern char D_006C9940[], D_00730740[];

void func_0013D990(void)
{
    if (start(cinema())) {
        Dialog *dialog;
        void *buffer;
        D_00730780 = 0;
        buffer = _Znwj(0x40);
        func_00254E68(buffer, D_006C9990);
        D_00632704 = buffer;
#ifdef VERSION_SCPS_15096
        dialog = _Znwj(0x620);
#else
        dialog = _Znwj(0x760);
#endif
        func_0028AE48(dialog);
        D_00632700 = dialog;
        func_0028B560(dialog, 0, 19, D_006C9990, D_006C99A0, D_00632708);
        func_00125F60(func_00497C90(0), 2, D_00730740, 1, -1.0f);
        func_00125E90(func_00497C90(0), 8);
    }
    cinema();
    if (in_phase(cinema(), 1)) {
        if (!func_0028E3CC(D_00632700)) {
            char *text = (char *)func_0012FB3C(D_006A5AAC) + 4;
            sprintf(text, D_006C9940, func_0028E500(D_00632700));
            if (!strlen(func_0028E500(D_00632700)))
                sprintf(text, D_006C9940, D_00730740);
            D_00730780 = 1;
        }
    }
    cinema();
    if (in_phase(cinema(), 3)) {
        if (D_00730780) {
            Dialog *dialog = D_00632700;
            void *buffer;
            if (dialog)
                dialog->methods[1](dialog);
            buffer = D_00632704;
            if (buffer) {
                func_00254FF0(buffer);
                _ZdlPv(buffer);
            }
            func_0013296C(cinema(), func_0013DC80);
        }
    }
}
