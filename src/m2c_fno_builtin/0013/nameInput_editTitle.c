/* matching device: -fno-builtin preserves the instruction order. */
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
extern s32 FilmList_getCurrentFilm(void *);
extern void *D_006A5AAC;
extern void nameInput_close(void);
extern TextEditor *D_00632700;
extern void *D_00632704;
extern u8 D_00730780;
extern char D_006C9990[], D_006C99A0[], D_00632708[];
extern char D_006C9940[], D_00730740[];

/* Lets the player type a new title for the film; if nothing is typed, the old title is kept. */
void nameInput_editTitle(void)
{
    if (start(cinema())) {
        TextEditor *dialog;
        void *buffer;
        D_00730780 = 0;
        buffer = _Znwj(0x40);
        PackDirectory_construct(buffer, D_006C9990);
        D_00632704 = buffer;
#ifdef VERSION_SCPS_15096
        dialog = _Znwj(0x620);
#else
        dialog = _Znwj(0x760);
#endif
        TextEditor_construct(dialog);
        D_00632700 = dialog;
        TextEditor_open(dialog, 0, 19, D_006C9990, D_006C99A0, D_00632708);
        ButtonHelp_setText(buttonHelp_getInstance(0), 2, D_00730740, 1, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
    }
    cinema();
    if (in_phase(cinema(), 1)) {
        if (!TextEditor_update(D_00632700)) {
            char *text = (char *)FilmList_getCurrentFilm(D_006A5AAC) + 4;
            sprintf(text, D_006C9940, TextEditor_getText(D_00632700));
            if (!strlen(TextEditor_getText(D_00632700)))
                sprintf(text, D_006C9940, D_00730740);
            D_00730780 = 1;
        }
    }
    cinema();
    if (in_phase(cinema(), 3)) {
        if (D_00730780) {
            TextEditor *dialog = D_00632700;
            void *buffer;
            if (dialog)
                ((void (**)(TextEditor *))dialog->vtable)[1](dialog);
            buffer = D_00632704;
            if (buffer) {
                PackDirectory_destruct(buffer);
                _ZdlPv(buffer);
            }
            CinemaState_setNext(cinema(), nameInput_close);
        }
    }
}
