/* matching device: -Os -G0 -fno-builtin for instruction scheduling and register allocation. */
#include "cinema_state.h"
#include "game/text/TextEditor.h"

extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void PackDirectory_construct(void *, const char *);
extern void PackDirectory_destruct(void *);
extern void TextEditor_construct(TextEditor *);
extern void TextEditor_open(TextEditor *, int, int, char *, char *, char *);
extern int TextEditor_update(TextEditor *);
extern const char *TextEditor_getText(TextEditor *);
extern s32 **buttonHelp_getInstance(int);
extern void ButtonHelp_setText(void *, int, void *, int, float);
extern void _ZdlPv(void *);
extern int sprintf(char *, const char *, ...);
extern void ButtonHelp_setKind(void *, int);
extern unsigned strlen(const char *);
extern _Bool spriteLayers_create(int, int, int);
extern void spriteLayers_delete(int);
extern void wordScreen_showFrame(int);
extern void wordScreen_chooseLineEnd(void);
extern s16 D_007306A8;
extern char D_007306AC[];
extern void wordScreen_rejectEmptyLine(void);
extern TextEditor *D_006326B8;
extern void *D_006326BC;
extern u8 D_00730710, D_00730711;
extern char D_006C96E0[];
extern char D_006C96F0[];
extern char D_006326C0[];
extern char D_006C96F8[];
extern char D_006C95C0[];
/* Opens the on-screen keyboard for the text of a spoken line and stores what was typed; an empty text leads back to
 * the choice of the start. */
void wordScreen_typeLine(void)
{
  if (start(cinema()))
  {
    TextEditor *dialog;
    void *buffer;
    D_00730710 = 0;
    spriteLayers_create(1, 16, 0);
    buffer = _Znwj(0x40);
    PackDirectory_construct(buffer, D_006C96E0);
    D_006326BC = buffer;
#ifdef VERSION_SCPS_15096
    dialog = _Znwj(0x620);
#else
    dialog = _Znwj(0x760);
#endif
    TextEditor_construct(dialog);
    D_006326B8 = dialog;
    TextEditor_open(dialog, 1, 1, D_006C96E0, D_006C96F0, D_006326C0);
    ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C95C0, 0, -1.0f);
    ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
    D_00730711 = 0;
  }
  cinema();
  if (in_phase(cinema(), 1))
  {
    if (!TextEditor_update(D_006326B8))
    {
      /* matching device: limit scheduling across this point. */
      while (0) {}
      sprintf(D_007306AC, D_006C96F8, TextEditor_getText(D_006326B8));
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
    wordScreen_showFrame(D_007306A8);
    if (D_00730710)
    {
      TextEditor *dialog = D_006326B8;
      void *buffer;
      if (dialog)
      {
        ((void (**)(TextEditor *))dialog->vtable)[1](dialog);
      }
      buffer = D_006326BC;
      if (buffer)
      {
        PackDirectory_destruct(buffer);
        _ZdlPv(buffer);
      }
      spriteLayers_delete(1);
      if (D_00730711)
      {
        CinemaState_setNext(cinema(), wordScreen_rejectEmptyLine);
      }
      else
      {
        CinemaState_setNext(cinema(), wordScreen_chooseLineEnd);
      }
    }
  }
}
