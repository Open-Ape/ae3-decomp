/* matching device: -Os -G0 -fno-builtin for instruction scheduling and register allocation. */
#include "cinema_state.h"

typedef struct Dialog
{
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
extern _Bool func_00288498(int, int, int);
extern void func_00288530(int);
extern void func_0013B238(int);
extern void func_0013C5A8(void);
extern s16 D_007306A8;
extern char D_007306AC[];
extern void func_0013C550(void);
extern Dialog *D_006326B8;
extern void *D_006326BC;
extern u8 D_00730710, D_00730711;
extern char D_006C96E0[];
extern char D_006C96F0[];
extern char D_006326C0[];
extern char D_006C96F8[];
extern char D_006C95C0[];
void func_0013C220(void)
{
  if (start(cinema()))
  {
    Dialog *dialog;
    void *buffer;
    D_00730710 = 0;
    func_00288498(1, 16, 0);
    buffer = _Znwj(0x40);
    func_00254E68(buffer, D_006C96E0);
    D_006326BC = buffer;
#ifdef VERSION_SCPS_15096
    dialog = _Znwj(0x620);
#else
    dialog = _Znwj(0x760);
#endif
    func_0028AE48(dialog);
    D_006326B8 = dialog;
    func_0028B560(dialog, 1, 1, D_006C96E0, D_006C96F0, D_006326C0);
    func_00125F60(func_00497C90(0), 0, D_006C95C0, 0, -1.0f);
    func_00125E90(func_00497C90(0), 8);
    D_00730711 = 0;
  }
  cinema();
  if (in_phase(cinema(), 1))
  {
    if (!func_0028E3CC(D_006326B8))
    {
      /* matching device: limit scheduling across this point. */
      while (0) {}
      sprintf(D_007306AC, D_006C96F8, func_0028E500(D_006326B8));
      D_00730710 = 1;
      if (!strlen(D_007306AC))
      {
        D_00730711 = 1;
      }
    }
  }
  cinema();
  if (in_phase(cinema(), 3))
  {
    func_0013B238(D_007306A8);
    if (D_00730710)
    {
      Dialog *dialog = D_006326B8;
      void *buffer;
      if (dialog)
      {
        dialog->methods[1](dialog);
      }
      buffer = D_006326BC;
      if (buffer)
      {
        func_00254FF0(buffer);
        _ZdlPv(buffer);
      }
      func_00288530(1);
      if (D_00730711)
      {
        func_0013296C(cinema(), func_0013C550);
      }
      else
      {
        func_0013296C(cinema(), func_0013C5A8);
      }
    }
  }
}
