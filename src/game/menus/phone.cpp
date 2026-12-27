/*
 * The picture of a call on the telephone. See the header for its parts.
 *
 * The windows are in a std::map of GCC 3.2, whose functions stand at the end of the file. They are written out here, because the
 * compiler expands other parts of them in place than retail does when it makes them from the header <map>.
 */
#include "game/menus/phone.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef simd::Octaword Name;

struct FileManager;
struct FileList { void *entries; FileList() throw(); }; /* the files of a folder; the two functions of the loop below move through it */
struct Archive { s32 word; } __attribute__((aligned(16)));
struct LayoutEntry { const char *name; s32 unknown_04; const void *data; };
struct LayoutList { void *entries; s32 index; } __attribute__((aligned(16)));   /* the layouts of an archive */
struct TextLabel;
struct StatusEnergy;
struct GadgetButtons;
struct TextWindows { u8 windows[128][0x20]; };

extern "C" {
extern const void *Phone_vtable[], *ModalScreen_vtable[];   /* the second is the table of the base class */
extern bool phone_namesMemory;      /* never set in this file: the memory of a call would get the name "Phone" */
extern bool phone_speakerIsNew;
extern Name phone_newSpeaker;
extern StatusEnergy *D_006A3318;
extern GadgetButtons *gadgetButtons_instance;
/* matching device: weak, so that the compiler reads it again. */
extern TextWindows *windowManager __attribute__((weak));

void *_Znwj(u32) throw();
void _ZdlPv(void *) throw();
void operator_delete(void *);         /* delete */
void *operator_new(u32 size);      /* new for objects of a stage (probably) */
Name Octaword_fromText(const char *) throw();
void sound_play(const Name &) throw();       /* plays a sound */
void music_fadeTo(f32 volume, f32 seconds);    /* fades the music (probably) */
void StatusEnergy_fadeTo(StatusEnergy *, f32 opacity, f32 step);
void GadgetButtons_fadeTo(GadgetButtons *, f32 opacity, f32 step);
void screenFade_showBars(u8 atOnce);
void screenFade_hideBars();
void tutoController_close();
void MemoryManager_pushGroup(const char *name);
void MemoryManager_popGroup();

/* the files of a folder */
FileManager *fileReader();
s32 FileReader_listDirectory(FileManager *, FileList *, const char *folder, const char *type);
void FileList_construct(FileList *);
void FileList_destruct(FileList *);
s32 FileList_atEnd(FileList *);              /* is it at the end? */
const char *FileList_getName(FileList *);      /* the name of the present file */
s32 FileList_getData(FileList *);              /* the file itself */
void FileList_next(FileList *);             /* on to the next one */
void PackDirectory_construct(TexturePack *, const char *folder);      /* constructor: loads all textures of a folder; destructor */
void PackDirectory_destruct(TexturePack *);
void stageFiles_endPreload();                       /* waits until the files are read (probably) */

/* the layouts of an archive */
void PackageReader_construct(Archive *, s32 file);
void PackageReader_destruct(Archive *);
void PackageReader_getSection(Archive *, const char *type, LayoutList *);
void PackageSection_construct(LayoutList *);
void PackageSection_destruct(LayoutList *);
s32 PackageSection_getCount(LayoutList *);            /* how many */
LayoutEntry *PackageSection_getEntry(LayoutList *, s32 index);

/* sprites and layouts, see parts.h */
void spriteLayers_create(s32 layer, s32 textures, s32 sprites);
void spriteLayers_delete(s32 layer);
void Layout_visitPictures(UiLayout *);
void Layout_setFile(UiLayout *, const void *data);
void Layout_clear(UiLayout *);
void Layout_createSprites(UiLayout *, s32 layer);
void Layout_setFlags(UiLayout *, s32 flags);
void Layout_clearFlags(UiLayout *, s32 flags);
void Layout_setOpacity(UiLayout *, f32 opacity, u8);
void Layout_setPriority(UiLayout *, s32 priority);
void Layout_setOffset(UiLayout *, f32 x, f32 y);
void Layout_setPlaceFrame(UiLayout *, f32 time);
void Layout_setOpacityFrame(UiLayout *, f32 time);
void Layout_setTextureFrame(UiLayout *, f32 time);
void Layout_setScaleFrame(UiLayout *, f32 time, f32 x, f32 y);

/* the text windows, by number */
void WindowManager_construct(TextWindows *);
s32 WindowManager_open(TextWindows *, s32 kind, s32 layer);          /* opens one */
void WindowManager_close(TextWindows *, s32 window);                  /* closes it */
void WindowManager_setFrameOpacity(TextWindows *, s32 window, f32);
void WindowManager_setRect(TextWindows *, s32 window, f32 left, f32 top, f32 right, f32 bottom);
void WindowManager_showMessage(TextWindows *, s32 window, const char *file, const Name *key, const Name &style);
s32 WindowManager_getText(TextWindows *, s32 window);                   /* its text */
void WindowManager_setTextOpacity(TextWindows *, s32 window, f32);
void WindowManager_setTextSize(TextWindows *, s32 window, u128);
void WindowManager_setTextOffset(TextWindows *, s32 window, u128 size);

/* the text */
TextLabel *SHandle_h2p(s32 handle);
void textMemory_walkUsed();
void text_exists(const char *file, const Name *key);
void TextLabel_setListener(TextLabel *, const Name &style);
void TextLabel_setInstant(TextLabel *, s32 isInstant);
void TextLabel_setStays(TextLabel *, s32 stays);
void TextLabel_setCanHurry(TextLabel *, s32 canHurry);
void TextLabel_setCanSkip(TextLabel *, s32 canSkip);
void TextLabel_resetColorAfterText(TextLabel *);
s32 TextLabel_hasEnded(TextLabel *);             /* has the text ended? */
}

enum { PHONE_LAYER = 14 };

/* The layouts. There are two windows for the right side; "b" and "g" may stand for their colors. */
#define LEFT_WINDOW "ui_tel_leftwindow"
#define LEFT_TEXT "ui_tel_lefttalk"
#define RIGHT_WINDOW_B "ui_tel_rightwindow_b"
#define RIGHT_WINDOW_G "ui_tel_rightwindow_g"
#define RIGHT_TEXT "ui_tel_righttalk"

/* ---- std::string and std::map of GCC 3.2, as far as they are used here ------------------------------------------------ */

struct StringAllocator { StringAllocator() {} char pad; } __attribute__((aligned(16)));
struct StringStart { s32 length, capacity, references; };       /* stands in front of the letters */

/* matching device: the end of a string is a method that is called by hand, so that several strings share a place on the stack. */
struct String {
    char *letters;
    void end() throw();
} __attribute__((aligned(16)));

typedef PhoneWindows::Node Node;
typedef PhoneWindows::Entry Entry;

struct Iterator {
    Node *node;
    Iterator() {}
    Iterator(Node *node_) { node = node_; }
    Iterator(const Iterator &other) { node = other.node; }
};

/* What insert returns: where the entry is, and whether it is new. */
struct InsertResult {
    Iterator place;
    bool isNew;
    InsertResult(const Iterator &place_, const bool &isNew_) : place(place_), isNew(isNew_) {}
};

extern "C" {
void string_constructWithCString(String *, const char *text, const StringAllocator &) throw();    /* constructor */
void string_Rep_M_dispose(StringStart *, const StringAllocator &) throw();     /* frees the letters if nobody else has them */
void allocator_destruct_Char(StringAllocator *) throw();
void allocator_destruct_base_Char(String *) throw();
s32 string_compare(const String &, const String &);          /* compares, like strcmp */
void string_constructCopy(void *, const String *) throw();         /* copy */
void string_destruct(void *);                                 /* destructor */
void string_Alloc_hider_destruct(void *) throw();                         /* an empty one (probably) */
void tree_incrementIterator(Iterator *);                             /* on to the next node */
void _ZNSt22_Rb_tree_base_iterator12_M_decrementEv(Iterator *);                             /* back to the one before */
void *malloc(u32 size);                              /* malloc; the second is for the case that it fails */
void *malloc_alloc_oom_malloc(u32 size);
void free(void *);                                 /* free */

void PhoneWindows_createHeader(PhoneWindows *, void *unused);
void PhoneWindows_initHeader(PhoneWindows *);
void PhoneWindows_clear(PhoneWindows *);
void PhoneWindows_freeHeader(PhoneWindows *);
void PhoneWindows_erase(PhoneWindows *, Node *);
void PhoneWindows_freeNode(Node *, s32 count);
PhoneWindow *&PhoneWindows_at(PhoneWindows *, const String &name) throw();
Iterator PhoneWindows_find(PhoneWindows *, const String &name) throw();
void PhoneWindows_iterator(Iterator *, Node *) throw();
Iterator PhoneWindows_lowerBound(PhoneWindows *, const String &name) throw();
Iterator PhoneWindows_insertAt(PhoneWindows *, Iterator place, const Entry &) throw();
Iterator PhoneWindows_insertNode(PhoneWindows *, Node *child, Node *parent, const Entry &);
InsertResult PhoneWindows_insert(PhoneWindows *, const Entry &);
}

inline void String::end() throw()
{
    StringAllocator allocator;
    string_Rep_M_dispose((StringStart *)letters - 1, allocator);
    allocator_destruct_Char(&allocator);
    allocator_destruct_base_Char(this);
}

/* A string that ends by itself. */
struct OwnString : String {
    OwnString(const char *text, const StringAllocator &allocator = StringAllocator()) { string_constructWithCString(this, text, allocator); }
    ~OwnString() { end(); }
};

/* A loop over all windows: the present node and the end. */
struct Loop {
    Iterator present;
    u8 pad04[12];
    Node *end;
};

static inline void begin(Loop *loop, Phone *self)
{
    Node *header = self->windows.header;
    Node *first = header->left;
    loop->end = header;
    loop->present.node = first;
}

/* ---- Small helpers ------------------------------------------------------------------------------------------------------ */

inline FileList::FileList() throw() { FileList_construct(this); }

static inline UiLayout *newLayout()
{
    UiLayout *layout = (UiLayout *)_Znwj(sizeof(UiLayout));
    /* matching device: all written as pointers, so that the compiler may move them past reads of numbers. */
    void **members = (void **)layout;
    members[0] = 0;                 /* data */
    members[2] = 0;                 /* parts */
    members[1] = 0;                 /* partData */
    members[3] = 0;
    members[4] = 0;
    members[5] = 0;
    return layout;
}

static inline bool areEqual(const String &a, const String &b) throw() { return string_compare(a, b) == 0; }

static inline TextWindows *newTextWindows()
{
    TextWindows *windows = (TextWindows *)_Znwj(sizeof(TextWindows));
    WindowManager_construct(windows);
    return windows;
}

/* The window with this name. Retail searches it twice: the first result was only for a check that is not in the program. */
static inline PhoneWindow *getWindow(Phone *self, const String &name)
{
    PhoneWindows_find(&self->windows, name);
    Iterator end;
    PhoneWindows_iterator(&end, self->windows.header);
    return PhoneWindows_at(&self->windows, name);
}

/* Moves a window; x is a part of the width of the screen, so that -2 is outside. */
static inline void placeWindow(Phone *self, OwnString name, f32 opacity, f32 x)
{
    PhoneWindow *window = getWindow(self, name);
    Layout_setOpacity(window->layout, opacity, 0);
    Layout_setOffset(window->layout, x, 0.0f);
}

/* The same as placeWindow(self, name, 0, -2), but with a string that ends by hand. */
static inline void moveOut(Phone *self, const char *text) throw()
{
    String name;
    StringAllocator allocator;
    string_constructWithCString(&name, text, allocator);
    PhoneWindow *window = getWindow(self, name);
    Layout_setOpacity(window->layout, 0.0f, 0);
    Layout_setOffset(window->layout, -2.0f, 0.0f);
    name.end();
}

static inline f32 larger(f32 a, f32 b)
{
    f32 result;
    /* matching device: the maximum as one instruction, so that the comparison of two zeros stays. */
    asm("max.s %0,%1,%2" : "=f"(result) : "f"(a), "f"(b));
    return result;
}

/* Sets the animation of a window to a frame. */
static inline void setTime(Phone *self, OwnString name, f32 time)
{
    PhoneWindow *window = getWindow(self, name);
    window->time = larger(time, 0.0f) <? window->layout->data->length;
}

static inline bool isSpeaker(const Phone *self, const Name &name)
{
    return sameName(self->speaker.lo, name.lo) && sameName(self->speaker.hi, name.hi);
}

static inline bool isAtEnd(const LayoutList *list, s32 count) { return list->index >= count; }

static inline u128 makeVector(f32 x, f32 y, f32 z, f32 w)
{
    s128 zw = m2c_ee_ppacw_bits(w, z);
    s128 xy = m2c_ee_ppacw_bits(y, x);
    return m2c_ee_ppacw(zw, xy);
}

static inline void prepare(UiLayout *layout, const void *data, s32 layer) throw()
{
    Layout_setFile(layout, data);
    Layout_createSprites(layout, layer);
    Layout_clearFlags(layout, 4);
    Layout_setPriority(layout, 3);
    Layout_visitPictures(layout);
}

extern "C" {

/* ---- The call ----------------------------------------------------------------------------------------------------------- */

Phone *phone_create(const PhoneNames *names)
{
    Phone *self = (Phone *)operator_new(sizeof(Phone));
    Phone_construct(self, names);
    return self;
}

/* Called for a tag in the text (TextTagHandler_onSpeaker). The next frame of the call shows who it is. */
void phone_setSpeaker(Name speaker)
{
    phone_speakerIsNew = true;
    phone_newSpeaker = speaker;
}

/* Made by the compiler in retail: the constructors of the static objects of the file. */
void phone_initStatics(s32 isStart, s32 priority)
{
    if (((priority ^ 0xFFFF) | (isStart ^ 1)) == 0) {
        u128 *halves = (u128 *)&phone_newSpeaker;
        halves[0] = 0;
        halves[1] = 0;
    }
}

void phone_runInitStatics()
{
    phone_initStatics(1, 0xFFFF);
}

/* matching device: the names are copied by halves, because retail stores other members in between. */
#define COPY_NAME_HALF(i) ((u128 *)&self->names)[i] = ((const u128 *)names)[i]

/* matching device: a struct as an argument is passed by its address; this declaration saves the copy that C++ would make. */
void phone_setSpeakerAt(const Name *speaker) asm("phone_setSpeaker");

void Phone_construct(Phone *self, const PhoneNames *names)
{
    struct { u128 unused; Name nobody; } onStack;

    self->unknown_04 = false;
    PhoneWindows *windows = &self->windows;
    self->isWanted = false;
    COPY_NAME_HALF(0);
    self->textWindow = 0;
    self->state = PHONE_CLOSED;
    self->vtable = Phone_vtable;
    COPY_NAME_HALF(1);
    COPY_NAME_HALF(2);
    COPY_NAME_HALF(3);
    COPY_NAME_HALF(4);
    COPY_NAME_HALF(5);
    COPY_NAME_HALF(6);
    COPY_NAME_HALF(7);

    PhoneWindows_createHeader(windows, &onStack.unused);
    self->windows.count = 0;
    PhoneWindows_initHeader(windows);
    self->isOpen = false;
    self->speaker.lo = 0;
    self->speaker.hi = 0;
    self->text = 0;

    /* matching device: separate the member clears from the global reset. */
    asm("" : "+r"(self) : : "memory");
    phone_speakerIsNew = false;
    /* matching device: start a fresh quadword zero after the global store. */
    asm("" : "+r"(self) : : "memory");
    onStack.nobody.lo = 0;
    /* matching device: keep the member clear between the two stack stores. */
    asm("" : "+r"(self) : "m"(onStack.nobody.lo));
    *(TexturePack *volatile *)&self->textures = 0;
    *(volatile s128 *)&onStack.nobody.hi = 0;
    phone_setSpeakerAt(&onStack.nobody);
    self->unknown_A4 = 0;
    self->layer = 12;
    self->unknown_A8 = 0;
}

/* The third function of its table. */
void Phone_doNothing(Phone *)
{
}

/* Every frame, also while there is no call. */
void Phone_update(Phone *self)
{
    Loop i;

    switch (self->state) {
    case PHONE_CLOSED:
        if (self->isWanted) {
            stageFiles_endPreload();
            if (phone_namesMemory)
                MemoryManager_pushGroup("Phone");
            TexturePack *textures = (TexturePack *)_Znwj(0x40);
            PackDirectory_construct(textures, "/etc/phone");
            self->textures = textures;
            music_fadeTo(0.4f, 0.33f);
            self->state = PHONE_OPENING;
        }
        break;
    case PHONE_OPENING:
        Phone_open(self);
        self->state = PHONE_TALKING;
        break;
    case PHONE_CLOSING:
        Phone_close(self);
        break;
    case PHONE_TALKING:
        if (phone_speakerIsNew) {
            Phone_showSpeaker(self, phone_newSpeaker);
            phone_speakerIsNew = false;
        }
        for (begin(&i, self); i.present.node != i.end; tree_incrementIterator(&i.present), i.end = self->windows.header) {
            PhoneWindow *window = i.present.node->entry.window;
            UiLayout *layout = window->layout;
            f32 time = window->time;
            Layout_setFlags(layout, 8);
            Layout_setPlaceFrame(layout, time);
            Layout_setTextureFrame(layout, time);
            Layout_setScaleFrame(layout, time, 1.0f, 1.0f);
            Layout_setOpacityFrame(layout, time);
            PhoneWindow_advance(window);
        }
        if (TextLabel_hasEnded(SHandle_h2p(self->text))) {
            Phone_deleteWindows(self);
            self->state = PHONE_CLOSING;
        }
        break;
    }
}

TextWindows *phone_getTextWindows();

/* Ends the call: the music and the displays of the stage come back. */
void Phone_close(Phone *self)
{
    music_fadeTo(1.0f, 0.33f);
    tutoController_close();
    StatusEnergy_fadeTo(D_006A3318, 1.0f, 0.083f);
    GadgetButtons_fadeTo(gadgetButtons_instance, 1.0f, 0.083f);
    screenFade_hideBars();
    WindowManager_close(phone_getTextWindows(), self->textWindow);
    Phone_deleteWindows(self);
    spriteLayers_delete(PHONE_LAYER);
    TexturePack *textures = self->textures;
    self->isOpen = false;
    if (textures) {
        PackDirectory_destruct(textures);
        _ZdlPv(textures);
        self->textures = 0;
    }
    if (phone_namesMemory)
        MemoryManager_popGroup();
    self->state = PHONE_CLOSED;
    self->isWanted = false;
}

void Phone_destruct(Phone *self)
{
    self->vtable = Phone_vtable;
    if (self->isOpen)
        Phone_close(self);
    PhoneWindows_clear(&self->windows);
    PhoneWindows_freeHeader(&self->windows);
    self->vtable = ModalScreen_vtable;
}

void Phone_delete(Phone *self)
{
    self->vtable = Phone_vtable;
    if (self->isOpen)
        Phone_close(self);
    PhoneWindows_clear(&self->windows);
    PhoneWindows_freeHeader(&self->windows);
    self->vtable = ModalScreen_vtable;
    operator_delete(self);
}

/* The list of the text windows of the game, which is made when it is first needed. */
TextWindows *phone_getTextWindows()
{
    if (!windowManager) {
        TextWindows *windows = (TextWindows *)operator_new(sizeof(TextWindows));
        WindowManager_construct(windows);
        windowManager = windows;
    }
    return windowManager;
}

/* One frame further. */
void PhoneWindow_advance(PhoneWindow *self)
{
    f32 length = self->layout->data->length;
    if (self->loops) {
        f32 time = self->time;
        if (!(length - 1.0f <= time)) {
            self->time = time + 1.0f;
            return;
        }
        self->time = 0.0f;
        return;
    }
    f32 time = self->time;
    f32 next = length - 1.0f;
    if (!(next <= time))
        next = time + 1.0f;
    self->time = next;
}

/* Loads all layouts of the archives "ui_phone" in the folder, opens the text window and starts the text of this phone. The displays
 * of the stage disappear. The windows wait outside of the picture until somebody speaks. */
void Phone_open(Phone *self)
{
    self->isOpen = true;
    FileList files;
    FileReader_listDirectory(fileReader(), &files, (const char *)self->textures, "pck");
    spriteLayers_create(PHONE_LAYER, 64, 0);
    self->layer = PHONE_LAYER;
    for (; !FileList_atEnd(&files); FileList_next(&files)) {
        String wanted;
        StringAllocator wantedAllocator;
        string_constructWithCString(&wanted, "ui_phone", wantedAllocator);
        String name;
        StringAllocator nameAllocator;
        string_constructWithCString(&name, FileList_getName(&files), nameAllocator);
        /* matching device: the 64-bit flag keeps the byte mask on the comparison result. */
        s64 isWanted = (u8)areEqual(wanted, name);
        name.end();
        wanted.end();
        if (isWanted) {
            Archive archive;
            PackageReader_construct(&archive, FileList_getData(&files));
            LayoutList layouts;
            PackageSection_construct(&layouts);
            layouts.index = 0;
            PackageReader_getSection(&archive, "uis", &layouts);
            for (; !isAtEnd(&layouts, PackageSection_getCount(&layouts)); layouts.index++) {
                UiLayout *layout = newLayout();
                {
                    String key;
                    StringAllocator keyAllocator;
                    string_constructWithCString(&key, PackageSection_getEntry(&layouts, layouts.index)->name, keyAllocator);
                    PhoneWindow *window = new PhoneWindow(layout);
                    PhoneWindows_at(&self->windows, key) = window;
                    string_destruct(&key);
                }
                prepare(layout, PackageSection_getEntry(&layouts, layouts.index)->data, self->layer);
            }
            PackageSection_destruct(&layouts);
            PackageReader_destruct(&archive);
        }
    }

    if (!windowManager)
        windowManager = newTextWindows();
    TextWindows *windows = windowManager;
    self->textWindow = WindowManager_open(windows, 3, 3);
    textMemory_walkUsed();
    WindowManager_showMessage(windows, self->textWindow, "area", &self->names.text, Octaword_fromText("phone"));
    text_exists("monitor", &self->names.text);
    self->text = WindowManager_getText(windows, self->textWindow);
    TextLabel_setListener(SHandle_h2p(self->text), Octaword_fromText("phone"));
    TextLabel_setInstant(SHandle_h2p(self->text), 0);
    TextLabel_setStays(SHandle_h2p(self->text), 0);
    TextLabel_setCanHurry(SHandle_h2p(self->text), 1);
    TextLabel_setCanSkip(SHandle_h2p(self->text), 1);
#ifndef VERSION_SCPS_15096
    TextLabel_resetColorAfterText(SHandle_h2p(self->text));
#endif
    WindowManager_setFrameOpacity(windows, self->textWindow, 0.0f);
    WindowManager_setRect(windows, self->textWindow, 0.06f, 0.66f, 0.94f, 0.94f);
    WindowManager_setTextSize(windows, self->textWindow, makeVector(0.7f, 0.7f, 1.0f, 0.0f));
    WindowManager_setTextOffset(windows, self->textWindow, makeVector(0.0234375f, 0.017857142f, 1.0f, 0.0f));
    WindowManager_setTextOpacity(windows, self->textWindow, 1.0f);
    StatusEnergy_fadeTo(D_006A3318, 0.0f, 0.083f);
    GadgetButtons_fadeTo(gadgetButtons_instance, 0.0f, 0.083f);
    screenFade_showBars(0);

    {
        String left;
        StringAllocator leftAllocator;
        string_constructWithCString(&left, LEFT_WINDOW, leftAllocator);
        PhoneWindow *leftWindow = getWindow(self, left);
        String nameB;
        StringAllocator nameBAllocator;
        string_constructWithCString(&nameB, RIGHT_WINDOW_B, nameBAllocator);
        PhoneWindow *windowB = getWindow(self, nameB);
        String nameG;
        StringAllocator nameGAllocator;
        string_constructWithCString(&nameG, RIGHT_WINDOW_G, nameGAllocator);
        getWindow(self, nameG)->loops = false;
        windowB->loops = false;
        leftWindow->loops = false;
        nameG.end();
        nameB.end();
        left.end();
    }
    moveOut(self, RIGHT_WINDOW_B);
    moveOut(self, RIGHT_WINDOW_G);
    moveOut(self, RIGHT_TEXT);
    moveOut(self, LEFT_WINDOW);
    moveOut(self, LEFT_TEXT);
    FileList_destruct(&files);
}

void Phone_deleteWindows(Phone *self)
{
    Loop i;
    for (begin(&i, self); i.present.node != i.end; tree_incrementIterator(&i.present), i.end = self->windows.header) {
        PhoneWindow *window = i.present.node->entry.window;
        if (window) {
            Layout_clear(window->layout);
            UiLayout *layout = window->layout;
            if (layout) {
                Layout_clear(layout);
                _ZdlPv(layout);
            }
            _ZdlPv(window);
        }
    }
    PhoneWindows_clear(&self->windows);
}

/* Shows the windows of the one who speaks: "left", "right" or "right_b", "right_g". "reset" takes all away. Another name changes
 * nothing. */
void Phone_showSpeaker(Phone *self, Name speaker)
{
    self->speaker = speaker;
    if (isSpeaker(self, Octaword_fromText("reset"))) {
        placeWindow(self, LEFT_WINDOW, 0.0f, -2.0f);
        placeWindow(self, LEFT_TEXT, 0.0f, -2.0f);
        placeWindow(self, RIGHT_WINDOW_B, 0.0f, -2.0f);
        placeWindow(self, RIGHT_WINDOW_G, 0.0f, -2.0f);
        placeWindow(self, RIGHT_TEXT, 0.0f, -2.0f);
    } else if (isSpeaker(self, Octaword_fromText("left"))) {
        placeWindow(self, LEFT_WINDOW, 1.0f, 0.0f);
        setTime(self, LEFT_WINDOW, 0.0f);
        placeWindow(self, LEFT_TEXT, 1.0f, 0.0f);
        setTime(self, LEFT_TEXT, 0.0f);
        sound_play(Octaword_fromText("COM2_SYS_Gaget_System"));
    } else if (isSpeaker(self, Octaword_fromText("right")) || isSpeaker(self, Octaword_fromText("right_b"))) {
        placeWindow(self, RIGHT_WINDOW_B, 1.0f, 0.0f);
        setTime(self, RIGHT_WINDOW_B, 0.0f);
        placeWindow(self, RIGHT_TEXT, 1.0f, 0.0f);
        setTime(self, RIGHT_TEXT, 0.0f);
        sound_play(Octaword_fromText("COM2_SYS_Gaget_System"));
    } else if (isSpeaker(self, Octaword_fromText("right_g"))) {
        placeWindow(self, RIGHT_WINDOW_G, 1.0f, 0.0f);
        setTime(self, RIGHT_WINDOW_G, 0.0f);
        placeWindow(self, RIGHT_TEXT, 1.0f, 0.0f);
        setTime(self, RIGHT_TEXT, 0.0f);
        sound_play(Octaword_fromText("COM2_SYS_Gaget_System"));
    }
}

/* ---- The functions of std::map<std::string, PhoneWindow *>. They stand in the order of the program between those of the call. */

/* The node that is no window: its parent is the root. */
void PhoneWindows_createHeader(PhoneWindows *self, void *)
{
    self->header = 0;
    Node *header = (Node *)malloc(sizeof(Node));
    if (!header)
        header = (Node *)malloc_alloc_oom_malloc(sizeof(Node));
    self->header = header;
}

/* An empty tree. */
void PhoneWindows_initHeader(PhoneWindows *self)
{
    Node *header = self->header;
    header->color = 0;
    header->parent = 0;
    self->header->left = self->header;
    self->header->right = self->header;
}

void PhoneWindows_clear(PhoneWindows *self)
{
    if (self->count != 0) {
        PhoneWindows_erase(self, self->header->parent);
        self->count = 0;
        self->header->left = self->header;
        self->header->parent = 0;
        self->header->right = self->header;
    }
}

void PhoneWindows_freeHeader(PhoneWindows *self)
{
    free(self->header);
}

/* Frees a node and all below it. */
void PhoneWindows_erase(PhoneWindows *self, Node *node)
{
    while (node) {
        PhoneWindows_erase(self, node->right);
        Node *left = node->left;
        string_destruct(&node->entry.name);
        PhoneWindows_freeNode(node, 1);
        node = left;
    }
}

void PhoneWindows_freeNode(Node *node, s32 count)
{
    if (count)
        free(node);
}

}

static inline bool operator<(const String &a, const String &b) { return string_compare(a, b) < 0; }

/* matching device: the comparison of the map as an object, as in the original header. */
struct Less { bool operator()(const String &a, const String &b) const { return a < b; } };

static inline const String &nameOf(const Entry &entry) { return (const String &)entry; }
static inline const String &nameOf(const Node *node) { return nameOf(node->entry); }

/* An entry for insert, with a copy of the name. */
struct NewEntry : Entry {
    NewEntry(const String &name_, PhoneWindow *const &window_) { string_constructCopy(&name, &name_); window = window_; }
    ~NewEntry()
    {
        const StringAllocator &allocator = StringAllocator();
        string_Rep_M_dispose((StringStart *)name - 1, allocator);
        allocator_destruct_Char(const_cast<StringAllocator *>(&allocator));
        string_Alloc_hider_destruct(&name);
    }
};

/* matching device: a method of the map that passes the place on, which copies it once more. */
static inline Iterator insertAt(PhoneWindows *self, Iterator place, const Entry &entry)
{
    return PhoneWindows_insertAt(self, place, entry);
}

extern "C" {

/* The index operator: a name that is not there yet gets an entry without a window. */
PhoneWindow *&PhoneWindows_at(PhoneWindows *self, const String &name)
{
    Less less;
    Iterator i = PhoneWindows_lowerBound(self, name);
    if (i.node == Iterator(self->header).node || less(name, nameOf(i.node)))
        i = insertAt(self, i, NewEntry(name, 0));
    return i.node->entry.window;
}

/* The end if there is none. */
Iterator PhoneWindows_find(PhoneWindows *self, const String &name)
{
    Less less;
    Node *place = self->header;
    Node *node = self->header->parent;
    while (node) {
        if (!less(nameOf(node), name)) {
            place = node;
            node = node->left;
        } else {
            node = node->right;
        }
    }
    Iterator i = Iterator(place);
    return (i.node == Iterator(self->header).node || less(name, nameOf(i.node))) ? Iterator(self->header) : i;
}

void PhoneWindows_iterator(Iterator *self, Node *node)
{
    self->node = node;
}

/* The first entry whose name is not before this one. */
Iterator PhoneWindows_lowerBound(PhoneWindows *self, const String &name)
{
    Node *place = self->header;
    Node *node = place->parent;
    while (node) {
        if (string_compare(nameOf(node), name) >= 0) {
            place = node;
            node = node->left;
        } else {
            node = node->right;
        }
    }
    return Iterator(place);
}

/* Inserts an entry in front of a place, if it belongs there, or else where it belongs. */
Iterator PhoneWindows_insertAt(PhoneWindows *self, Iterator place, const Entry &entry)
{
    Less less;
    if (place.node == self->header->left) {
        if (self->count > 0 && less(nameOf(entry), nameOf(place.node)))
            return PhoneWindows_insertNode(self, place.node, place.node, entry);
        else
            return PhoneWindows_insert(self, entry).place;
    } else if (place.node == self->header) {
        if (less(nameOf(self->header->right), nameOf(entry)))
            return PhoneWindows_insertNode(self, 0, self->header->right, entry);
        else
            return PhoneWindows_insert(self, entry).place;
    } else {
        Iterator before = place;
        _ZNSt22_Rb_tree_base_iterator12_M_decrementEv(&before);
        bool isBetween;
        /* matching device: the assignment inside of the condition keeps the result as a byte. */
        if ((isBetween = (less(nameOf(before.node), nameOf(entry)) && less(nameOf(entry), nameOf(place.node))))) {
            if (before.node->right == 0)
                return PhoneWindows_insertNode(self, 0, before.node, entry);
            else
                return PhoneWindows_insertNode(self, place.node, place.node, entry);
        } else
            return PhoneWindows_insert(self, entry).place;
    }
}

/* Inserts an entry if its name is not there yet. PhoneWindows_insertNode, which puts the node into the tree, is in
 * the library folder src/lib/libstdcxx-3.2; PhoneWindows_createNode below makes the node. */
InsertResult PhoneWindows_insert(PhoneWindows *self, const Entry &entry)
{
    Less less;
    Node *parent = self->header;
    Node *node = self->header->parent;
    bool isBefore = true;
    while (node) {
        parent = node;
        isBefore = less(nameOf(entry), nameOf(node));
        node = isBefore ? node->left : node->right;
    }
    Iterator i = Iterator(parent);
    if (isBefore) {
        if (i.node == Iterator(self->header->left).node)
            return InsertResult(PhoneWindows_insertNode(self, node, parent, entry), true);
        else
            _ZNSt22_Rb_tree_base_iterator12_M_decrementEv(&i);
    }
    if (less(nameOf(i.node), nameOf(entry)))
        return InsertResult(PhoneWindows_insertNode(self, node, parent, entry), true);
    return InsertResult(i, false);
}

/* A new node with a copy of the entry. */
Node *PhoneWindows_createNode(PhoneWindows *, const Entry &entry)
{
    Node *node = (Node *)malloc(sizeof(Node));
    if (!node)
        node = (Node *)malloc_alloc_oom_malloc(sizeof(Node));
    Entry *to = &node->entry;
    if (to) {
        string_constructCopy(&to->name, &nameOf(entry));
        node->entry.window = entry.window;
    }
    return node;
}

}
