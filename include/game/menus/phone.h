#ifndef GAME_MENUS_PHONE_H
#define GAME_MENUS_PHONE_H

/*
 * The picture of a call on the telephone: a window on the left and one on the right for the two who speak, and the text below.
 * Each phone in a stage (PersonalPhoneEntity) has one and runs it in every frame. A tag in the text says who is
 * speaking (phone_setSpeaker); the names it can give are in Phone_showSpeaker.
 */
#include "game/menus/parts.h"

/* One of the layouts, with its time. */
struct PhoneWindow {
    UiLayout *layout;
    f32 time;                       /* 0x04: frames */
    bool loops;                     /* 0x08: begins again at the end; the others stay there */

    PhoneWindow(UiLayout *layout_) : layout(layout_), time(0.0f), loops(true) {}
};

/* std::map<std::string, PhoneWindow *> of GCC 3.2: the windows by the names of their layouts ("ui_tel_leftwindow"). */
struct PhoneWindows {
    /* A name with its window. */
    struct Entry {
        char *name;                 /* the letters of a std::string */
        PhoneWindow *window;
    };
    struct Node {
        s32 color;
        Node *parent, *left, *right;
        Entry entry;                /* 0x10 */
    };

    Node *header;                   /* its parent is the root, left and right are the first and the last node */
    u32 count;
    s32 unused;                     /* place of the object that compares; it has no data */
};

/* The names of the phone in the stage: its own, its place, the key of its text, and "receiver" or "transmitter". The same as
 * PersonalPhoneEntitySettings (game/entity/PersonalPhoneEntity.h), which cannot be included together with parts.h. */
struct PhoneNames {
    simd::Octaword name, place, text, kind;
};

struct TexturePack;                 /* textures of a folder, PackDirectory_construct */

enum PhoneState {
    PHONE_CLOSED = 0,               /* waits for isWanted */
    PHONE_TALKING = 1,
    PHONE_CLOSING = 2,
    PHONE_OPENING = 3               /* the frame between closed and talking, in which the windows are loaded */
};

/* sizeof is 0xE0. */
struct Phone {
    const void **vtable;            /* destruct, delete, an empty function, update */
    bool unknown_04;
    bool isWanted;                  /* 0x05: the call shall begin; who sets it is not known yet */
    TexturePack *textures;          /* 0x08: of the folder "/etc/phone" */
    s32 textWindow;                 /* 0x0C: number of the text window */
    s32 state;                      /* 0x10: PhoneState */
    PhoneNames names;               /* 0x20 */
    s32 layer;                      /* 0xA0: of the sprites */
    s32 unknown_A4, unknown_A8;
    PhoneWindows windows;           /* 0xAC */
    bool isOpen;                    /* 0xB8 */
    s32 text;                       /* 0xBC: handle of the text */
    simd::Octaword speaker;         /* 0xC0: who speaks: "left", "right", ... */
};

extern "C" {
Phone *phone_create(const PhoneNames *names);
void phone_setSpeaker(simd::Octaword speaker);

void Phone_construct(Phone *self, const PhoneNames *names);
void Phone_destruct(Phone *self);
void Phone_delete(Phone *self);
void Phone_update(Phone *self);
void Phone_open(Phone *self);
void Phone_close(Phone *self);
void Phone_deleteWindows(Phone *self);
void Phone_showSpeaker(Phone *self, simd::Octaword speaker);
void PhoneWindow_advance(PhoneWindow *self);
}

#endif
