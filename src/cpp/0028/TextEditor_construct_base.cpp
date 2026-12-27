// TextEditor_construct_base and TextEditor_construct: constructor of the scene class whose vtable is at 0x006AF958 (base-object and
// complete-object copies).
#include "common.h"
#include "name_entry_panel.h"

extern "C" {
extern const char D_00691FC0[]; // " "
extern char *strcpy(char *, const char *);
}

struct TaskListBase { virtual void key(); virtual ~TaskListBase() throw(); };
struct TaskList : TaskListBase {
    TaskList() throw();
    virtual void key();
    virtual ~TaskList() throw();
    u8 pad004[0x234];
};
struct CursorGrid {
    void *owned_buffer;
    CursorGrid() throw();
    virtual void key();
    virtual ~CursorGrid() throw();
    u8 pad008[0x14];
};
struct YesNoMenu {
    YesNoMenu() throw();
    virtual ~YesNoMenu() throw();
};
struct Pair {
    s32 a, b;
    Pair() : a(0), b(0) {}
};

extern "C" void CursorGrid_setSize(CursorGrid *, s32, s32, s32, s32) throw();

/* The panel of name_entry_panel.h with its base class and the classes of its members. */
struct TextEditor : TaskList {
    s32 side;
#ifndef VERSION_SCPS_15096
    /* These four members are not in the Japanese version. */
    s32 lineLength;
    f32 offset;
    u8 pad244[0xC];
    u128 letterSize;
    f32 pitch;
#endif
    s32 banks[2];
    s32 loaded0, loaded1;
    s32 dirty[5];
    s32 layouts[5];
    s32 fade;
    u8 pad2A0[0xBC];
    s32 mode;
    s32 cursor;
#ifndef VERSION_SCPS_15096
    u8 pad364[0xC];
    u128 markPlace; /* not in the Japanese version */
#endif
    CursorGrid keys;
    s32 tap;
    s32 lastX, lastY;
    u8 pad3A8[8];
    bool joined; /* the first byte of the text */
    u8 pad3B1[NAME_SLOTS * 8 - 1];
    char text[NAME_SLOTS][8];
    Pair label;
    u8 pad6B8[4];
    YesNoMenu choice __attribute__((aligned(16))); /* the start of a menu object, which holds vectors */
    TextEditor();
    virtual void key();
    virtual ~TextEditor() throw();
};

TextEditor::TextEditor()
{
    joined = false;
    for (s32 i = 0; i < NAME_SLOTS; i++) {
        strcpy(text[i], D_00691FC0);
    }
    for (s32 i = 0; i < 5; i++) {
        dirty[i] = 0;
        layouts[i] = 0;
    }
    fade = 0;
#ifdef VERSION_SCPS_15096
    mode = 0; /* the later versions choose the first page of letters by the language, in TextEditor_open */
#endif
    cursor = 0;
    ::CursorGrid_setSize(&keys, 3, 4, 0, 0);
    tap = 0;
    lastX = -1;
    loaded0 = 0x22;
    lastY = -1;
    loaded1 = 0x22;
}
