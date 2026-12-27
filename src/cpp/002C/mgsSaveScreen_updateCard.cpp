/* The step function of the network menu: it follows the connection state and shows one message per step. */
#include "common.h"
#include "screen_layout.h"

typedef int v4si __attribute__((vector_size(16)));

static inline s128 Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack the scalar lanes without a memory round trip. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

struct Name {
    s128 a, b;
};
struct Pad {
    u8 pad[0x10];
};
struct Track {
    s32 id, unk4, frame, unkC;
};
/* Set once the connection object exists.
   matching device: a one-member struct, so that the flag is read again after stores to the menu. */
struct Guard {
    char done;
};
/* The state of the network connection. */
struct Input {
    u8 pad0[0x10];
    u8 ready;
    u8 pad11[0x28 - 0x11];
    s32 option, unk2C, unk30, status, unk38, value, unk40, mode;
};
struct Menu {
    Track tracks[6];
    s32 frame, state, unk68, unk6C, mode, unk74, unk78, unk7C, unk80, value;
#ifdef VERSION_SCPS_15096
    s32 unk88, unk8C;
#else
    s32 unk88, unk8C, unk90;
#endif
    f32 timer;
    s32 unk98, unk9C, unkA0, status, handle;
};
struct Screen {
    u8 pad0[0x560];
    s32 selected, unk564, unk568, flags;
    u8 pad570[0x10];
    Menu menu;
};

extern "C" {
extern Guard D_0072C798;
extern Input D_00771530;
extern f32 game_pictureTime;
extern Pad menuKeys[];
extern const Name D_006FC5D0, D_006FC5F0, D_006FC610, D_006FC630, D_006FC650, D_006FC670, D_006FC690, D_006FC6B0;
extern const Name D_006FC6D0, D_006FC6F0, D_006FC710, D_006FC730, D_006FC750, D_006FC770, D_006FC790, D_006FC7B0;
extern const Name D_006FC7D0, D_006FC7F0;
extern const char D_006FC810[], D_006FC818[], D_006FC828[], D_006FC840[], D_006FC850[], D_006FC860[], D_006FC870[];
extern const char D_006FC888[], D_006FC8A0[], D_006FC8B8[], D_006FC8D0[], D_006FC8E8[], D_006FC8F8[], D_006FC910[];
extern const char D_006FC928[], D_006FC940[], D_006FC958[], D_006FC970[], D_006FC988[];
void MemoryCard_construct(Input *);
void MemoryCard_update(Input *);
void TextLabel_setShowsNextPage(void *, s32);
void TextLabel_ignoreButtons(void *);
/* matching device: the vector is s128 and the flag s32 here; the definition takes v4si and u8. */
/* matching device: the definition takes the name by value as a class passed by address; same registers. */
s32 text_create(const char *, const char *, const Name &);
void CTask_kill(void *);
/* matching device: the definition returns the object's address as s32. */
void *SHandle_h2p(s32);
s32 SHandle_isAlive(s32);
void mgsPlayStatus_storeTimeAndClearsCurrent();
/* matching device: declared throw() so that no exception table is made for the temporary name. */
Name Octaword_fromText(const char *) throw();
s32 sound_play(const Name &);
/* matching device: the definition returns void *; the value is compared with small numbers here. */
s32 MenuKeys_get(Pad *, s32);
void mgsSaveScreen_resetCard(Screen *);
s32 mgsSaveScreen_chooseAnswer(Screen *);
void mgsSaveScreen_checkStep(Screen *);
void mgsSaveScreen_formatStep(Screen *);
void mgsSaveScreen_readStep(Screen *);
void mgsSaveScreen_writeStep(Screen *);
s32 mgsSaveScreen_updateCard(Screen *self);
}

// The shared connection object, constructed on first use.
static inline Input *GetInput()
{
    if (!D_0072C798.done) {
        MemoryCard_construct(&D_00771530);
        D_0072C798.done = 1;
    }
    return &D_00771530;
}

static inline void Next(Menu *m, s32 state)
{
    m->frame = 0;
    m->state = state;
}

static inline void Close(Menu *m)
{
    if ((u8)SHandle_isAlive(m->handle)) {
        CTask_kill(SHandle_h2p(m->handle));
    }
}

static inline void Place(Menu *m)
{
    PLACE_LABEL(SHandle_h2p(m->handle), Vec4(64.0f, 128.0f, 1.0f, 1.0f));
    TextLabel_ignoreButtons(SHandle_h2p(m->handle));
    TextLabel_setShowsNextPage(SHandle_h2p(m->handle), 0);
}

static inline void Open(Menu *m, const char *message, const Name &name)
{
    Name key = name;

    m->handle = text_create(D_006FC810, message, key);
}

// Shows a question with two answers.
static inline void Ask(Screen *self, Menu *m)
{
    Place(m);
    m->unk8C = 1;
    m->frame++;
    self->flags |= 0x1C;
}

static inline void CheckOption(Screen *self)
{
    if (GetInput()->option) {
        self->flags |= 0x100;
    }
}

static inline s32 Dismissed()
{
    if (MenuKeys_get(menuKeys, 0) == 5 || MenuKeys_get(menuKeys, 0) == 6) {
        sound_play(Octaword_fromText(D_006FC8E8));
        return 1;
    }
    return 0;
}

s32 mgsSaveScreen_updateCard(Screen *self)
{
    Menu *m = &self->menu;
    u8 ready;

    self->flags |= 1;
    MemoryCard_update(GetInput());
    ready = GetInput()->ready;
    switch (self->menu.state) {
    case 0:
        m->state = 1;
        m->unk74 = 0;
        m->unk78 = 0;
        m->mode = 0;
        m->unk7C = 0;
        m->unk80 = 0;
        m->frame = 0;
        break;
    case 1:
        if (++m->frame == 1) {
            Open(m, D_006FC818, D_006FC5D0);
            Place(m);
            m->timer = 2.0f;
        }
        m->timer -= game_pictureTime;
        if (!(m->timer > 1.0f) && ready) {
            if (GetInput()->status == 2) {
                m->status = GetInput()->status;
                m->mode = GetInput()->mode;
                m->value = GetInput()->value;
                m->frame = 0;
                if (m->mode == 0) {
                    Next(m, 3);
                    for (s32 i = 0; i < 5; i++) {
                        m->tracks[i].id = 0;
                    }
                } else if (m->mode == 1) {
                    Next(m, 2);
                } else {
                    Next(m, 18);
                }
            } else {
                Next(m, 18);
            }
        }
        break;
    case 2:
        if (ready) {
            m->timer -= game_pictureTime;
            if (GetInput()->status == 0) {
                Next(m, 19);
            } else if (GetInput()->status == 2) {
                mgsSaveScreen_checkStep(self);
            } else {
                Next(m, 18);
            }
        }
        break;
    case 3:
        if (ready) {
            m->timer -= game_pictureTime;
            if (GetInput()->status == 0) {
                Next(m, 19);
            } else if (GetInput()->status == 2) {
                if (m->timer < 0.0f) {
                    Close(m);
                    Next(m, 4);
                    self->flags &= ~0x100;
                }
            } else {
                Next(m, 18);
            }
        }
        break;
    case 4:
        self->flags &= ~1;
        CheckOption(self);
        if (ready) {
            s32 flags = self->flags;

            if (flags & 2) {
                self->flags = flags & ~0x202;
                if (flags & 0x100) {
                    Next(m, 19);
                } else if (flags & 0x400) {
                    Next(m, 8);
                    self->flags &= ~0x400;
                } else if (self->unk568 == 0) {
                    if (m->tracks[self->selected].id) {
                        Next(m, 6);
                    }
                } else {
                    if (m->tracks[self->selected].id) {
                        self->flags |= 0x200;
                    }
                    Next(m, 5);
                }
            }
        }
        break;
    case 5:
        CheckOption(self);
        if (m->frame == 0) {
            if (m->tracks[self->selected].id) {
                Open(m, D_006FC828, D_006FC5F0);
            } else {
                Open(m, D_006FC840, D_006FC610);
            }
            Ask(self, m);
        } else if (m->frame >= 5) {
            if (!(self->flags & 0x18)) {
                s32 answer = mgsSaveScreen_chooseAnswer(self);

                if (answer >= 0) {
                    self->flags &= ~4;
                    Close(m);
                    if (self->flags & 0x100) {
                        Next(m, 19);
                    } else if (answer == 0) {
                        if (self->flags & 0x200) {
                            Next(m, 10);
                        } else {
                            Next(m, 9);
                        }
                    } else if (answer == 1) {
                        Next(m, 4);
                    }
                }
            }
        } else {
            m->frame++;
        }
        break;
    case 6:
        CheckOption(self);
        if (m->frame == 0) {
            Close(m);
            Open(m, D_006FC850, D_006FC630);
            Ask(self, m);
        } else if (m->frame >= 5) {
            if (!(self->flags & 0x18)) {
                s32 answer = mgsSaveScreen_chooseAnswer(self);

                if (answer >= 0) {
                    self->flags &= ~4;
                    Close(m);
                    if (answer == 0) {
                        if (self->flags & 0x100) {
                            Next(m, 19);
                        } else {
                            Next(m, 9);
                        }
                    } else if (answer == 1) {
                        Next(m, 4);
                    }
                }
            }
        } else {
            m->frame++;
        }
        break;
    case 7:
        CheckOption(self);
        if (m->frame == 0) {
            Close(m);
            Open(m, D_006FC860, D_006FC650);
            Ask(self, m);
        } else if (m->frame >= 5) {
            if (!(self->flags & 0x18)) {
                s32 answer = mgsSaveScreen_chooseAnswer(self);

                if (answer >= 0) {
                    self->flags &= ~4;
                    Close(m);
                    if (answer == 0) {
                        if (self->flags & 0x100) {
                            Next(m, 19);
                        } else {
                            Next(m, 14);
                        }
                    } else if (answer == 1) {
                        mgsSaveScreen_resetCard(self);
                    }
                }
            }
        } else {
            m->frame++;
        }
        break;
    case 8:
        if (m->frame == 0) {
            Close(m);
            Open(m, D_006FC870, D_006FC670);
            Ask(self, m);
        } else if (m->frame >= 5) {
            if (!(self->flags & 0x18)) {
                s32 answer = mgsSaveScreen_chooseAnswer(self);

                if (answer >= 0) {
                    self->flags &= ~4;
                    Close(m);
                    if (answer == 0) {
                        self->flags |= 0x1000;
                    } else if (answer == 1) {
                        mgsSaveScreen_resetCard(self);
                    }
                }
            }
        } else {
            m->frame++;
        }
        break;
    case 9:
        CheckOption(self);
        if (++m->frame == 1) {
            Close(m);
            Open(m, D_006FC818, D_006FC690);
            Place(m);
            m->timer = 2.0f;
        }
        m->timer -= game_pictureTime;
        if (!(m->timer > 1.0f) && ready) {
            if (self->flags & 0x100) {
                Next(m, 19);
            } else if (GetInput()->status == 2) {
                if (self->unk568 == 0) {
                    Next(m, 12);
                } else if (m->mode == 0) {
                    Next(m, 7);
                } else if (m->unk7C) {
                    Next(m, 10);
                } else if (m->value < 87) {
                    Next(m, 20);
                } else {
                    Next(m, 10);
                }
                Close(m);
            } else {
                Next(m, 18);
            }
        }
        break;
    case 10:
        if (++m->frame == 1) {
            Close(m);
            Open(m, D_006FC888, D_006FC6B0);
            Place(m);
            m->timer = 2.0f;
        }
        m->timer -= game_pictureTime;
        CheckOption(self);
        if (!(m->timer > 1.0f) && ready) {
            if (self->flags & 0x100) {
                Next(m, 22);
            } else if (GetInput()->status == 0) {
                Next(m, 22);
            } else if (GetInput()->status == 2) {
                Next(m, 11);
                mgsPlayStatus_storeTimeAndClearsCurrent();
            } else {
                Next(m, 22);
            }
        }
        break;
    case 11:
        if (ready) {
            CheckOption(self);
            m->timer -= game_pictureTime;
            if (self->flags & 0x100) {
                Next(m, 22);
            } else if (GetInput()->status == 0) {
                Next(m, 22);
            } else if (GetInput()->status == 2) {
                mgsSaveScreen_writeStep(self);
            } else {
                Next(m, 22);
            }
        }
        break;
    case 12:
        if (++m->frame == 1) {
            Open(m, D_006FC8A0, D_006FC6D0);
            Place(m);
            m->timer = 2.0f;
        }
        m->timer -= game_pictureTime;
        CheckOption(self);
        if (!(m->timer > 1.0f) && ready) {
            if (self->flags & 0x100) {
                Next(m, 23);
            } else if (GetInput()->status == 0) {
                Next(m, 23);
            } else if (GetInput()->status == 2) {
                Next(m, 13);
            } else {
                Next(m, 23);
            }
        }
        break;
    case 13:
        if (ready) {
            CheckOption(self);
            m->timer -= game_pictureTime;
            if (self->flags & 0x100) {
                Next(m, 23);
            } else if (GetInput()->status == 0) {
                Next(m, 23);
            } else if (GetInput()->status == 2) {
                mgsSaveScreen_readStep(self);
            } else {
                Next(m, 23);
            }
        }
        break;
    case 14:
        if (++m->frame == 1) {
            Open(m, D_006FC8B8, D_006FC6F0);
            Place(m);
            m->timer = 2.0f;
        }
        m->timer -= game_pictureTime;
        CheckOption(self);
        if (!(m->timer > 1.0f) && ready) {
            if (self->flags & 0x100) {
                Next(m, 21);
            } else if (GetInput()->status == 0) {
                Next(m, 21);
            } else if (GetInput()->status == 2) {
                Next(m, 15);
            } else {
                Next(m, 21);
            }
        }
        break;
    case 15:
        if (ready) {
            CheckOption(self);
            m->timer -= game_pictureTime;
            if (self->flags & 0x100) {
                Next(m, 21);
            } else if (GetInput()->status == 0) {
                Next(m, 21);
            } else if (GetInput()->status == 2) {
                mgsSaveScreen_formatStep(self);
            } else {
                Next(m, 21);
            }
        }
        break;
    case 16:
        CheckOption(self);
        if (++m->frame == 1) {
            Close(m);
            Open(m, D_006FC8D0, D_006FC710);
            Place(m);
            m->timer = 5.0f;
        }
        if (Dismissed()) {
            Close(m);
            Next(m, 4);
        }
        break;
    case 17:
        CheckOption(self);
        if (++m->frame == 1) {
            Close(m);
            Open(m, D_006FC8F8, D_006FC730);
            Place(m);
            m->timer = 5.0f;
        }
        if (Dismissed()) {
            Close(m);
            self->flags |= 0x2000;
        }
        break;
    case 18:
        if (++m->frame == 1) {
            Close(m);
            Open(m, D_006FC910, D_006FC750);
            Place(m);
            m->timer = 0.5f;
        }
        m->timer -= game_pictureTime;
        if (Dismissed()) {
            if (self->unk568 == 2) {
                Next(m, 8);
            } else {
                self->flags |= 0x1000;
            }
        }
        break;
    case 19:
        if (++m->frame == 1) {
            Close(m);
            Open(m, D_006FC928, D_006FC770);
            Place(m);
            m->timer = 0.5f;
        }
        m->timer -= game_pictureTime;
        if (Dismissed()) {
            mgsSaveScreen_resetCard(self);
        }
        break;
    case 20:
        if (++m->frame == 1) {
            Close(m);
            Open(m, D_006FC940, D_006FC790);
            Place(m);
            m->timer = 5.0f;
        }
        m->timer -= game_pictureTime;
        if (Dismissed()) {
            mgsSaveScreen_resetCard(self);
        }
        break;
    case 21:
        if (++m->frame == 1) {
            Close(m);
            Open(m, D_006FC958, D_006FC7B0);
            Place(m);
            m->timer = 5.0f;
        }
        m->timer -= game_pictureTime;
        if (Dismissed()) {
            mgsSaveScreen_resetCard(self);
        }
        break;
    case 22:
        if (++m->frame == 1) {
            Close(m);
            Open(m, D_006FC970, D_006FC7D0);
            Place(m);
            m->timer = 5.0f;
        }
        m->timer -= game_pictureTime;
        if (Dismissed()) {
            mgsSaveScreen_resetCard(self);
        }
        break;
    case 23:
        if (++m->frame == 1) {
            Close(m);
            Open(m, D_006FC988, D_006FC7F0);
            Place(m);
            m->timer = 5.0f;
        }
        m->timer -= game_pictureTime;
        if (Dismissed()) {
            mgsSaveScreen_resetCard(self);
        }
        break;
    }
    return 0;
}
