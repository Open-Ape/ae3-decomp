#include "common.h"

typedef struct { s128 a, b; } Key;

typedef struct Node {
    u8 pad0[0x8];
    struct Node *next;
    u8 pad0C[0x4];
    s32 flags;
} Node;

typedef struct {
    u8 pad0[0x8];
    Node *next;
    u8 pad0C[0x4];
    s32 flags;
    u8 pad14[0xC];
    u8 o20[0x20];
    u8 o40[0x20];
    u8 o60[0x20];
    u8 pad80[0xEC - 0x80];
    s32 owner;
    u8 padF0[0x10C - 0xF0];
    s32 a10C, a110, a114;
    u8 pad118[2];
    s16 step;
    u8 pad11C[0x124 - 0x11C];
    s32 mode;
    s32 handle;
    s32 view;
} Self;

void mgsTitleScreen_updateDances(Self *);
void mgsTitleScreen_drawCrop(Self *, s32, void *);
void mgsTitleScreen_closeLogo(Self *, s32, void *);
void mgsTitleScreen_openLogo(Self *, s32, void *);
void mgsTitleScreen_drawStart(Self *, s32, void *);
void mgsTitleScreen_setLogoFrame(Self *, s32, void *, s32);
s32 screenFade_isBusy(void);
void SoundStream_close(s32);
void screenFade_fromBlack(f32);
void screenFade_toBlack(f32);
u8 *mgsTitleMenu_create(s32);
s32 MenuKeys_get(void *, s32);
void Octaword_fromText(Key *, const char *);
void sound_play(Key *);
extern char menuKeys[];
extern char D_006FD330[];

/* Runs the title picture for one frame; start leads to the title menu after a fade, two other keys change how the
 * monkeys are drawn and the background colours. */
void mgsTitleScreen_update(Self *self)
{
    char *pad;
    Key key;
    mgsTitleScreen_updateDances(self);
    mgsTitleScreen_drawCrop(self, self->a10C, self->o20);
    if (self->mode & 0x4000) {
        mgsTitleScreen_closeLogo(self, self->a110, self->o40);
    } else {
        mgsTitleScreen_openLogo(self, self->a110, self->o40);
        if (self->mode & 0x8000)
            mgsTitleScreen_drawStart(self, self->a114, self->o60);
    }
    pad = menuKeys;
    switch (self->step) {
    case 0:
        if (MenuKeys_get(pad, 0) == 9) {
            if (self->mode & 0x8000) {
                screenFade_toBlack(3.0f);
                Octaword_fromText(&key, D_006FD330);
                sound_play(&key);
                self->step++;
                self->mode |= 0x4000;
            } else {
                mgsTitleScreen_setLogoFrame(self, self->a110, self->o40, 0xB4);
                self->mode |= 0x8000;
            }
        }
        if (MenuKeys_get(pad, 0) == 6)
            self->mode ^= 1;
        if (MenuKeys_get(pad, 0) == 7) {
            if (++self->view == 4)
                self->view = 0;
        }
        break;
    case 1: {
        Node *p;
        if (screenFade_isBusy())
            return;
        if (self->handle != -1)
            SoundStream_close(self->handle);
        screenFade_fromBlack(0.3f);
        mgsTitleMenu_create(self->owner);
        self->flags |= 6;
        for (p = self->next; p != 0; p = p->next)
            p->flags |= 6;
        break;
    }
    }
}
