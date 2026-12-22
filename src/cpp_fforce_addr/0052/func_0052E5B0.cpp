/* matching device: -fforce-addr keeps the address of the next message ahead of the text selection. */
/* Per-frame update of the memory card menu: slot check, save and load prompts, and the closing fade.
 * Names are inferred from the prompt texts and the callees. */
#include "common.h"

/* matching device: the copy reads plain quadwords and writes union members, which gives the retail store order. */
struct Name {
    union {
        u128 bits;
        char first;
    } part[2];

    Name(const Name &other)
    {
        const u128 *source = (const u128 *)&other;
        part[0].bits = source[0];
        part[1].bits = source[1];
    }
};

struct Message {
    u8 pad00[0x40];
    s32 handle;
    u8 pad44[0xC];
};
struct Icon {
    u8 pad00[0x20];
    f32 frame;
    bool visible;
    u8 pad25[3];
    f32 speed;
    u8 pad2C[0x14];
    s64 flags;
};
struct Choice {
    u8 pad00[0x10];
    s32 selected;
    u8 pad14[0xC];
};
struct Task;
struct Loader {
    s32 unk0;
    Task *task;
    u8 pad08[8];
    s32 kind;
    s32 unk14;
    /* matching device: the getter keeps the tests of the question separate. */
    s32 question() const { return kind; }
};
struct SaveData {
    u8 pad00[4];
    s32 magic, used;
    s32 size;
    u8 body[1];
};
struct Slot { SaveData *data; u8 pad04[0xC]; };
struct Saver {
    s32 op, step, unk8, slot;
    u8 pad10[0x2C];
    u8 resume;
    bool found;
    u8 pad3E[2];
    s32 result;
    u8 pad44[4];
    Slot slots[6];

    SaveData *data() const { return *(SaveData *const volatile *)&slots[slot].data; }
};
struct Window { u8 pad00[0x60]; };
struct Cursor { u8 pad00[0x10]; };
struct Card {
    u8 pad00[0x10];
    bool done;
    u8 pad11[0xF];
    s32 error;
    u8 pad24[0x10];
    s32 status;
    u8 pad38[4];
    s32 space;
    u8 pad40[4];
    s32 formatted;
};

/* matching device: the saved copy sits in a struct so its store stays ahead of the resume test. */
struct Holder { void *data; };

extern "C" {
extern f32 D_00635488;
extern s32 D_00649910;
extern Holder D_006923E0;
extern u8 D_00699D38[];
extern Card D_00771530;
extern s8 D_0072C798;
extern const char *D_006B0160[6];
extern const Name D_006F1A80, D_006F1AA0, D_006F1AC0, D_006F1AE0, D_006F1B00, D_006F1B20, D_006F1B40, D_006F1B60;
extern const Name D_006F1BB0, D_006F1BD0, D_006F1BF0, D_006F1C10, D_006F1C30, D_006F1C50, D_006F1C70, D_006F1C90;
extern const Name D_006F1CB0, D_006F1CD0;
extern const char D_006F1CF0[], D_006F1CF8[], D_006F1D08[], D_006F1D18[], D_006F1D30[], D_006F1D40[], D_006F1D50[];
extern const char D_006F1D60[], D_006F1D70[], D_006F1D88[], D_006F1D98[], D_006F1DB0[], D_006F1DB8[], D_006F1DC0[];
extern const char D_006F1DD0[], D_006F1DE8[], D_006F1E00[], D_006F1E10[], D_006F1E20[], D_006F1E30[], D_006F1E40[];
/* matching device: names are passed by value here. The definitions take their address, which is the same call. */
void _ZdlPv(void *);
void *_Znwj(u32);
s32 func_001E497C(s32);
void func_0020862C();
s32 func_00236928();
void func_00237BE4(void *, void *, s32);
void func_002565D8(Card *);
s32 func_00256A3C(Card *);
void func_0026CD6C(f32);
void *func_00271668();
void func_002A7AF8(Task *);
bool func_002A7B6C(Task *);
s32 func_002A7B78(Task *);
void func_002B44C4(Icon *, const char *);
void func_002B472C(Icon *, const char *);
void func_002B4EC4(Icon *, const char *, f32, f32, f32);
void func_002B5508(Window *);
s32 func_002B55C0(Window *);
void func_002B5774(Message *, const char *, const char *);
void func_002B5AB0(Message *);
void func_002B5AFC(Message *, s32);
void func_0031A540(Name, s32, s32, u32, s32, s32, s32);
s32 func_00362178(Name);
s32 func_003704E8(s32);
void func_00371424(void *, const Name *, s32);
s32 func_0038AA78(void *, s32);
void func_0038C444(Cursor *, s32);
void func_0038C6B4(Cursor *);
void func_0052FB10(Saver *);
void func_005300E4(Saver *);
void func_00530158(Saver *);
void func_005301D8(Saver *);
s32 func_00530230(Saver *);
void func_005302A4(Loader *, Cursor *, Window *, s32);
void func_00530460(Loader *);
void func_00531284(Choice *);
void func_00530F64(Choice *, s32);
}
struct Icons;
extern "C" {
void func_00530544(Icons *);
void func_00530C7C(Icons *);
void func_00530E54(Icons *, s32);
}

static inline bool pressed(Message &message) { return (u8)func_001E497C(func_003704E8(message.handle)); }

struct Icons {
    u8 pad00[0xC];
    Icon *cursor, *first, *second;
    u8 pad18[8];
    Message label;
    s32 slot, played;
    u8 last;
    u8 pad79[7];

    void clear()
    {
        for (s32 i = 0; i < 6; i++) {
            const char *name = D_006B0160[i];
            func_002B472C(cursor, name);
        }
        cursor->speed = 0.0f;
        cursor->frame = 0.0f;
    }
};

/* The Japanese version has no notice about the game mode of the save (state 10 of the later versions) and only two
   questions before saving, not four. The states and questions after them have lower numbers there. */
#ifdef VERSION_SCPS_15096
enum { STATE_FADE = 10, STATE_CLOSED = 11 };
enum { ASK_LOAD = 4, ASK_QUIT = 5 };
#define ASKS_TO_SAVE(kind) ((kind) == 3 || (kind) == 2)
#else
enum { STATE_MODE_NOTICE = 10, STATE_FADE = 11, STATE_CLOSED = 12 };
enum { ASK_LOAD = 6, ASK_QUIT = 7 };
#define ASKS_TO_SAVE(kind) ((kind) == 3 || (kind) == 4 || (kind) == 5 || (kind) == 2)
#endif

struct Menu {
    u8 pad00[5];
    bool active;
    u8 pad06[2];
    s32 state;
    bool entered;
    u8 pad0D[3];
    s32 mode;
    u8 pad14[0xC];
    f32 timer;
    bool warned;
    u8 pad25[3];
    const char *next;
    u8 pad2C[4];
    Message message, warning;
    Choice choice;
    Icons icons;
    Loader loader;
    Saver saver;
    Window windows[7];
    Cursor cursor;

    void show(const char *text) { func_002B5774(&message, D_006F1CF0, text); }
    void open(s32 kind) { func_005302A4(&loader, &cursor, &windows[5], kind); }
    void hideIcons()
    {
        icons.cursor->flags = 0;
        func_002B44C4(icons.cursor, D_006F1DB0);
        func_002B4EC4(icons.cursor, D_006F1DB8, 0.5f, 0.5f, 0.5f);
        icons.first->visible = false;
        icons.second->visible = false;
        func_002B5AB0(&icons.label);
    }
    bool showNext()
    {
        if (next) {
            show(next);
            func_002B5AFC(&message, 1);
            next = NULL;
        }
        return pressed(message);
    }
};

static inline void release(Loader &loader)
{
    Task *task = loader.task;
    if (task) {
        func_002A7AF8(task);
        _ZdlPv(task);
    }
    loader.task = NULL;
}

static inline bool holdsSave(const SaveData *data) { return data->magic == 0x334753 && data->used; }
static inline bool finished(Loader &loader) { return loader.task ? func_002A7B6C(loader.task) : true; }
static inline bool accepted(Loader &loader) { return loader.task ? !func_002A7B78(loader.task) : false; }

static inline void enable(void *table, Name key)
{
    /* matching device: set the flag argument before the table argument. */
    register s32 enabled asm("a2") = 1;
    func_00371424(table, &key, enabled);
}

extern "C" void func_0052E5B0(Menu *self)
{
    if (!self->active)
        return;
    if (!D_0072C798) {
        func_002565D8(&D_00771530);
        D_0072C798 = 1;
    }
    Card &card = D_00771530;
    u8 *pad = D_00699D38;
    switch (self->state) {
    case 0:
        if (func_002B55C0(&self->windows[3])) {
            if (self->mode == 1) {
                if (self->entered) {
                    self->show(D_006F1CF8);
                    self->entered = false;
                }
                if (card.status != -1) {
                    func_002B5AB0(&self->message);
                    self->entered = true;
                    if (card.status != 2) {
                        func_002B5774(&self->warning, D_006F1CF0, D_006F1D08);
                        self->open(0);
                        self->entered = true;
                        self->state = 4;
                    } else {
                        self->show(D_006F1CF8);
                        func_005300E4(&self->saver);
                        self->state = 1;
                    }
                }
            } else {
                self->state = 2;
            }
        }
        break;
    case 1: {
        Saver &saver = self->saver;
        func_0052FB10(&saver);
        if (self->saver.step)
            break;
        bool saving = self->choice.selected == 1;
        release(self->loader);
        self->entered = true;
        s32 op = self->saver.op;
        if (op == 1) {
            bool close = false;
            if (card.status != 2) {
                self->state = 0;
                self->entered = false;
                break;
            }
            if (!self->saver.found && card.formatted && card.space < 0x77) {
                func_002B5774(&self->warning, D_006F1CF0, D_006F1D18);
                self->open(0);
                self->entered = true;
                self->state = 4;
            } else {
                close = true;
            }
            if (close) {
                if (self->saver.found) {
                    void *sounds = func_00271668();
                    enable(sounds, D_006F1A80);
                    func_005301D8(&saver);
                }
                func_002B5AB0(&self->message);
                func_00530230(&saver);
                self->active = false;
                self->state = STATE_CLOSED;
            }
        } else if (op == 0) {
            if (card.status == 2) {
                if (saving) {
                    self->show(D_006F1D30);
                    self->state = 3;
                } else if (self->saver.found) {
                    self->show(D_006F1D40);
                    self->state = 3;
                } else {
                    self->state = 7;
                    self->next = D_006F1D50;
                }
            } else {
                self->state = 7;
                self->next = D_006F1D60;
            }
        } else if (op == 3) {
            self->next = D_006F1D70;
            self->state = 8;
            func_00362178(D_006F1AA0);
        } else if (self->saver.result < 0) {
            self->state = 7;
            self->next = D_006F1D88;
        } else {
            func_00530544(&self->icons);
            self->next = D_006F1D98;
            self->state = 9;
            func_00362178(D_006F1AC0);
        }
        break;
    }
    case 2: {
        if (self->entered) {
            func_00530F64(&self->choice, 1);
            func_00530E54(&self->icons, 0);
            self->hideIcons();
            func_0038C444(&self->cursor, 1);
            self->entered = false;
        }
        bool leave = false;
        if (func_0038AA78(pad, 0) == 5) {
            func_00362178(D_006F1AE0);
            if (self->choice.selected == 0) {
                leave = true;
            } else {
                self->entered = true;
                if (card.status == 2) {
                    func_002B5AB0(&self->message);
                    func_00530158(&self->saver);
                    self->show(D_006F1CF8);
                    self->state = 1;
                } else {
                    self->state = 7;
                    self->next = D_006F1DC0;
                }
            }
        } else if (func_0038AA78(pad, 0) == 6) {
            func_00362178(D_006F1B00);
            leave = true;
        }
        if (leave) {
            if (self->mode == 2) {
                self->entered = true;
                self->state = 4;
                self->open(ASK_QUIT);
            } else {
                func_002B5AB0(&self->message);
                self->active = false;
                self->entered = true;
                self->state = STATE_CLOSED;
            }
        }
        func_00531284(&self->choice);
        break;
    }
    case 3:
        if (self->entered) {
            self->icons.slot = func_00530230(&self->saver);
            func_00530544(&self->icons);
            func_00530F64(&self->choice, 0);
            func_00530E54(&self->icons, 1);
            self->entered = false;
            func_002B5AFC(&self->message, 0);
        }
        if (func_0038AA78(pad, 0) == 5) {
            bool saving = self->choice.selected == 1;
            bool used = holdsSave(self->saver.slots[self->icons.slot].data);
            if (saving || used) {
                func_00362178(D_006F1B20);
                self->state = 4;
                self->entered = true;
#ifdef VERSION_SCPS_15096
                /* matching device: open() is written out here; the call of it is one instruction shorter. */
                func_005302A4(&self->loader, &self->cursor, &self->windows[5], saving ? (used ? 3 : 2) : ASK_LOAD);
#else
                if (saving) {
                    if (used) {
                        s32 current = func_00236928();
                        if (current == self->icons.last) {
                            self->open(3);
                        } else {
                            self->next = current ? D_006F1DD0 : D_006F1DE8;
                            self->state = STATE_MODE_NOTICE;
                        }
                    } else {
                        self->open(2);
                    }
                } else {
                    self->open(ASK_LOAD);
                }
#endif
            } else {
                func_00362178(D_006F1B40);
            }
        } else if (func_0038AA78(pad, 0) == 6) {
            func_00362178(D_006F1B60);
            self->icons.clear();
            self->entered = true;
            self->state = 2;
        }
        if (card.status != 2) {
            self->icons.clear();
            func_00530E54(&self->icons, 0);
            self->hideIcons();
            func_0038C444(&self->cursor, 0);
            self->next = D_006F1D60;
            self->entered = true;
            self->state = 7;
        }
        func_00530C7C(&self->icons);
        break;
    case 4: {
        if (self->entered) {
            func_0038C444(&self->cursor, 0);
            func_00530F64(&self->choice, 0);
            func_00530E54(&self->icons, 0);
            self->entered = false;
        }
        bool cancelled = false;
        if (finished(self->loader)) {
            if (self->loader.question() == ASK_QUIT) {
                if (accepted(self->loader)) {
                    func_002B5AB0(&self->message);
                    self->hideIcons();
                    release(self->loader);
                    self->state = STATE_CLOSED;
                    self->active = false;
                } else {
                    release(self->loader);
                    func_0038C444(&self->cursor, 1);
                    func_00530F64(&self->choice, 1);
#ifndef VERSION_SCPS_15096
                    self->icons.clear();
                    self->entered = true;
#endif
                    self->state = 2;
                }
                break;
            } else if (self->loader.question() == 1) {
                if (accepted(self->loader)) {
                    func_002B5AB0(&self->message);
                    release(self->loader);
                    func_0038C444(&self->cursor, 0);
                    self->entered = true;
                    self->show(D_006F1E00);
                    self->state = 6;
                    break;
                }
                cancelled = true;
            } else if (accepted(self->loader)) {
                if (self->mode == 1) {
                    func_002B5AB0(&self->warning);
                    func_002B5AB0(&self->message);
                    release(self->loader);
                    func_00530230(&self->saver);
                    self->active = false;
                    self->state = STATE_CLOSED;
                } else {
                    func_002B5AB0(&self->message);
                    release(self->loader);
                    func_0038C444(&self->cursor, 1);
                    self->entered = true;
                    self->state = 5;
                    break;
                }
            } else {
                cancelled = true;
                if (self->mode == 2 && ASKS_TO_SAVE(self->loader.question())) {
                    release(self->loader);
                    self->open(ASK_QUIT);
                    break;
                }
            }
        }
        if (cancelled) {
            func_00362178(D_006F1BB0);
            func_002B5AB0(&self->message);
            release(self->loader);
            if (self->mode == 1) {
                func_002B5AB0(&self->warning);
                self->entered = true;
                func_0038C444(&self->cursor, 0);
                self->state = 0;
                break;
            }
            bool saving = self->choice.selected == 1;
            self->show(saving ? D_006F1D30 : D_006F1D40);
            func_00530E54(&self->icons, 1);
            self->entered = false;
            func_002B5AFC(&self->message, 0);
            func_0038C444(&self->cursor, 1);
            self->state = 3;
        }
        if (self->mode != 1 && card.status != 2 && self->loader.question() != ASK_QUIT) {
            func_002B5AB0(&self->message);
            release(self->loader);
            func_00530E54(&self->icons, 0);
            self->hideIcons();
            func_0038C444(&self->cursor, 0);
            self->icons.clear();
            self->next = D_006F1D60;
            self->entered = true;
            self->state = 7;
        }
        func_00530460(&self->loader);
        break;
    }
    case 5:
        if (card.status == -1)
            break;
        if (card.status == 2) {
            bool saving = self->choice.selected == 1;
            s32 slot = self->icons.slot;
            func_00362178(D_006F1BD0);
            if (card.formatted) {
                if (saving) {
                    if (!self->saver.found && card.space < 0x77) {
#ifndef VERSION_SCPS_15096
                        func_0038C444(&self->cursor, 0);
#endif
                        self->state = 7;
                        self->next = D_006F1E20;
                        break;
                    }
                    self->show(D_006F1E10);
                    self->saver.slot = slot;
                    self->saver.op = 2;
                    self->saver.step = 1;
                } else {
                    self->show(D_006F1E30);
                    self->saver.slot = slot;
                    self->saver.op = 3;
                    self->saver.step = 6;
                }
                self->saver.result = 0;
                func_0038C444(&self->cursor, 0);
                self->state = 1;
            } else if (saving) {
                self->entered = true;
                self->state = 4;
                self->open(1);
            }
        } else {
            self->state = 7;
            self->next = D_006F1D60;
        }
        break;
    case 6:
        if (self->entered) {
            if (func_00256A3C(&card))
                self->entered = false;
        } else if (card.done) {
            if (card.error < 0) {
                self->state = 7;
                self->next = D_006F1E40;
            } else {
                self->show(D_006F1E10);
                self->saver.slot = self->icons.slot;
                self->saver.op = 2;
                self->saver.step = 1;
                self->saver.result = 0;
                self->entered = true;
                func_0038C444(&self->cursor, 0);
                self->state = 1;
            }
        }
        break;
    case 7:
        if (self->showNext()) {
            func_00362178(D_006F1BF0);
            func_002B5AFC(&self->message, 0);
#ifndef VERSION_SCPS_15096
            func_0038C444(&self->cursor, 1);
            func_00530F64(&self->choice, 1);
#endif
            self->state = 2;
        }
        break;
    case 8:
        if (self->showNext()) {
            Saver *saver = &self->saver;
            void *copy = _Znwj(8);
            /* matching device: read the slot pointer once for the size and again for the contents. */
            s32 size = saver->data()->size;
            func_00237BE4(copy, saver->data()->body, size);
            D_006923E0.data = copy;
            if (self->saver.resume)
                func_0020862C();
            self->active = false;
            self->state = STATE_CLOSED;
        }
        break;
    case 9:
        if (self->showNext()) {
            func_00362178(D_006F1C10);
            func_002B5AFC(&self->message, 0);
            func_002B5AB0(&self->message);
            self->hideIcons();
            bool close = false;
            if (self->mode != 2 && self->icons.played >= 100) {
                self->entered = true;
                self->state = STATE_FADE;
            } else {
                close = true;
            }
            if (close) {
                self->active = false;
                self->state = STATE_CLOSED;
            }
        }
        break;
#ifndef VERSION_SCPS_15096
    case STATE_MODE_NOTICE:
        if (self->next) {
            self->show(self->next);
            func_002B5AFC(&self->message, 1);
            func_0038C444(&self->cursor, 0);
            func_00530E54(&self->icons, 0);
            self->next = NULL;
        }
        if (pressed(self->message)) {
            func_00362178(D_006F1C30);
            func_002B5AFC(&self->message, 0);
            func_0038C444(&self->cursor, 1);
            self->state = 4;
            self->entered = true;
            self->open(func_00236928() ? 4 : 5);
        }
        break;
#endif
    case STATE_FADE:
        if (self->entered) {
            func_0026CD6C(0.5f);
            func_00362178(D_006F1C50);
            self->warned = false;
            self->entered = false;
            self->timer = 1.0f;
        }
        func_0031A540(D_006F1C70, 0x7000, 0x7200, 0x80808080, -1, 14, 0);
        self->timer -= D_00635488;
        if (self->timer < 0.0f)
            self->timer = 0.0f;
        if (self->timer < 0.5f && !self->warned) {
            if (!D_00649910)
                func_00362178(D_006F1C90);
            else
                func_00362178(D_006F1CB0);
            self->warned = true;
        }
        if (func_0038AA78(pad, 0) == 5 && self->timer == 0.0f) {
            func_00362178(D_006F1CD0);
            self->active = false;
            self->state = STATE_CLOSED;
        }
        break;
    case STATE_CLOSED:
        return;
    }
    func_002B5508(&self->windows[0]);
    func_002B5508(&self->windows[1]);
    func_002B5508(&self->windows[2]);
    func_002B5508(&self->windows[3]);
    func_002B5508(&self->windows[4]);
    func_002B5508(&self->windows[5]);
    func_002B5508(&self->windows[6]);
    func_0038C6B4(&self->cursor);
}
