/*
 * The window with a question and the choice between yes and no, and the screen that shows nothing but one such question.
 * include/game/menus/query_window.h tells how a menu uses them.
 */
#include "game/menus/query_window.h"
#include "name_compare.h"
#include "quadword_pair.h"

typedef int v4si __attribute__((vector_size(16)));

/* The list of the 128 text windows of the game. */
struct TextWindows {
    u8 windows[128][0x20];
};

struct LayoutLoader {};

extern "C" {
/* matching device: weak keeps the second load of the list in a branch delay slot. */
extern TextWindows *windowManager __attribute__((weak)); /* made when it is first needed */
extern LayoutLoader *boss_cutinLoader;        /* likewise */
extern MenuPad menuKeys[2];
extern const QuadwordPair yesNoWindow_textStyle; /* "query_window" */
extern const void *QueryScreen_vtable[];
extern const void *ModalScreen_vtable[];        /* the table of ModalScreen */

void *_Znwj(u32);
void _ZdlPv(void *);
void Octaword_fromText(simd::Octaword *, const char *);
s32 MenuKeys_get(MenuPad *, s32 repeat);
void sound_play(const simd::Octaword &);

/* text windows, by number */
void WindowManager_construct(TextWindows *);      /* constructor */
s32 WindowManager_open(TextWindows *, s32 kind, s32 layer);   /* opens one, returns its number */
void WindowManager_close(TextWindows *, s32 window);           /* closes it */
void WindowManager_setFrameOpacity(TextWindows *, s32 window, f32 opacity);
void WindowManager_setRect(TextWindows *, s32 window, f32 left, f32 top, f32 right, f32 bottom);
void WindowManager_showMessage(TextWindows *, s32 window, const char *file, const char *key, QuadwordPair style); /* its text */

/* layouts and the pointer, see parts.h */
void *LayoutFinder_find(LayoutLoader *, const char *name, const char *file, const char *node);
void Layout_setFile(UiLayout *, void *data);
void Layout_clear(UiLayout *);
void Layout_createSprites(UiLayout *, s32 layer);
void Layout_setFlags(UiLayout *, s32 flags);
void Layout_clearFlags(UiLayout *, s32 flags);
void Layout_setPictureOpacity(UiLayout *, s32 part, u8, f32 opacity);
s32 Layout_findPictureOrFirst(UiLayout *, const char *part);
void Layout_setOffset(UiLayout *, f32 x, f32 y);
u128 Layout_getPicturePoint(UiLayout *, s32 part, s32 corner);
void Layout_setPlaceFrame(UiLayout *, f32 time);
void MenuPointer_construct(Pointer *);
void MenuPointer_destruct(Pointer *);
#ifdef VERSION_SCPS_15096
void MenuPointer_load(Pointer *, s32 layer);
#else
void MenuPointer_load(Pointer *, s32 layer, const char *file, const char *node);
#endif
void MenuPointer_show(Pointer *, s32 isShown);
void MenuPointer_moveTo(Pointer *, f32 x, f32 y, f32 speed);
void MenuPointer_fadeTo(Pointer *, f32 opacity, f32 speed);
s32 MenuPointer_update(Pointer *);
void MenuPointer_draw(Pointer *);

void YesNoWindowImpl_construct(YesNoWindowImpl *self, const char *file, const char *key, s32 kind, bool beginsAtYes, bool hasButtonHelp);
void YesNoWindowImpl_destruct(YesNoWindowImpl *self);
void YesNoWindowImpl_update(YesNoWindowImpl *self);
void YesNoWindowImpl_draw(YesNoWindowImpl *self);
}

static const f32 FADE_STEP = 0.08f;     /* opacity for each frame: the window needs 13 frames */

enum { HELP_FRAMES = 10 };              /* the last frame of the picture with the buttons */

/* ---- Helpers --------------------------------------------------------------------------------------------------------- */

/* The first lane of a vector as a float. */
static inline f32 lowWord(u128 vector)
{
    f32 value;
    /* matching device: the compiler has no operation for this. */
    __asm__("sll %0,%1,0" : "=r"(value) : "r"(vector));
    return value;
}

/* One lane of a vector, as the classes of the game read it: 0 is x, 1 is y. */
struct ScreenPoint;

struct Lane {
    ScreenPoint *point;
    s32 index;

    Lane() {}
    Lane(ScreenPoint *p, s32 i) : point(p), index(i) {}
    operator f32() const;
};

struct ScreenPoint {
    u128 vector;

    Lane operator[](s32 i) { return Lane(this, i); }
    f32 x() const { return lowWord(vector); }
    f32 y() const { return lowWord((u128)__builtin_mips5900_prot3w((v4si)vector)); }
};

inline Lane::operator f32() const
{
    u128 shifted;
    /* matching device: the shift by a number of bytes that only the program knows. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(index * 4), "r"(point->vector));
    f32 value;
    /* matching device: the low word as a float. */
    __asm__("sll %0,%1,0" : "=r"(value) : "r"(shifted));
    return value;
}

extern "C" {
void simd_VectorElement_construct(Lane *, ScreenPoint *, s32 index);   /* the constructor of Lane as a call */
f32 simd_Vector_get(u128 vector, s32 index);              /* its value as a call */
}

static inline LayoutLoader *layoutLoader()
{
    if (!boss_cutinLoader)
        boss_cutinLoader = (LayoutLoader *)_Znwj(sizeof(LayoutLoader));
    return boss_cutinLoader;
}

static inline TextWindows *textWindows()
{
    if (!windowManager) {
        TextWindows *windows = (TextWindows *)_Znwj(sizeof(TextWindows));
        WindowManager_construct(windows);
        windowManager = windows;
    }
    return windowManager;
}

static inline bool isEmpty(const simd::Octaword &name)
{
    return emptyName(name.lo) && emptyName(name.hi);
}

static inline bool hasText(const simd::Octaword &name)
{
    return !isEmpty(name);
}

static inline UiLayout *newLayout()
{
    UiLayout *layout = (UiLayout *)_Znwj(sizeof(UiLayout));
    layout->data = 0;
    layout->parts = 0;
    layout->partData = 0;
    layout->pad0C[0] = 0;
    layout->pad0C[1] = 0;
    layout->pad0C[2] = 0;
    return layout;
}

/* Loads a layout for the layer 1 and hides it. */
static inline void loadLayout(UiLayout *&slot, const char *name)
{
    slot = newLayout();
    UiLayout *layout = slot;
    Layout_setFile(layout, LayoutFinder_find(layoutLoader(), name, "/static", "ui_static"));
    Layout_createSprites(layout, 1);
    Layout_clearFlags(slot, 4 | 8);
}

static inline void deleteLayout(UiLayout *layout)
{
    if (layout) {
        Layout_clear(layout);
        _ZdlPv(layout);
    }
}

static inline void deleteWindow(YesNoWindow *window)
{
    if (window) {
        YesNoWindow_destruct(window);
        _ZdlPv(window);
    }
}

extern "C" {

/* ---- YesNoWindow: hands everything on to its YesNoWindowImpl --------------------------------------------------------- */

static inline void construct(YesNoWindow *self, const char *file, const char *key, s32 kind, bool beginsAtYes, bool hasButtonHelp)
{
    YesNoWindowImpl *impl = (YesNoWindowImpl *)_Znwj(sizeof(YesNoWindowImpl));
    YesNoWindowImpl_construct(impl, file, key, kind, beginsAtYes, hasButtonHelp);
    self->impl = impl;
}

void YesNoWindow_construct_base(YesNoWindow *self, const char *file, const char *key, s32 kind, bool beginsAtYes, bool hasButtonHelp)
{
    construct(self, file, key, kind, beginsAtYes, hasButtonHelp);
}

void YesNoWindow_construct(YesNoWindow *self, const char *file, const char *key, s32 kind, bool beginsAtYes, bool hasButtonHelp)
{
    construct(self, file, key, kind, beginsAtYes, hasButtonHelp);
}

static inline void destruct(YesNoWindow *self)
{
    YesNoWindowImpl *impl = self->impl;
    if (impl) {
        YesNoWindowImpl_destruct(impl);
        _ZdlPv(impl);
    }
}

void YesNoWindow_destruct_base(YesNoWindow *self)
{
    destruct(self);
}

void YesNoWindow_destruct(YesNoWindow *self)
{
    destruct(self);
}

void YesNoWindow_update(YesNoWindow *self)
{
    YesNoWindowImpl_update(self->impl);
}

void YesNoWindow_draw(YesNoWindow *self)
{
    YesNoWindowImpl_draw(self->impl);
}

/* The player has answered and the window has faded out. */
bool YesNoWindow_isClosed(YesNoWindow *self)
{
    return self->impl->isClosed;
}

/* A YesNoAnswer; it counts only when the window is closed. */
s32 YesNoWindow_getAnswer(YesNoWindow *self)
{
    return self->impl->answer;
}

/* Moves "yes" and "no" away from their place in the layout, in parts of the screen. The question stays where it is. */
void YesNoWindow_move(YesNoWindow *self, f32 x, f32 y)
{
    ScreenPoint point;
    ScreenPoint &corner = point;
    YesNoWindowImpl *impl = self->impl;
    Layout_setOffset(impl->layout, x, y);
    corner.vector = Layout_getPicturePoint(impl->layout, impl->parts[impl->choice], 0);
    Lane top;
    simd_VectorElement_construct(&top, &corner, 1);
    f32 pointerY = simd_Vector_get(top.point->vector, top.index) + 0.02f;
    MenuPointer_moveTo(impl->pointer, corner[0] + 0.05f, pointerY, 1.0f);
}

/* ---- QueryScreen ----------------------------------------------------------------------------------------------------- */

/* Makes the screen. The question appears when the owner sets isActive. */
QueryScreen *QueryScreen_create(const char *file, const char *key, AnswerFunction onAnswer, bool beginsAtYes)
{
    QueryScreen *self = (QueryScreen *)_Znwj(sizeof(QueryScreen));
    self->wasActive = false;
    self->isActive = false;
    *(const void ***)self = QueryScreen_vtable;
    Octaword_fromText(&self->file, file);
    Octaword_fromText(&self->key, key);
    self->onAnswer = onAnswer;
    self->beginsAtYes = beginsAtYes;
    self->window = 0;
    return self;
}

/* ---- YesNoWindowImpl ------------------------------------------------------------------------------------------------- */

/* Loads the pictures, opens the window with the question and plays the sound for it. All is still invisible. */
void YesNoWindowImpl_construct(YesNoWindowImpl *self, const char *file, const char *key, s32 kind, bool beginsAtYes, bool hasButtonHelp)
{
    Octaword_fromText(&self->file, file);
    Octaword_fromText(&self->key, key);
    self->kind = kind;
    self->beginsAtYes = beginsAtYes;
    self->buttonHelp = 0;
    self->canCancel = true;
    self->helpTime = 0;
    Octaword_fromText(&self->openSound, "COM3_NSYS_Camera_ZoomUP");
    Octaword_fromText(&self->moveSound, "COM3_NSYS_Cursor");
    Octaword_fromText(&self->acceptSound, "COM3_NSYS_OK");
    Octaword_fromText(&self->cancelSound, "COM3_NSYS_Camera_ZoomDown");

    loadLayout(self->layout, "ui_yesno");
    Layout_setOffset(self->layout, 0, 0);
    self->parts[ANSWER_YES] = Layout_findPictureOrFirst(self->layout, "yes1");
    self->parts[ANSWER_NO] = Layout_findPictureOrFirst(self->layout, "no1");
    Pointer *pointer = (Pointer *)_Znwj(sizeof(Pointer));
    MenuPointer_construct(pointer);
    self->pointer = pointer;
#ifdef VERSION_SCPS_15096
    MenuPointer_load(pointer, 1);
#else
    MenuPointer_load(pointer, 1, "/static", "ui_static");
#endif

    if (hasButtonHelp) {
        loadLayout(self->buttonHelp, "ui_button_help");
        Layout_setPlaceFrame(self->buttonHelp, 0);
    }
    self->opacity = 0;
    self->choice = beginsAtYes ? ANSWER_YES : ANSWER_NO;

    TextWindows *windows = textWindows();
    self->textWindow = WindowManager_open(windows, kind, 6);
    WindowManager_setFrameOpacity(windows, self->textWindow, 0);
    WindowManager_setRect(windows, self->textWindow, 0.06f, 0.68f, 0.94f, 0.96f);
    if (hasText(self->file)) {
        QuadwordPair style;
        style = yesNoWindow_textStyle;
        WindowManager_showMessage(windows, self->textWindow, (const char *)&self->file, (const char *)&self->key, style);
    }

    MenuPointer_show(self->pointer, true);
    ScreenPoint corner;
    ScreenPoint &place = corner;
    place.vector = Layout_getPicturePoint(self->layout, self->parts[self->choice], 0);
    MenuPointer_moveTo(self->pointer, place[0] + 0.05f, place[1] + 0.02f, 1.0f);
    sound_play(self->openSound);
    self->isOpen = true;
    self->isClosed = false;
    self->answer = ANSWER_YES;
}

/* Frees everything, also while the window is still open. */
void YesNoWindowImpl_destruct(YesNoWindowImpl *self)
{
    if (self->textWindow >= 0)
        WindowManager_close(textWindows(), self->textWindow);
    Layout_clear(self->layout);
    deleteLayout(self->layout);
    if (self->buttonHelp) {
        Layout_clear(self->buttonHelp);
        deleteLayout(self->buttonHelp);
    }
    Pointer *pointer = self->pointer;
    if (pointer) {
        MenuPointer_destruct(pointer);
        _ZdlPv(pointer);
    }
}

/* Draws the window for one frame and fades it in or out. The answer that is not chosen has half the opacity. When all is
 * faded out, the window is closed. */
void YesNoWindowImpl_draw(YesNoWindowImpl *self)
{
    if (self->isClosed)
        return;
    TextWindows *windows = textWindows();
    Layout_setFlags(self->layout, 8);
    if (self->buttonHelp) {
        Layout_setFlags(self->buttonHelp, 8);
        Layout_setPlaceFrame(self->buttonHelp, self->helpTime);
    }
    if (self->choice == ANSWER_YES) {
        Layout_setPictureOpacity(self->layout, self->parts[ANSWER_YES], 0, self->opacity);
        Layout_setPictureOpacity(self->layout, self->parts[ANSWER_NO], 0, self->opacity * 0.5f);
    } else {
        Layout_setPictureOpacity(self->layout, self->parts[ANSWER_YES], 0, self->opacity * 0.5f);
        Layout_setPictureOpacity(self->layout, self->parts[ANSWER_NO], 0, self->opacity);
    }
    MenuPointer_fadeTo(self->pointer, self->opacity, 0.0f);
    if (self->isOpen) {
        WindowManager_setFrameOpacity(windows, self->textWindow, self->opacity);
        if (self->opacity >= 1.0f - FADE_STEP)
            self->opacity = 1.0f;
        else
            self->opacity += FADE_STEP;
    } else {
        WindowManager_setFrameOpacity(windows, self->textWindow, self->opacity);
        if (self->opacity <= FADE_STEP) {
            self->opacity = 0.0f;
            WindowManager_close(windows, self->textWindow);
            self->textWindow = -1;
            self->isClosed = true;
        } else {
            self->opacity -= FADE_STEP;
        }
    }
    MenuPointer_update(self->pointer);
    MenuPointer_draw(self->pointer);
}

/* Chooses an answer and returns the place of its picture. */
static inline ScreenPoint choose(YesNoWindowImpl *self, s32 choice)
{
    if (self->choice != choice)
        sound_play(self->moveSound);
    self->choice = choice;
    ScreenPoint corner;
    corner.vector = Layout_getPicturePoint(self->layout, self->parts[choice], 0);
    return corner;
}

/* Reads the controller. After the answer the window only fades out, which draw does. */
void YesNoWindowImpl_update(YesNoWindowImpl *self)
{
    ScreenPoint no;

    if (self->isClosed)
        return;
    if (self->isOpen) {
        if (self->helpTime < HELP_FRAMES)
            self->helpTime++;
        MenuPad *pad = menuKeys;
        if (MenuKeys_get(pad, 0) == MENU_ACCEPT) {
            if (self->choice == ANSWER_YES) {
                sound_play(self->acceptSound);
                self->answer = ANSWER_YES;
                self->isOpen = false;
            } else {
                sound_play(self->cancelSound);
                self->isOpen = false;
                self->answer = ANSWER_NO;
            }
        } else if (MenuKeys_get(pad, 0) == MENU_CANCEL) {
            if (self->canCancel) {
                sound_play(self->cancelSound);
                self->isOpen = false;
                self->answer = ANSWER_CANCELLED;
            }
        } else if (MenuKeys_get(pad, 0) == MENU_LEFT) {
            ScreenPoint yes = choose(self, ANSWER_YES);
            MenuPointer_moveTo(self->pointer, yes.x() + 0.07f, yes.y() + 0.02f, 0.2f);
        } else if (MenuKeys_get(pad, 0) == MENU_RIGHT) {
            no = choose(self, ANSWER_NO);
            goto pointAtNo;
        }
    } else if (self->helpTime > 0) {
        self->helpTime--;
    }
    return;

    /* matching device: written in its place, the additions change their order. */
pointAtNo:
    MenuPointer_moveTo(self->pointer, no.x() + 0.05f, no.y() + 0.02f, 0.2f);
}

/* ---- QueryScreen, the virtual functions ------------------------------------------------------------------------------ */

static inline void destructScreen(QueryScreen *self)
{
    *(const void ***)self = QueryScreen_vtable;
    deleteWindow(self->window);
    *(const void ***)self = ModalScreen_vtable;
}

void QueryScreen_destruct(QueryScreen *self)
{
    destructScreen(self);
}

void QueryScreen_delete(QueryScreen *self)
{
    destructScreen(self);
    _ZdlPv(self);
}

/* Opens the question when the screen has become active. */
void QueryScreen_draw(QueryScreen *self)
{
    if (!self->isActive)
        return;
    if (!self->window) {
        YesNoWindow *window = (YesNoWindow *)_Znwj(sizeof(YesNoWindow));
        const char *key = (const char *)&self->key;
        const char *file = (const char *)&self->file;
        YesNoWindow_construct(window, file, key, WINDOW_PLAIN, self->beginsAtYes, true);
        self->window = window;
    }
    YesNoWindow_draw(self->window);
}

/* Waits for the answer, hands it on and switches the screen off; the next call deletes the window. */
void QueryScreen_update(QueryScreen *self)
{
    if (self->isActive) {
        if (self->window) {
            YesNoWindow_update(self->window);
            if (YesNoWindow_isClosed(self->window)) {
                self->onAnswer(YesNoWindow_getAnswer(self->window));
                self->isActive = false;
            }
        }
    } else if (self->window) {
        deleteWindow(self->window);
        self->window = 0;
    }
}

}
