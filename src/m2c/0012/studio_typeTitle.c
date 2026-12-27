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
extern _Bool spriteLayers_create(int, int, int);
extern void spriteLayers_delete(int);
extern void screenFade_fromBlack(float);
extern s32 FilmList_getCurrentFilm(void *);
extern void *D_006A5AAC;
extern void studio_leaveFilmList(void);
extern TextEditor *D_0072F1D8;
extern void *D_0072F1DC;
extern u8 D_0072F1E0;
extern char D_006C6690[], D_006C66A0[], D_00631AB8[];
extern char D_006C66A8[], D_006C6668[];

/* Lets the player type the title of a new film with the keyboard on the screen, then goes on into the studio. */
void studio_typeTitle(void)
{
    if (start(cinema())) {
        TextEditor *dialog;
        void *buffer;
        screenFade_fromBlack(0.2f);
        D_0072F1E0 = 0;
        spriteLayers_create(21, 16, 0);
        buffer = _Znwj(0x40);
        PackDirectory_construct(buffer, D_006C6690);
        D_0072F1DC = buffer;
#ifdef VERSION_SCPS_15096
        dialog = _Znwj(0x620);
#else
        dialog = _Znwj(0x760);
#endif
        TextEditor_construct(dialog);
        D_0072F1D8 = dialog;
        TextEditor_open(dialog, 0, 21, D_006C6690, D_006C66A0, D_00631AB8);
        ButtonHelp_setText(buttonHelp_getInstance(0), 2, D_006C6668, 0, -1.0f);
    }
    cinema();
    if (in_phase(cinema(), 1)) {
        if (!TextEditor_update(D_0072F1D8)) {
            /* matching device: retain the original buffer before forming the text address. */
            register char *text asm("s0") = (char *)FilmList_getCurrentFilm(D_006A5AAC);
            __asm__("" : "+r"(text));
            text += 4;
            sprintf(text, D_006C66A8, TextEditor_getText(D_0072F1D8));
            D_0072F1E0 = 1;
        }
    }
    cinema();
    if (in_phase(cinema(), 3)) {
        if (D_0072F1E0) {
            TextEditor *dialog = D_0072F1D8;
            void *buffer;
            if (dialog)
                ((void (**)(TextEditor *))dialog->vtable)[1](dialog);
            buffer = D_0072F1DC;
            if (buffer) {
                PackDirectory_destruct(buffer);
                _ZdlPv(buffer);
            }
            spriteLayers_delete(21);
            CinemaState_setNext(cinema(), studio_leaveFilmList);
        }
    }
}
