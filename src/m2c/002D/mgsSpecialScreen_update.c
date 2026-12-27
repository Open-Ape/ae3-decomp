#include "common.h"

typedef struct {
    u8 pad[0x20];
    u8 header[0x30];
    u8 body[0x84];
    void *top, *group, *list;
    u16 phase, next;
} Menu;

extern void Layout_setFlags(void *, s32);
extern s32 mgsSpecialScreen_openBorder(void *, void *);
extern void mgsSpecialScreen_setListFrame(void *, void *, int);
extern s32 mgsSpecialScreen_drawBorder(void *, void *);
extern s32 mgsSpecialScreen_openList(void *, void *);
extern void mgsSpecialScreen_createNumbers(Menu *);
extern void mgsSpecialScreen_showNextMessage(Menu *);
extern s32 mgsSpecialScreen_drawList(void *, void *);
extern s32 mgsSpecialScreen_closeList(void *, void *);
extern int screenFade_isBusy(void);
extern void mgsSpecialScreen_setBorderFrame(void *, void *, int);

/* Runs the screen with results and extras for one frame: opens it, shows the messages one after the other and closes it. */
void mgsSpecialScreen_update(Menu *m)
{
    if ((s16)m->phase < 0) return;
    switch (m->phase) {
    case 0:
        Layout_setFlags(m->group, 8);
        if (mgsSpecialScreen_openBorder(m->top, m->header)) {
            ++m->phase;
            mgsSpecialScreen_setListFrame(m->list, m->body, 0);
        }
        break;
    case 1:
        mgsSpecialScreen_drawBorder(m->top, m->header);
        Layout_setFlags(m->group, 8);
        if (mgsSpecialScreen_openList(m->list, m->body)) {
            ++m->phase;
            mgsSpecialScreen_createNumbers(m);
        }
        break;
    case 2:
        mgsSpecialScreen_showNextMessage(m);
        mgsSpecialScreen_drawBorder(m->top, m->header);
        Layout_setFlags(m->group, 8);
        mgsSpecialScreen_drawList(m->list, m->body);
        break;
    case 3:
        mgsSpecialScreen_drawBorder(m->top, m->header);
        Layout_setFlags(m->group, 8);
        if (mgsSpecialScreen_closeList(m->list, m->body)) {
            m->phase = m->next;
            mgsSpecialScreen_setListFrame(m->list, m->body, 0);
        }
        break;
    case 4:
        mgsSpecialScreen_drawBorder(m->top, m->header);
        Layout_setFlags(m->group, 8);
        if (!screenFade_isBusy()) {
            m->phase = -1;
            mgsSpecialScreen_setBorderFrame(m->top, m->header, 0);
        }
        break;
    }
}
