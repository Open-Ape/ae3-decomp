/*
 * The windows of the menus: a frame of pictures with a text in it, or a text alone. Behind them stand two small classes that
 * share the file: the steps of a menu (StepRunner) and the player for the motion of a layout (LayoutPlayer).
 *
 * Four functions of the windows and LayoutPlayer_advance are in the folder window/, because they do not match in this file.
 */
#include "game/screen/window.h"
#include "screen_layout.h"

/* An entry of the list of layouts in a file. */
struct LayoutEntry {
    const char *name;
    s32 unknown_04;
    const LayoutFile *layout;
};

struct ArchiveFile { u8 unknown[16]; };
struct FileReader { u8 unknown[16]; };
struct EntryList {
    s32 unknown_00;
    s32 index;
    s32 unknown_08[2];
};

extern "C" {
int strcmp(const char *, const char *);
void _ZdlPv(void *);

void FileList_construct(ArchiveFile *self);
void FileList_destruct(ArchiveFile *self);
s32 FileList_findData(ArchiveFile *self, const char *name);     /* finds a file in the archive */
void **fileReader();
s32 FileReader_listDirectory(void **archives, ArchiveFile *out, const char *path, const char *extension);
void PackageReader_construct(FileReader *self, s32 file);
void PackageReader_destruct(FileReader *self);
void PackageReader_getSection(FileReader *self, const char *section, EntryList *out);
void PackageSection_construct(EntryList *self);
void PackageSection_destruct(EntryList *self);
s32 PackageSection_getCount(EntryList *self);                         /* the number of entries */
LayoutEntry *PackageSection_getEntry(EntryList *self, s32 index);

/* Layout */
void Layout_setFile(Layout *self, const LayoutFile *file);   /* makes the tracks and the slots of the pictures */
void Layout_clear(Layout *self);                           /* deletes the pictures, as the destructor does */
void Layout_createSprites(Layout *self, s32 layer);                /* makes the pictures in a layer of sprites */
void Layout_setFlags(Layout *self, s32 flags);                /* sets bits of all pictures (PictureFlag) */
void Layout_clearFlags(Layout *self, s32 flags);                /* clears bits of all pictures */
void Layout_setOpacity(Layout *self, f32 opacity, u8 scaled);   /* scaled: times the opacity in the file */
void Layout_setFrame(Layout *self, f32 frame);                /* puts all pictures where the motion has them in a frame */

/* Handles of texts: an object that goes away takes itself out of the list, then the first function answers no. */
s32 SHandle_isAlive(s32 handle);      /* whether there is still an object */
void *SHandle_h2p(s32 handle);    /* the object */
void CTask_kill(void *object);   /* removes it and what it contains */

/* TextLabel, see text_panel.h */
void TextLabel_setLetterDelay(void *label, s32 frames);                /* frames until a new letter is seen */
s32 TextLabel_hasEnded(void *label);
void TextLabel_fadeTint(void *label, f32 red, f32 green, f32 blue, f32 alpha, f32 seconds, u32 tint);
void TextLabel_setStays(void *label, s32 stays);
void TextLabel_setCentred(void *label, s32 centred);
void TextLabel_setInstant(void *label, s32 instant);
f32 TextLabel_setOpacity(void *label, f32 opacity);
void TextLabel_setScale(void *label, s128 size);
s32 text_create(const char *file, const char *key, QuadwordPair style);
s32 text_createUtf8(const char *group, const char *text);
}

/* One number of a vector: laneOf(v, 1) is y. The compiler keeps the object on the stack, as retail does. */
struct Lane {
    const simd::Vector *vector;
    s32 index;

    Lane(const simd::Vector *vector, s32 index) : vector(vector), index(index) {}

    operator f32() const
    {
        u128 rotated;
        /* matching device: there is no builtin for this rotation; the hardware needs three instructions before mtsab. */
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(rotated) : "r"(index * 4), "r"(vector->quad));
        f32 number;
        /* matching device: read the low word as a float. */
        asm("sll %0,%1,0" : "=r"(number) : "r"(rotated));
        return number;
    }
};

static inline Lane laneOf(const simd::Vector &vector, s32 index)
{
    return Lane(&vector, index);
}

static inline bool hasText(const Window &window)
{
    return (u8)SHandle_isAlive(window.text);
}

/*
 * matching device: the windows from their second field on, as an array of its own. In four functions retail keeps the address of
 * the first `kind` in a register and calculates those of `kind` and `top` from it, but not those of the other fields.
 */
struct WindowTail {
    s32 kind;
    Layout *frame;
    s32 text;
    f32 left, top, right, bottom;
    s32 isOpenOfNext;
};

static inline WindowTail *getTails(WindowManager *self)
{
    return (WindowTail *)&self->windows[0].kind;
}

static inline Window &windowAt(WindowManager *self, s32 index)
{
    return self->windows[index];
}

/* Taking the vector by reference keeps the compiler from ending the calling function with a jump. */
static inline void resizeText(s32 text, const u128 &size)
{
    TextLabel_setScale(SHandle_h2p(text), size);
}

extern "C" {

s32 WindowManager_findFree(WindowManager *self)
{
    for (s32 i = 0; i < WINDOW_COUNT; i++) {
        if (!self->windows[i].isOpen)
            return i;
    }
    return -1;
}

static inline bool isAtEnd(const EntryList &list, s32 count)
{
    return list.index >= count;
}

/* The same as LayoutFinder_find for "/static" and "ui_static". */
const LayoutFile *WindowManager_findLayout(WindowManager *self, const char *name)
{
    FileReader reader;
    EntryList list;
    ArchiveFile archive;
    const LayoutFile *found = 0;

    FileList_construct(&archive);
    FileReader_listDirectory(fileReader(), &archive, "/static", "pck");
    PackageReader_construct(&reader, FileList_findData(&archive, "ui_static"));
    const char *section = "uis";
    PackageSection_construct(&list);
    list.index = 0;
    PackageReader_getSection(&reader, section, &list);
    for (; !isAtEnd(list, PackageSection_getCount(&list)); list.index++) {
        LayoutEntry *entry = PackageSection_getEntry(&list, list.index);
        if (strcmp(name, entry->name) == 0) {
            found = PackageSection_getEntry(&list, list.index)->layout;
            break;
        }
    }
    PackageSection_destruct(&list);
    PackageReader_destruct(&reader);
    FileList_destruct(&archive);
    return found;
}

/* The first loop has the form in which the compiler constructs the elements of an array. */
static inline void construct(WindowManager *self)
{
    Window *window = self->windows;
    for (s32 left = WINDOW_COUNT - 1; left != -1; --left)
        (window++)->text = 0;
    for (s32 i = 0; i < WINDOW_COUNT; i++)
        self->windows[i].isOpen = false;
}

void WindowManager_construct_base(WindowManager *self)
{
    construct(self);
}

void WindowManager_construct(WindowManager *self)
{
    construct(self);
}

void WindowManager_destruct_base(WindowManager *)
{
}

void WindowManager_destruct(WindowManager *)
{
}

/* Called when the film studio ends and when a stage frees its displays (stageDisplays_delete). */
void WindowManager_closeAll(WindowManager *self)
{
    for (s32 i = 0; i < WINDOW_COUNT; i++) {
        if (self->windows[i].isOpen)
            WindowManager_close(self, i);
    }
}

void WindowManager_setFrameOpacity(WindowManager *self, s32 index, f32 opacity)
{
    if (getTails(self)[index].kind != WINDOW_TEXT_ONLY)
        Layout_setOpacity(windowAt(self, index).frame, opacity, 0);
}

/*
 * For texts that are not in a file: titles and comments of the players' own films. The kind of the window decides where the text begins
 * and how large its letters are.
 */
void WindowManager_showText(WindowManager *self, u32 index, const char *group, const char *text)
{
    /* matching device: keeps the two texts in the registers of retail. */
    register const char *keptGroup asm("s4") = group;
    register const char *keptText asm("s1") = text;
    asm("" : "+r"(keptGroup), "+r"(keptText));

    if (hasText(windowAt(self, index)))
        CTask_kill(SHandle_h2p(windowAt(self, index).text));

    WindowTail *tails = getTails(self);
    switch (tails[index].kind) {
    case WINDOW_PLAIN:
    case WINDOW_TYPE_A:
        windowAt(self, index).text = text_createUtf8(keptGroup, keptText);
        TextLabel_setStays(SHandle_h2p(windowAt(self, index).text), 1);
        resizeText(windowAt(self, index).text, m2c_ee_vec4_bits(0.73f, 0.82f, 1, 1));
        PLACE_LABEL(SHandle_h2p(windowAt(self, index).text), m2c_ee_vec4_bits(38, 320, 1, 1));
        break;
    case WINDOW_TYPE_C:
        windowAt(self, index).text = text_createUtf8(keptGroup, keptText);
        TextLabel_setStays(SHandle_h2p(windowAt(self, index).text), 1);
        TextLabel_setScreenPlace(SHandle_h2p(windowAt(self, index).text),
                      m2c_ee_vec4_bits(windowAt(self, index).left + 0.026f, tails[index].top + 0.035f, 1, 1));
        break;
    case WINDOW_MESSAGE:
        windowAt(self, index).text = text_createUtf8(keptGroup, keptText);
        TextLabel_setStays(SHandle_h2p(windowAt(self, index).text), 1);
        TextLabel_setScreenPlace(SHandle_h2p(windowAt(self, index).text),
                      m2c_ee_vec4_bits(windowAt(self, index).left - 0.02f, tails[index].top, 1, 1));
        resizeText(windowAt(self, index).text, m2c_ee_vec4_bits(0.7f, 0.7f, 0.7f, 0.7f));
        break;
    case WINDOW_TEXT_ONLY:
        windowAt(self, index).text = text_createUtf8(keptGroup, keptText);
        TextLabel_setStays(SHandle_h2p(windowAt(self, index).text), 1);
        TextLabel_setScreenPlace(SHandle_h2p(windowAt(self, index).text),
                      m2c_ee_vec4_bits(windowAt(self, index).left + 0.026f, tails[index].top + 0.035f, 1, 1));
        break;
    }
}

/*
 * The usual way to give a window its text. WINDOW_TEXT_ONLY has no corner: its callers set the place of the text after this. Its
 * letters are seen 30 frames later than those of the other kinds. The sizes given here count only for the style "default".
 */
void WindowManager_showMessage(WindowManager *self, u32 index, const char *file, const char *key, QuadwordPair style)
{
    if (hasText(windowAt(self, index)))
        CTask_kill(SHandle_h2p(windowAt(self, index).text));

    WindowTail *tails = getTails(self);
    switch (tails[index].kind) {
    case WINDOW_PLAIN:
        windowAt(self, index).text = text_create(file, key, style);
        TextLabel_setStays(SHandle_h2p(windowAt(self, index).text), 1);
        TextLabel_setScale(SHandle_h2p(windowAt(self, index).text), m2c_ee_vec4_bits(0.6f, 0.6f, 1, 1));
        PLACE_LABEL(SHandle_h2p(windowAt(self, index).text), m2c_ee_vec4_bits(42, 290, 1, 1));
        break;
    case WINDOW_TYPE_A:
        windowAt(self, index).text = text_create(file, key, style);
        TextLabel_setStays(SHandle_h2p(windowAt(self, index).text), 1);
        TextLabel_setScale(SHandle_h2p(windowAt(self, index).text), m2c_ee_vec4_bits(0.73f, 0.82f, 1, 1));
        PLACE_LABEL(SHandle_h2p(windowAt(self, index).text), m2c_ee_vec4_bits(38, 320, 1, 1));
        break;
    case WINDOW_TYPE_C:
        windowAt(self, index).text = text_create(file, key, style);
        TextLabel_setStays(SHandle_h2p(windowAt(self, index).text), 1);
        TextLabel_setScreenPlace(SHandle_h2p(windowAt(self, index).text),
                      m2c_ee_vec4_bits(windowAt(self, index).left + 0.026f, tails[index].top + 0.035f, 1, 1));
        break;
    case WINDOW_MESSAGE:
        windowAt(self, index).text = text_create(file, key, style);
        TextLabel_setScreenPlace(SHandle_h2p(windowAt(self, index).text),
                      m2c_ee_vec4_bits(windowAt(self, index).left - 0.04f, tails[index].top, 1, 1));
        break;
    case WINDOW_TEXT_ONLY:
        windowAt(self, index).text = text_create(file, key, style);
        TextLabel_setStays(SHandle_h2p(windowAt(self, index).text), 1);
        TextLabel_setScreenPlace(SHandle_h2p(windowAt(self, index).text),
                      m2c_ee_vec4_bits(windowAt(self, index).left + 0.026f, tails[index].top + 0.035f, 1, 1));
        TextLabel_setLetterDelay(SHandle_h2p(windowAt(self, index).text), 30);
        break;
    }
}

void WindowManager_setTextInstant(WindowManager *self, s32 index, u8 instant)
{
    if (self->windows[index].isOpen && hasText(self->windows[index]))
        TextLabel_setInstant(SHandle_h2p(self->windows[index].text), instant);
}

/* Every new text stays, except one that WindowManager_showMessage gives to a WINDOW_MESSAGE; 0 takes that back. */
void WindowManager_setTextStays(WindowManager *self, s32 index, u8 stays)
{
    if (self->windows[index].isOpen && hasText(self->windows[index]))
        TextLabel_setStays(SHandle_h2p(self->windows[index].text), stays);
}

/* The place of a centred text is the middle of its lines. */
void WindowManager_setTextCentred(WindowManager *self, s32 index, u8 centred)
{
    if (self->windows[index].isOpen && hasText(self->windows[index]))
        TextLabel_setCentred(SHandle_h2p(self->windows[index].text), centred);
}

/* The new color is there at once. The menus of the film studio mark the chosen entry with it. */
void WindowManager_setTextColor(WindowManager *self, s32 index, SimdVector color)
{
    if (self->windows[index].isOpen && hasText(self->windows[index])) {
        TextLabel_fadeTint(SHandle_h2p(self->windows[index].text), laneOf(color, 0), laneOf(color, 1), laneOf(color, 2),
                      laneOf(color, 3), 0.0f, 0);
    }
}

/* For what the manager has no function for: the callers hand the handle to SHandle_h2p and work with the text itself. */
s32 WindowManager_getText(WindowManager *self, s32 index)
{
    s32 text = 0;
    if (self->windows[index].isOpen)
        text = self->windows[index].text;
    return text;
}

/* 0 if there is no text. */
f32 WindowManager_setTextOpacity(WindowManager *self, s32 index, f32 opacity)
{
    if (self->windows[index].isOpen) {
        if (hasText(self->windows[index]))
            return TextLabel_setOpacity(SHandle_h2p(self->windows[index].text), opacity);
        return 0.0f;
    }
    return 0.0f;
}

/* Only the last screen of the demo (TrialEnding_run) asks: it goes on to its pictures then. */
s32 WindowManager_hasTextEnded(WindowManager *self, s32 index)
{
    s32 ended = 0;
    if (self->windows[index].isOpen)
        ended = TextLabel_hasEnded(SHandle_h2p(self->windows[index].text));
    return ended;
}

void WindowManager_setTextSize(WindowManager *self, s32 index, SimdVector size)
{
    if (self->windows[index].isOpen && hasText(self->windows[index]))
        TextLabel_setScale(SHandle_h2p(self->windows[index].text), size.quad);
}

void WindowManager_setTextPlace(WindowManager *self, s32 index, SimdVector place)
{
    if (self->windows[index].isOpen && hasText(self->windows[index]))
        TextLabel_setScreenPlace(SHandle_h2p(self->windows[index].text), place.quad);
}

/* In place of the distance that the kind of the window has given. */
void WindowManager_setTextOffset(WindowManager *self, s32 index, SimdVector offset)
{
    if (self->windows[index].isOpen && hasText(self->windows[index])) {
        TextLabel_setScreenPlace(SHandle_h2p(self->windows[index].text),
                      m2c_ee_vec4_bits(self->windows[index].left + laneOf(offset, 0),
                                       getTails(self)[index].top + laneOf(offset, 1), 1.0f, 1.0f));
    }
}

static inline void stop(StepRunner *self)
{
    self->isRunning = false;
    self->begun = false;
}

static inline void change(StepRunner *self, Step step)
{
    self->step = step;
    self->isRunning = true;
    self->begun = false;
}

void StepRunner_construct_base(StepRunner *self)
{
    stop(self);
}

void StepRunner_construct(StepRunner *self)
{
    stop(self);
}

void StepRunner_destruct_base(StepRunner *)
{
}

void StepRunner_destruct(StepRunner *)
{
}

void StepRunner_run(StepRunner *self)
{
    if (self->isRunning)
        self->step();
}

void StepRunner_start(StepRunner *self, Step step)
{
    change(self, step);
}

/*
 * A step calls it for the one that follows and still does the rest of its own frame. If it sets `begun` after this, the next
 * step misses its beginning.
 */
void StepRunner_change(StepRunner *self, Step step)
{
    change(self, step);
}

void StepRunner_stop(StepRunner *self)
{
    stop(self);
}

/* The amount must be positive in all eight. */
s32 StepRunner_increaseInt(StepRunner *, s32 value, s32 amount, s32 limit)
{
    return limit - amount >= value ? value + amount : limit;
}

s32 StepRunner_decreaseInt(StepRunner *, s32 value, s32 amount, s32 limit)
{
    return value >= limit + amount ? value - amount : limit;
}

f32 StepRunner_increase(StepRunner *, f32 value, f32 amount, f32 limit)
{
    return !(limit - amount < value) ? value + amount : limit;
}

f32 StepRunner_decrease(StepRunner *, f32 value, f32 amount, f32 limit)
{
    return !(value < limit + amount) ? value - amount : limit;
}

s32 StepRunner_cycleUpInt(StepRunner *, s32 value, s32 amount, s32 limit, s32 other)
{
    return limit - amount >= value ? value + amount : other;
}

s32 StepRunner_cycleDownInt(StepRunner *, s32 value, s32 amount, s32 limit, s32 other)
{
    return value >= limit + amount ? value - amount : other;
}

f32 StepRunner_cycleUp(StepRunner *, f32 value, f32 amount, f32 limit, f32 other)
{
    return !(limit - amount < value) ? value + amount : other;
}

f32 StepRunner_cycleDown(StepRunner *, f32 value, f32 amount, f32 limit, f32 other)
{
    return !(value < limit + amount) ? value - amount : other;
}

void LayoutPlayer_construct_base(LayoutPlayer *self)
{
    self->isLoaded = false;
}

void LayoutPlayer_construct(LayoutPlayer *self)
{
    self->isLoaded = false;
}

void LayoutPlayer_destruct_base(LayoutPlayer *)
{
}

void LayoutPlayer_destruct(LayoutPlayer *)
{
}

void LayoutPlayer_load(LayoutPlayer *self, const LayoutFile *file, s32 layer)
{
    if (!self->isLoaded) {
        Layout *layout = new Layout;
        self->layout = layout;
        Layout_setFile(layout, file);
        Layout_createSprites(layout, layer);
        Layout_clearFlags(self->layout, PICTURE_SHOWN | PICTURE_SHOWN_ONCE);
        self->lastFrame = self->layout->file->length - 1.0f;
        self->hasEnded = false;
        self->mode = LAYOUT_PLAY_ONCE;
        self->isLoaded = true;
    }
}

void LayoutPlayer_unload(LayoutPlayer *self)
{
    if (self->isLoaded) {
        Layout_clear(self->layout);
        Layout *layout = self->layout;
        if (layout) {
            Layout_clear(layout);
            _ZdlPv(layout);
        }
        self->isLoaded = false;
    }
}

void LayoutPlayer_play(LayoutPlayer *self, s32 mode, f32 frame)
{
    self->hasEnded = false;
    self->mode = mode;
    self->frame = frame;
}

/* Must be called in every frame in which the pictures are to be seen. The later versions show whole frames only. */
void LayoutPlayer_draw(LayoutPlayer *self)
{
    Layout_setFlags(self->layout, PICTURE_SHOWN_ONCE);
#ifdef VERSION_SCPS_15096
    Layout_setFrame(self->layout, self->frame);
#else
    Layout_setFrame(self->layout, (s32)self->frame);
#endif
}

u8 LayoutPlayer_hasEnded(LayoutPlayer *self)
{
    return self->hasEnded;
}

}
