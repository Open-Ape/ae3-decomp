/*
 * The gallery of the station and the menu of the training. include/game/menus/gallery.h tells how the classes work together.
 * A few functions that need other options of the compiler are in the folder gallery/.
 *
 * The compiler made each constructor and destructor of the classes twice: one for a base class (X_construct_base,
 * X_destruct_base) and one for a complete object. X_delete is the destructor that also frees the memory. Here an inline
 * function X_init or X_end has the common text.
 */
#include "game/menus/gallery_internal.h"
#include "mmi.h"

/* matching device: the constant vector (0, 0, 0, 1) of the vector unit, as a variable. */
register Vec unit asm("vf0");

/* ---- Helpers --------------------------------------------------------------------------------------------------------- */

/* One lane of a vector, as the classes of the game read it: 0 is x, 1 is y. */
struct ScreenPoint;

struct Lane {
    ScreenPoint *point;
    s32 index;

    Lane(ScreenPoint *point, s32 index) : point(point), index(index) {}
    operator f32() const;
};

struct ScreenPoint {
    u128 quad;

    Lane operator[](s32 index) { return Lane(this, index); }
};

inline Lane::operator f32() const
{
    u128 shifted;
    /* matching device: the compiler has no operation for the shift by a variable number of bytes. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(index * 4), "r"(point->quad));
    f32 value;
    asm("sll %0,%1,0" : "=r"(value) : "0"(shifted));
    return value;
}

/* A name whose accesses conflict with all others. matching device: so its stores stay ahead of later loads. */
struct LooseName {
    union { s128 lo; char text[16]; };
    union { s128 hi; char tail[16]; };

    simd::Octaword &asOctaword() { return (simd::Octaword &)*this; }
};

static inline bool hasItem(s32 firstItem, s32 index)
{
    s32 item = firstItem + index;
    return playerStatus.collected[item] != 0;
}

/* ---- Matrices of the wheels ------------------------------------------------------------------------------------------ */

static const f32 RADIANS = 0.0174532868f;       /* for one degree */
static const f32 PI = 3.141592026f;

static inline __attribute__((always_inline)) Matrix &multiply(Matrix &result, const Matrix &a, const Matrix &b)
{
    Matrix_construct(&result);
    Matrix_multiply(&result, &a, &b);
    return result;
}

static inline __attribute__((always_inline)) s128 vector(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* The same place with 1 as its fourth number, as a row of a matrix needs it. */
static inline __attribute__((always_inline)) s128 asPoint(s128 place)
{
    s128 zw = m2c_ee_ppacw_bits(1.0f, place);
    return m2c_ee_pcpyld(m2c_ee_prot3w(zw), place);
}

static inline __attribute__((always_inline)) s128 withY(s128 place, f32 y)
{
    s128 low;
    /* matching device: the compiler has no operation that takes a float as a lane. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(place));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(place, place), low);
}

static inline __attribute__((always_inline)) Matrix &turnY(Matrix &matrix, f32 angle)
{
    Matrix_construct(&matrix);
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    s128 x = vector(c, 0.0f, -s, 0.0f);
    s128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    s128 z = simd_Vector_make(s, 0.0f, c, 0.0f);
    s128 position = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    matrix.row[0] = x;
    matrix.row[1] = y;
    matrix.row[2] = z;
    matrix.row[3] = position;
    return matrix;
}

static inline __attribute__((always_inline)) Matrix &turnX(Matrix &matrix, f32 angle)
{
    Matrix_construct(&matrix);
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    s128 x = vector(1.0f, 0.0f, 0.0f, 0.0f);
    s128 y = simd_Vector_make(0.0f, c, s, 0.0f);
    s128 z = simd_Vector_make(0.0f, -s, c, 0.0f);
    s128 position = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    matrix.row[0] = x;
    matrix.row[1] = y;
    matrix.row[2] = z;
    matrix.row[3] = position;
    return matrix;
}

/* A matrix that changes only the size. A masked subtraction of the vector from itself leaves one lane in each row. */
static inline __attribute__((always_inline)) Matrix &scaled(Matrix &matrix, f32 size)
{
    Matrix_construct(&matrix);
    Vec v = (Vec)simd_Vector_make(size, size, size, 0.0f);
    Vec x = __builtin_mips5900_vsub(14, v, v, v);
    Vec y = __builtin_mips5900_vsub(13, v, v, v);
    Vec z = __builtin_mips5900_vsub(11, v, v, v);
    matrix.row[0] = (s128)x;
    matrix.row[1] = (s128)y;
    matrix.row[2] = (s128)z;
    matrix.row[3] = (s128)unit;
    return matrix;
}

/* matching device: the same with another order of the stores. */
static inline __attribute__((always_inline)) Matrix &scaledRowByRow(Matrix &matrix, f32 size)
{
    Matrix_construct(&matrix);
    Vec v = (Vec)simd_Vector_make(size, size, size, 0.0f);
    matrix.row[0] = (s128)__builtin_mips5900_vsub(14, v, v, v);
    matrix.row[1] = (s128)__builtin_mips5900_vsub(13, v, v, v);
    matrix.row[2] = (s128)__builtin_mips5900_vsub(11, v, v, v);
    matrix.row[3] = (s128)unit;
    return matrix;
}

/* matching device: and with the vector in vf1. */
static inline __attribute__((always_inline)) Matrix &scaledInVf1(Matrix &matrix, f32 size)
{
    Matrix_construct(&matrix);
    register Vec v asm("vf1") = (Vec)simd_Vector_make(size, size, size, 0.0f);
    matrix.row[0] = (s128)__builtin_mips5900_vsub(14, v, v, v);
    matrix.row[1] = (s128)__builtin_mips5900_vsub(13, v, v, v);
    matrix.row[2] = (s128)__builtin_mips5900_vsub(11, v, v, v);
    matrix.row[3] = (s128)unit;
    return matrix;
}

/* A matrix that only moves. The other three rows are made from the constant vector. */
static inline __attribute__((always_inline)) Matrix &moved(Matrix &matrix, s128 position)
{
    Matrix_construct(&matrix);
    /* matching device: the two masked moves define all four lanes before use. */
    Vec last;
    last = __builtin_mips5900_vmove(7, (Vec)position, last);
    last = __builtin_mips5900_vmove(8, unit, last);
    s128 one = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(one, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    matrix.row[3] = (s128)last;
    matrix.row[0] = x;
    matrix.row[1] = y;
    matrix.row[2] = z;
    return matrix;
}

/* matching device: the same with a zero that the caller keeps, and another order of the stores. */
static inline __attribute__((always_inline)) Matrix &movedWithZero(Matrix &matrix, s128 position, const v2di &zero)
{
    Matrix_construct(&matrix);
    Vec last;
    last = __builtin_mips5900_vmove(7, (Vec)position, last);
    last = __builtin_mips5900_vmove(8, unit, last);
    v2di one = __builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)unit));
    s128 y = (s128)__builtin_mips5900_pcpyud(one, zero);
    s128 x = (s128)__builtin_mips5900_prot3w((v4si)y);
    s128 z = (s128)__builtin_mips5900_prot3w((v4si)x);
    matrix.row[1] = y;
    matrix.row[0] = x;
    matrix.row[2] = z;
    matrix.row[3] = (s128)last;
    return matrix;
}

extern "C" {

/* ---- The last movie (not in the Japanese version) --------------------------------------------------------------------- */

#ifndef VERSION_SCPS_15096
/* Keeps which movie the player saw last, so that its field is chosen when the panel opens again. */
void galleryMovies_setLastIndex(s32 index)
{
    galleryMovies_lastIndex = index;
}

/* The film that was seen last. The window with the films opens there. */
s32 galleryMovies_getLastIndex()
{
    return galleryMovies_lastIndex;
}
#endif

/* ---- The things of the player ---------------------------------------------------------------------------------------- */

/* How many of the things from firstItem on the player has. */
s32 galleryItems_count(s32 firstItem, s32 count)
{
    s32 owned = 0;
    if (count > 0) {
        const u8 *item = itemOf((const PlayerStatus *)&playerStatus, 0).collected + firstItem;
        do {
            if (*item)
                owned++;
            ++item;
        } while (--count);
    }
    return owned;
}

/* ---- GalleryViewer: what all viewers do ------------------------------------------------------------------------------ */

static inline __attribute__((always_inline)) void showHelp(GalleryViewer *self)
{
    AnimatedLayout *layout = LayoutSet_findText(self->menu->layouts, "ui_gallery_help");
    if (layout)
        playToEnd(layout);
}

static inline __attribute__((always_inline)) void hideHelp(GalleryViewer *self)
{
    AnimatedLayout *layout = LayoutSet_findText(self->menu->layouts, "ui_gallery_help");
    if (layout)
        playBack(layout);
}

/* Shows the help with the buttons at the bottom. */
void GalleryViewer_showHelp(GalleryViewer *self)
{
    showHelp(self);
}

void GalleryViewer_hideHelp(GalleryViewer *self)
{
    hideHelp(self);
}

/* The arrows at both sides: is there something before and after this? */
void GalleryViewer_showArrows(GalleryViewer *self, bool left, bool right)
{
    AnimatedLayout *layout = LayoutSet_findText(self->menu->layouts, "ui_gallery_arrow");
    if (layout) {
        AnimatedLayout_showPart(layout, "arrowL1", left);
        AnimatedLayout_showPart(layout, "arrowL2", left);
        AnimatedLayout_showPart(layout, "arrowR1", right);
        AnimatedLayout_showPart(layout, "arrowR2", right);
    }
}

/* ---- TextViewer ------------------------------------------------------------------------------------------------------ */

/* Opens the page with a title and a text. */
static inline __attribute__((always_inline)) void TextViewer_init(TextViewer *self, const char *textPrefix, s32 firstItem,
                                                                  s32 count, s32 index, GalleryMenu *menu)
{
    GalleryViewer_construct(self, menu, firstItem, count, index);
    self->title = 0;
    self->text = 0;
    setVtable(self, TextViewer_vtable);
    strcpy(self->textPrefix, textPrefix);
    LayoutSet *layouts = menu->layouts;
    LayoutSet_play(layouts, "ui_gallery_doc");
    LayoutSet_play(layouts, "ui_gallery_namewindow");
    PointCursor_setShown(layouts->cursor, false);
    TextViewer_showTexts(self);
}

void TextViewer_construct_base(TextViewer *self, const char *textPrefix, s32 firstItem, s32 count, s32 index, GalleryMenu *menu)
{
    TextViewer_init(self, textPrefix, firstItem, count, index, menu);
}

void TextViewer_construct(TextViewer *self, const char *textPrefix, s32 firstItem, s32 count, s32 index, GalleryMenu *menu)
{
    TextViewer_init(self, textPrefix, firstItem, count, index, menu);
}

/* Removes the texts and hides the page. */
static inline __attribute__((always_inline)) void TextViewer_end(TextViewer *self)
{
    simd::Octaword name;

    setVtable(self, TextViewer_vtable);
    removeText(self->text);
    removeText(self->title);
    LayoutSet *layouts = self->menu->layouts;
    if (layouts) {
        f32 zero = 0.0f;
        setName(&name, "ui_gallery_doc");
        AnimatedLayout *page = LayoutSet_find(layouts, name);
        page->time.target = 0.0f;
        page->isShown = false;
        setName(&name, "ui_gallery_namewindow");
        LayoutSet_find(layouts, name)->time.target = zero;
    }
    setVtable(self, GalleryViewer_vtable);
}

void TextViewer_destruct_base(TextViewer *self)
{
    TextViewer_end(self);
}

void TextViewer_destruct(TextViewer *self)
{
    TextViewer_end(self);
}

void TextViewer_delete(TextViewer *self)
{
    TextViewer_end(self);
    _ZdlPv(self);
}

/* Makes the two texts of the thing that is shown now: PREFIX_1 and PREFIX_1_text for the first one. */
void TextViewer_showTexts(TextViewer *self)
{
    char key[128];
    simd::Octaword textStyle, titleStyle;

    sprintf(key, "%s_%d", self->textPrefix, self->index + 1);
    removeText(self->title);
    removeText(self->text);

    titleStyle = self->titleStyle;
    self->title = text_create("itemtext", key, &titleStyle);
    PLACE_LABEL(SHandle_h2p(self->title), m2c_ee_vec4_bits(256, 32, 1, 1));
    TextLabel_setCentred(SHandle_h2p(self->title), 1);
    TextLabel_setStays(SHandle_h2p(self->title), 1);

    strcat(key, "_text");
    textStyle = self->longTextStyle;
    self->text = text_create("itemtext", key, &textStyle);
    PLACE_LABEL(SHandle_h2p(self->text), m2c_ee_vec4_bits(64, 100, 1, 1));
    TextLabel_setStays(SHandle_h2p(self->text), 1);
}

/* RIGHT, R1 or CROSS shows the next text that the player has, LEFT or L1 the one before; TRIANGLE closes. */
void TextViewer_update(TextViewer *self)
{
    s32 input = MenuKeys_get(menuKeys, 0);
    s32 next;

    if (input == MENU_CANCEL) {
        sound_play(self->closeSound);
        self->isClosed = true;
        return;
    }
    if (input == MENU_RIGHT || input == MENU_PAGE_RIGHT || input == MENU_ACCEPT) {
        next = galleryItems_findNext(self->firstItem, self->count, self->index, 1);
    } else if (input == MENU_LEFT || input == MENU_PAGE_LEFT) {
        next = galleryItems_findNext(self->firstItem, self->count, self->index, -1);
    } else {
        return;
    }
    if (next != self->index) {
        self->index = next;
        TextViewer_showTexts(self);
        sound_play(self->turnSound);
    }
}

/* ---- PictureViewer --------------------------------------------------------------------------------------------------- */

/* Opens the frame of the picture with its two windows for texts, and the file with the pictures. */
static inline __attribute__((always_inline)) void PictureViewer_init(PictureViewer *self, const char *textPrefix, s32 firstItem,
                                                                     s32 count, s32 index, GalleryMenu *menu)
{
    f32 zero = 0;
    GalleryViewer_construct(self, menu, firstItem, count, index);
    setVtable(self, PictureViewer_vtable);
    self->title = 0;
    self->text = 0;
    self->zoom.value = zero;
    self->zoom.step = zero;
    self->zoom.target = zero;
    self->zoom.mode = Tween::LINEAR;
    self->zoom.rate = zero;
    self->zoom.wraps = false;
    self->lowered.value = zero;
    self->lowered.step = zero;
    self->lowered.target = zero;
    self->lowered.mode = Tween::LINEAR;
    self->lowered.rate = zero;
    self->lowered.wraps = false;
    strcpy(self->textPrefix, textPrefix);
    LayoutSet *layouts = menu->layouts;
    self->isReady = false;
    self->isClosing = false;

    AnimatedLayout *layout = LayoutSet_findText(layouts, "ui_gallery_pic");
    AnimatedLayout_show(layout, false);
    playToEnd(layout);
    Layout_setFlags(layout->layout, 0x80000);
    LayoutSet_play(layouts, "ui_gallery_pic_help");
    LayoutSet_play(layouts, "ui_gallery_zoom_help")->time.target = zero;
    LayoutSet_play(layouts, "ui_gallery_namewindow");
    LayoutSet_play(layouts, "ui_gallery_comment_window");
    if (galleryItems_count(firstItem, count) >= 2) {
        layout = LayoutSet_play(layouts, "ui_gallery_arrow");
        AnimatedLayout_setPriority(layout, 0);
        layout->time.wraps = true;
    }
    PointCursor_setShown(layouts->cursor, false);

    FileManager *files = fileReader();
    self->file = FileReader_openChunkFile(files, "/etc/shop/itemdata.bin", FileReader_getDefaultAllocator(files), 64, -1, -1);
    FileReader_updateChunkFiles(files, 1);
    PagedFile *info = FileReader_getChunkFileHead(files, self->file);
    FileReader_setChunkSize(files, self->file, info->unknown_14, 2, info->unknown_18);
    self->wantedPicture = -1;
    self->shownPicture = -1;
    self->lowered.step = 0.0035999995f;
    self->isZoomed = false;
    self->zoom.value = 1.0f;
    self->lowered.value = zero;
    self->zoom.step = 0.1f;
    self->lowered.target = zero;
    self->zoom.target = 1.0f;
}

void PictureViewer_construct_base(PictureViewer *self, const char *textPrefix, s32 firstItem, s32 count, s32 index,
                                  GalleryMenu *menu)
{
    PictureViewer_init(self, textPrefix, firstItem, count, index, menu);
}

void PictureViewer_construct(PictureViewer *self, const char *textPrefix, s32 firstItem, s32 count, s32 index, GalleryMenu *menu)
{
    PictureViewer_init(self, textPrefix, firstItem, count, index, menu);
}

/* Hides everything, takes the picture out of the layout and closes the file. */
static inline __attribute__((always_inline)) void PictureViewer_end(PictureViewer *self)
{
    simd::Octaword name;
    PictureFile picture;

    setVtable(self, PictureViewer_vtable);
    removeText(self->title);
    removeText(self->text);
    LayoutSet *layouts = self->menu->layouts;
    if (layouts) {
        f32 zero = 0.0f;
        AnimatedLayout *layout = LayoutSet_findText(layouts, "ui_gallery_pic");
        layout->isShown = false;
        layout->time.target = zero;
        LayoutSet_findText(layouts, "ui_gallery_pic_help")->time.target = zero;
        LayoutSet_findText(layouts, "ui_gallery_zoom_help")->time.target = zero;
        LayoutSet_findText(layouts, "ui_gallery_namewindow")->time.target = zero;
        LayoutSet_findText(layouts, "ui_gallery_comment_window")->time.target = zero;
        setName(&name, "ui_gallery_arrow");
        AnimatedLayout_show(LayoutSet_find(layouts, name), false);
        PointCursor_setShown(layouts->cursor, true);
    }
    FileManager *files = fileReader();
    if (self->wantedPicture >= 0)
        FileReader_releaseChunk(files, self->file, self->firstPage + self->wantedPicture);
    if (self->shownPicture >= 0 && FileReader_getChunk(files, self->file, self->firstPage + self->shownPicture)) {
        PictureFile *shown = &picture;
        ArchiveReader_construct(shown, FileReader_getChunk(files, self->file, self->firstPage + self->shownPicture));
        TextureTable *textures = getTexDb();
        TexDb_remove(textures, "ui_galpic_secret01", ArchiveReader_getTextureData(shown, 0));
        FileReader_releaseChunk(files, self->file, self->firstPage + self->shownPicture);
        ArchiveReader_destruct(shown);
    }
    FileReader_closeChunkFile(files, self->file);
    setVtable(self, GalleryViewer_vtable);
}

void PictureViewer_destruct_base(PictureViewer *self)
{
    PictureViewer_end(self);
}

void PictureViewer_destruct(PictureViewer *self)
{
    PictureViewer_end(self);
}

void PictureViewer_delete(PictureViewer *self)
{
    PictureViewer_end(self);
    _ZdlPv(self);
}

/* Makes the title above the picture and the comment below it. */
void PictureViewer_showTexts(PictureViewer *self)
{
    char key[128];
    simd::Octaword textStyle, titleStyle;

    removeText(self->title);
    removeText(self->text);
    sprintf(key, "%s_%d", self->textPrefix, self->index + 1);

    titleStyle = self->titleStyle;
    self->title = text_create("itemtext", key, &titleStyle);
    PLACE_LABEL(SHandle_h2p(self->title), m2c_ee_vec4_bits(256, 32, 1, 1));
    TextLabel_setCentred(SHandle_h2p(self->title), 1);
    TextLabel_setStays(SHandle_h2p(self->title), 1);

    strcat(key, "_text");
    textStyle = self->shortTextStyle;
    self->text = text_create("itemtext", key, &textStyle);
    PLACE_LABEL(SHandle_h2p(self->text), m2c_ee_vec4_bits(256, 350, 1, 1));
    TextLabel_setCentred(SHandle_h2p(self->text), 1);
    TextLabel_setStays(SHandle_h2p(self->text), 1);
}

/* Lets the picture grow to twice its size, or shrink again. The help changes with it. */
void PictureViewer_setZoomed(PictureViewer *self, bool isZoomed)
{
    LayoutSet *layouts = self->menu->layouts;
    AnimatedLayout *help, *zoomHelp;

    if (isZoomed) {
        self->zoom.target = 2.0f;
        self->lowered.target = 0.036f;
        help = LayoutSet_findText(layouts, "ui_gallery_pic_help");
        if (help)
            help->time.target = 0.0f;
        zoomHelp = LayoutSet_findText(layouts, "ui_gallery_zoom_help");
        if (zoomHelp)
            zoomHelp->time.target = zoomHelp->layout->data->length - 1.0f;
        GalleryViewer_showArrows(self, false, false);
        if (!self->isZoomed)
            sound_play(self->zoomInSound);
    } else {
        f32 zero = 0.0f;
        self->lowered.target = zero;
        self->zoom.target = 1.0f;
        help = LayoutSet_findText(layouts, "ui_gallery_pic_help");
        if (help)
            help->time.target = help->layout->data->length - 1.0f;
        zoomHelp = LayoutSet_findText(layouts, "ui_gallery_zoom_help");
        if (zoomHelp)
            zoomHelp->time.target = zero;
        if (self->isZoomed)
            sound_play(self->zoomOutSound);
    }
    self->isZoomed = isZoomed;
}

/* Goes to the next picture that the player has, or to the one before. */
static inline void turnPicture(PictureViewer *self, s32 direction)
{
    s32 index = galleryItems_findNext(self->firstItem, self->count, self->index, direction);
    if (index != self->index) {
        self->index = index;
        sound_play(self->turnSound);
        GalleryViewer_showHelp(self);
        PictureViewer_setZoomed(self, false);
    }
}

/* Loads the picture if another one was chosen, then reads the controller. SELECT changes the size. */
void PictureViewer_update(PictureViewer *self)
{
    simd::Octaword name;
    PictureFile next, old;
    LayoutSet *layouts = self->menu->layouts;
    FileManager *files = fileReader();
    s32 input = MenuKeys_get(menuKeys, 1);

    MenuTween_update(&self->zoom);
    MenuTween_update(&self->lowered);
    AnimatedLayout *layout = LayoutSet_findText(layouts, "ui_gallery_pic");
    if (layout)
        AnimatedLayout_show(layout, self->isReady);
    if (self->isClosing || self->isClosed) {
        self->isClosed = true;
        return;
    }
    if (!self->isZoomed) {
        bool left = galleryItems_findNext(self->firstItem, self->count, self->index, -1) != self->index;
        bool right = galleryItems_findNext(self->firstItem, self->count, self->index, 1) != self->index;
        GalleryViewer_showArrows(self, left, right);
    }
    setName(&name, "ui_gallery_pic");
    layout = LayoutSet_find(layouts, name);
    if (layout) {
        f32 zoom = self->zoom.value;
        layout->animatesScale = false;
        Layout_setPictureScale(layout->layout, 0, zoom, zoom);
        f32 lowered = self->lowered.value;
        Layout_setOffset(layout->layout, 0, lowered);
    }

    if (self->shownPicture != self->index) {
        if (self->wantedPicture != self->index) {
            if (self->wantedPicture >= 0)
                FileReader_releaseChunk(files, self->file, self->firstPage + self->wantedPicture);
            FileReader_requestChunk(files, self->file, self->firstPage + self->index);
            self->wantedPicture = self->index;
            self->isReady = false;
        }
        if (FileReader_getChunk(files, self->file, self->firstPage + self->index)) {
            PictureFile *incoming = &next;
            ArchiveReader_construct(incoming, FileReader_getChunk(files, self->file, self->firstPage + self->index));
            TextureTable *textures = getTexDb();
            TexDb_add(textures, "ui_galpic_secret01", ArchiveReader_getTextureData(incoming, 0), 1);
            self->wantedPicture = -1;
            if (self->shownPicture >= 0) {
                PictureFile *outgoing = &old;
                ArchiveReader_construct(outgoing, FileReader_getChunk(files, self->file, self->firstPage + self->shownPicture));
                TextureTable *oldTextures = getTexDb();
                TexDb_remove(oldTextures, "ui_galpic_secret01", ArchiveReader_getTextureData(outgoing, 0));
                FileReader_releaseChunk(files, self->file, self->firstPage + self->shownPicture);
                ArchiveReader_destruct(outgoing);
            }
            self->shownPicture = self->index;
            self->isReady = true;
            if (!self->isZoomed)
                PictureViewer_showTexts(self);
            ArchiveReader_destruct(incoming);
        }
    }

    if (input == MENU_CANCEL) {
        self->isClosing = true;
        self->isReady = false;
        sound_play(self->closeSound);
    } else if (input == MENU_RIGHT || input == MENU_PAGE_RIGHT || input == MENU_ACCEPT) {
        turnPicture(self, 1);
    } else if (input == MENU_LEFT || input == MENU_PAGE_LEFT) {
        turnPicture(self, -1);
    } else if (input == MENU_SELECT) {
        if (self->isZoomed) {
            PictureViewer_setZoomed(self, false);
            PictureViewer_showTexts(self);
            GalleryViewer_showHelp(self);
        } else {
            PictureViewer_setZoomed(self, true);
            removeText(self->title);
            removeText(self->text);
            GalleryViewer_hideHelp(self);
        }
    }
}

/* ---- HintViewer ------------------------------------------------------------------------------------------------------ */

/* Opens the page with a dark picture behind it. The number of pages of the text is in a table; most texts of the versions
 * for the West need as many or more. */
static inline __attribute__((always_inline)) void HintViewer_init(HintViewer *self, const char *textPrefix, s32 firstItem,
                                                                  s32 count, s32 index, GalleryMenu *menu)
{
    f32 zero = 0;
    GalleryViewer_construct(self, menu, firstItem, count, index);
    setVtable(self, HintViewer_vtable);
    self->title = 0;
    self->text = 0;
    self->light.value = zero;
    self->light.step = zero;
    self->light.target = zero;
    self->light.mode = Tween::LINEAR;
    self->light.rate = zero;
    self->light.wraps = false;
    strcpy(self->textPrefix, textPrefix);
    LayoutSet *layouts = menu->layouts;
    self->isReady = false;
    self->isPictureOnly = false;
    self->light.value = 0.4f;
    self->light.step = 0.05f;
    self->light.target = 0.4f;

    AnimatedLayout *layout = LayoutSet_play(layouts, "ui_gallery_doc");
    if (layout) {
        AnimatedLayout_show(layout, false);
        AnimatedLayout_setPriority(layout, 6);
        Layout_setFlags(layout->layout, 0x80000);
    }
    LayoutSet_play(layouts, "ui_gallery_hint_help");
    layout = LayoutSet_play(layouts, "ui_gallery_zoom_help");
    if (layout)
        layout->time.target = zero;
    PointCursor_setShown(layouts->cursor, false);

    FileManager *files = fileReader();
    self->file = FileReader_openChunkFile(files, "/etc/shop/itemdata.bin", FileReader_getDefaultAllocator(files), 64, -1, -1);
    FileReader_updateChunkFiles(files, 1);
    PagedFile *info = FileReader_getChunkFileHead(files, self->file);
    FileReader_setChunkSize(files, self->file, info->unknown_14, 2, info->unknown_18);
    self->page = 0;
    self->wantedPicture = -1;
    self->shownPicture = -1;
#ifdef VERSION_SCPS_15096
    self->pages = hint_pages[index];
#else
    if (language_isEuropean || language_current == EDITION_US)
        self->pages = hint_pagesWestern[index];
    else
        self->pages = hint_pages[index];
#endif
    if (self->pages >= 2) {
        layout = LayoutSet_play(layouts, "ui_gallery_arrow");
        if (layout) {
            AnimatedLayout_setPriority(layout, 0);
            layout->time.wraps = true;
#ifndef VERSION_SCPS_15096
            AnimatedLayout_show(layout, false);
#endif
        }
    }
}

void HintViewer_construct_base(HintViewer *self, const char *textPrefix, s32 firstItem, s32 count, s32 index, GalleryMenu *menu)
{
    HintViewer_init(self, textPrefix, firstItem, count, index, menu);
}

void HintViewer_construct(HintViewer *self, const char *textPrefix, s32 firstItem, s32 count, s32 index, GalleryMenu *menu)
{
    HintViewer_init(self, textPrefix, firstItem, count, index, menu);
}

/* As PictureViewer_end. */
static inline __attribute__((always_inline)) void HintViewer_end(HintViewer *self)
{
    PictureFile picture;

    setVtable(self, HintViewer_vtable);
    removeText(self->title);
    removeText(self->text);
    LayoutSet *layouts = self->menu->layouts;
    if (layouts) {
        AnimatedLayout *page = LayoutSet_findText(layouts, "ui_gallery_doc");
        if (page) {
            AnimatedLayout_show(page, false);
            page->time.target = 0.0f;
        }
        AnimatedLayout *help = LayoutSet_findText(layouts, "ui_gallery_hint_help");
        if (help)
            help->time.target = 0.0f;
        AnimatedLayout *zoomHelp = LayoutSet_findText(layouts, "ui_gallery_zoom_help");
        if (zoomHelp)
            zoomHelp->time.target = 0.0f;
        AnimatedLayout *arrows = LayoutSet_findText(layouts, "ui_gallery_arrow");
        if (arrows)
            AnimatedLayout_show(arrows, false);
        PointCursor_setShown(layouts->cursor, true);
    }
    FileManager *files = fileReader();
    if (self->wantedPicture >= 0)
        FileReader_releaseChunk(files, self->file, self->firstPage + self->wantedPicture);
    if (self->shownPicture >= 0 && FileReader_getChunk(files, self->file, self->firstPage + self->shownPicture)) {
        ArchiveReader_construct(&picture, FileReader_getChunk(files, self->file, self->firstPage + self->shownPicture));
        TextureTable *textures = getTexDb();
        TexDb_remove(textures, "ui_gallery_doc_bg", ArchiveReader_getTextureData(&picture, 0));
        FileReader_releaseChunk(files, self->file, self->firstPage + self->shownPicture);
        ArchiveReader_destruct(&picture);
    }
    FileReader_closeChunkFile(files, self->file);
    setVtable(self, GalleryViewer_vtable);
}

void HintViewer_destruct_base(HintViewer *self)
{
    HintViewer_end(self);
}

void HintViewer_destruct(HintViewer *self)
{
    HintViewer_end(self);
}

void HintViewer_delete(HintViewer *self)
{
    HintViewer_end(self);
    _ZdlPv(self);
}

/* Takes the text away so that only the picture is seen, bright, or brings the text back. */
void HintViewer_setPictureOnly(HintViewer *self, bool isPictureOnly, bool showsTexts)
{
    LayoutSet *layouts = self->menu->layouts;

    if (isPictureOnly) {
        removeText(self->title);
        removeText(self->text);
        AnimatedLayout *zoomHelp = LayoutSet_findText(layouts, "ui_gallery_zoom_help");
        if (zoomHelp)
            zoomHelp->time.target = zoomHelp->layout->data->length - 1.0f;
        AnimatedLayout *help = LayoutSet_findText(layouts, "ui_gallery_hint_help");
        if (help)
            help->time.target = 0.0f;
        AnimatedLayout *arrows = LayoutSet_findText(layouts, "ui_gallery_arrow");
        if (arrows)
            AnimatedLayout_show(arrows, false);
        self->light.target = 1.0f;
        sound_play(self->zoomInSound);
        hideHelp(self);
    } else {
        AnimatedLayout *zoomHelp = LayoutSet_findText(layouts, "ui_gallery_zoom_help");
        if (zoomHelp)
            zoomHelp->time.target = 0.0f;
        AnimatedLayout *help = LayoutSet_findText(layouts, "ui_gallery_hint_help");
        if (help)
            help->time.target = help->layout->data->length - 1.0f;
        if (showsTexts)
            HintViewer_showTexts(self);
        if (self->pages >= 2) {
#ifdef VERSION_SCPS_15096
            AnimatedLayout *arrows = LayoutSet_findText(layouts, "ui_gallery_arrow");
            if (arrows)
                AnimatedLayout_show(arrows, true);
#else
            HintViewer_showPageArrows(self);
#endif
        }
        self->light.target = 0.4f;
        sound_play(self->zoomOutSound);
        showHelp(self);
    }
    self->isPictureOnly = isPictureOnly;
}

/* Makes the title and the text of the present page: PREFIX_1_text, then PREFIX_1_text_1 and so on. */
void HintViewer_showTexts(HintViewer *self)
{
    char key[128];
    simd::Octaword textStyle, titleStyle;

    removeText(self->title);
    removeText(self->text);
    sprintf(key, "%s_%d", self->textPrefix, self->index + 1);

    titleStyle = self->titleStyle;
    self->title = text_create("itemtext", key, &titleStyle);
    PLACE_LABEL(SHandle_h2p(self->title), m2c_ee_vec4_bits(256, 32, 1, 1));
    TextLabel_setCentred(SHandle_h2p(self->title), 1);
    TextLabel_setStays(SHandle_h2p(self->title), 1);

    if (self->page > 0)
        sprintf(key, "%s_%d_text_%d", self->textPrefix, self->index + 1, self->page);
    else
        sprintf(key, "%s_%d_text", self->textPrefix, self->index + 1);
    textStyle = self->longTextStyle;
    self->text = text_create("itemtext", key, &textStyle);
    PLACE_LABEL(SHandle_h2p(self->text), m2c_ee_vec4_bits(72, 80, 1, 1));
    TextLabel_setShowsNextPage(SHandle_h2p(self->text), 0);
    TextLabel_mute(SHandle_h2p(self->text));
    TextLabel_ignoreButtons(SHandle_h2p(self->text));
}

#ifndef VERSION_SCPS_15096
/* Arrows for the pages before and after this one. */
void HintViewer_showPageArrows(HintViewer *self)
{
    s32 page = self->page;
    GalleryViewer_showArrows(self, page != 0, self->pages != page + 1);
}
#endif

/* The next page. */
static inline void turnPage(HintViewer *self)
{
#ifdef VERSION_SCPS_15096
    /* The Japanese version goes on from the last page to the first one. */
    if (self->pages > 1) {
        if (++self->page >= self->pages)
            self->page = 0;
        sound_play(self->turnSound);
    }
#else
    if (self->pages > 1 && self->page < self->pages - 1) {
        if (++self->page >= self->pages)
            self->page = 0;
        sound_play(self->turnSound);
    }
#endif
    if (self->isPictureOnly)
        HintViewer_setPictureOnly(self, false, self->pages == 1);
}

/* Each page of a hint has its own picture. Loads it, then reads the controller. */
void HintViewer_update(HintViewer *self)
{
    simd::Octaword name;
    PictureFile next, old;
    LayoutSet *layouts = self->menu->layouts;

    MenuTween_update(&self->light);
    setName(&name, "ui_gallery_doc");
    AnimatedLayout *layout = LayoutSet_find(layouts, name);
    if (layout) {
        AnimatedLayout_showPart(layout, "docbg", self->isReady);
        AnimatedLayout_setColor(layout, self->light.value, self->light.value, self->light.value);
    }

    FileManager *files = fileReader();
    MenuPad *pad = menuKeys;
    s32 input = MenuKeys_get(pad, 0);
    s32 picture = self->index * HintViewer::PICTURES_PER_HINT + self->page;
    if (self->shownPicture != picture) {
        if (self->wantedPicture != picture) {
            if (self->wantedPicture >= 0)
                FileReader_releaseChunk(files, self->file, self->firstPage + self->wantedPicture);
            FileReader_requestChunk(files, self->file, self->firstPage + picture);
            self->wantedPicture = picture;
        }
        if (FileReader_getChunk(files, self->file, self->firstPage + picture)) {
            PictureFile *incoming = &next;
            ArchiveReader_construct(incoming, FileReader_getChunk(files, self->file, self->firstPage + picture));
            TextureTable *textures = getTexDb();
            TexDb_add(textures, "ui_gallery_doc_bg", ArchiveReader_getTextureData(incoming, 0), 1);
            self->wantedPicture = -1;
            if (self->shownPicture >= 0) {
                PictureFile *outgoing = &old;
                ArchiveReader_construct(outgoing, FileReader_getChunk(files, self->file, self->firstPage + self->shownPicture));
                TextureTable *oldTextures = getTexDb();
                TexDb_remove(oldTextures, "ui_gallery_doc_bg", ArchiveReader_getTextureData(outgoing, 0));
                FileReader_releaseChunk(files, self->file, self->firstPage + self->shownPicture);
                ArchiveReader_destruct(outgoing);
            }
            self->shownPicture = picture;
            if (!self->isPictureOnly) {
                HintViewer_showTexts(self);
#ifndef VERSION_SCPS_15096
                HintViewer_showPageArrows(self);
#endif
            }
            self->isReady = true;
            ArchiveReader_destruct(incoming);
        }
    }

    if (input == MENU_SELECT) {
        if (self->isPictureOnly)
            HintViewer_setPictureOnly(self, false, true);
        else
            HintViewer_setPictureOnly(self, true, true);
    }
    if (input == MENU_CANCEL) {
        sound_play(self->closeSound);
        self->isClosed = true;
    } else if (input == MENU_RIGHT || input == MENU_PAGE_RIGHT) {
        turnPage(self);
    } else if (input == MENU_LEFT || input == MENU_PAGE_LEFT) {
#ifdef VERSION_SCPS_15096
        /* And back from the first page to the last one. */
        if (self->pages > 1) {
            if (--self->page < 0)
                self->page = self->pages - 1;
            sound_play(self->turnSound);
        }
#else
        if (self->pages > 1 && self->page > 0) {
            if (--self->page < 0)
                self->page = self->pages - 1;
            sound_play(self->turnSound);
        }
#endif
        if (self->isPictureOnly)
            HintViewer_setPictureOnly(self, false, self->pages == 1);
    } else if (MenuKeys_get(pad, 0) == MENU_ACCEPT) {
        turnPage(self);
    }
}

/* ---- MusicViewer ----------------------------------------------------------------------------------------------------- */

static inline bool isStreamName(const char *name)
{
    const char *end = name + strlen(name);
    return end[-2] == '.' && end[-1] == 'x';
}

/* Looks up the name of the music. One that ends with ".x" is a stream; the others are music of a stage. */
static inline __attribute__((always_inline)) void MusicViewer_init(MusicViewer *self, const char *textPrefix, s32 firstItem,
                                                                   s32 count, s32 index, GalleryMenu *menu)
{
    GalleryViewer_construct(self, menu, firstItem, count, index);
    setVtable(self, MusicViewer_vtable);
    self->unknown_140 = 0;
    self->step = MusicViewer::FADE_OUT;
    self->stageMusic = 0;
    strcpy(self->textPrefix, textPrefix);
    self->name = *menu->getMusicName(index);
    if (isStreamName((char *)&self->name)) {
        char name[0x40];
        strcpy(name, (char *)&self->name);
        name[strlen((char *)&self->name) - 2] = 0;
        self->name = makeName(name);
        self->source = MusicViewer::STREAM;
    } else {
        self->source = MusicViewer::STAGE_MUSIC;
    }
    self->stream = -1;
    PointCursor_setShown(menu->layouts->cursor, false);
}

void MusicViewer_construct_base(MusicViewer *self, const char *textPrefix, s32 firstItem, s32 count, s32 index,
                                GalleryMenu *menu)
{
    MusicViewer_init(self, textPrefix, firstItem, count, index, menu);
}

void MusicViewer_construct(MusicViewer *self, const char *textPrefix, s32 firstItem, s32 count, s32 index, GalleryMenu *menu)
{
    MusicViewer_init(self, textPrefix, firstItem, count, index, menu);
}

static inline __attribute__((always_inline)) void MusicViewer_end(MusicViewer *self)
{
    setVtable(self, MusicViewer_vtable);
    removeText(self->unknown_140);
    setVtable(self, GalleryViewer_vtable);
}

void MusicViewer_destruct_base(MusicViewer *self)
{
    MusicViewer_end(self);
}

void MusicViewer_destruct(MusicViewer *self)
{
    MusicViewer_end(self);
}

void MusicViewer_delete(MusicViewer *self)
{
    MusicViewer_end(self);
    _ZdlPv(self);
}

/* matching device: the volume by reference, otherwise the call becomes a jump at the end of the update. */
static inline void setStreamVolume(const s32 &stream, const s32 &percent)
{
    SoundStream_setVolume(stream, percent);
}

/* Fades the music of the station out in half a second, plays the piece in a loop until TRIANGLE or SQUARE. After the music
 * of a stage it loads the music of the station again and closes when it is there; after a stream it closes at once. */
void MusicViewer_update(MusicViewer *self)
{
    switch (self->step) {
    case MusicViewer::FADE_OUT: {
        f32 seconds = 0.5f;
        music_fadeTo(0.0f, seconds);
        self->waitTime = seconds;
        self->step = MusicViewer::WAIT;
        break;
    }
    case MusicViewer::WAIT:
        if (self->waitTime > 0.0f) {
            self->waitTime -= game_pictureTime;
        } else if (self->source == MusicViewer::STAGE_MUSIC) {
            self->stageMusic = bgm_load(self->menu->getMusicName(self->index), 1);
            bgm_play(self->stageMusic);
            self->step = MusicViewer::PLAYING;
        } else {
            self->stream = SoundStream_open((const char *)&self->name);
            SoundStream_setLoop(self->stream, 1);
            SoundStream_play(self->stream);
            self->step = MusicViewer::PLAYING;
        }
        break;
    case MusicViewer::PLAYING:
        if (MenuKeys_get(menuKeys, 0) == MENU_CANCEL) {
            if (self->source == MusicViewer::STAGE_MUSIC) {
                bgm_stop(self->stageMusic, 0);
                bgm_unload(self->stageMusic);
                bgm_kill(self->stageMusic);
                self->request = SoundBdLoader_requestMusic(D_006981D8, "s_30_stationa_lessbeat");
            } else {
                SoundStream_close(self->stream);
                self->stream = -1;
            }
            self->step = MusicViewer::STOPPING;
        } else if (self->source != MusicViewer::STAGE_MUSIC) {
            setStreamVolume(self->stream, (s32)(SoundConfig_getMusicVolume(D_006981A8, 1.0f) * 100.0f));
        }
        break;
    case MusicViewer::STOPPING:
        if (self->source != MusicViewer::STAGE_MUSIC || SoundBdLoader_isRequestDone(D_006981D8, self->request)) {
            music_fadeTo(1.0f, 0.5f);
            self->isClosed = true;
            self->step = MusicViewer::DONE;
        }
        break;
    }
}

/* A place on the screen in pixels, or a size, with 1 for the other two numbers. */
static inline __attribute__((always_inline)) s128 onScreen(f32 x, f32 y)
{
    s128 zw = m2c_ee_ppacw_bits(1.0f, 1.0f);
    s128 xy = m2c_ee_ppacw_bits(y, x);
    return m2c_ee_ppacw(zw, xy);
}

/* ---- PuzzlePanel ----------------------------------------------------------------------------------------------------- */

/* Opens the window with the pieces and puts the 10 columns of the pointer on the parts "p01", "p02", ... of the layout. The
 * movies begin with the one that was seen last (not in the Japanese version). */
static inline __attribute__((always_inline)) void PuzzlePanel_init(PuzzlePanel *self, s32 firstItem, s32 count,
                                                                   const char *textPrefix, s32 kind, GalleryMenu *menu,
                                                                   const char *puzzle)
{
    LooseName name;

    GalleryPanel_construct(self, firstItem, count, textPrefix, kind, menu);
    setVtable(self, PuzzlePanel_vtable);
    self->title = 0;
    self->titleIndex = -1;
    self->puzzle = puzzle;
    self->isClosing = false;
    self->light.mode = Tween::LINEAR;
    self->light.rate = 0.0f;
    self->light.wraps = false;
    self->light.value = 1.0f;
    self->light.step = 0.05f;
    self->light.target = 1.0f;
    self->titlePlace = onScreen(256.0f, 88.0f);
#ifndef VERSION_SCPS_15096
    LayoutSet *layouts = menu->layouts;
#endif
    if (count == PuzzlePanel::MAX_PIECES) {
        /* The window for the music is higher. */
        self->titlePlace = onScreen(256.0f, 48.0f);
#ifdef VERSION_SCPS_15096
        AnimatedLayout *layout = LayoutSet_findText(menu->layouts, "ui_gallery_puzzle_window");
#else
        AnimatedLayout *layout = LayoutSet_findText(layouts, "ui_gallery_puzzle_window");
#endif
        if (layout)
            layout->y.target = layout->y.value = -0.09f;
    }
#ifdef VERSION_SCPS_15096
    LayoutSet *layouts = menu->layouts;
#endif
    AnimatedLayout *layout = LayoutSet_findText(self->menu->layouts, "ui_gallery_puzzle_window");
    if (layout) {
        AnimatedLayout_show(layout, true);
        playToEnd(layout);
    }
    setName(&name.asOctaword(), "ui_gallery_help");
    layout = LayoutSet_find(layouts, name.asOctaword());
    AnimatedLayout_show(layout, true);
    AnimatedLayout_setPriority(layout, 0);
    playToEnd(layout);
    setName(&name.asOctaword(), self->puzzle);
    layout = LayoutSet_find(layouts, name.asOctaword());
    AnimatedLayout_show(layout, true);
    layout->animatesTexture = false;
    AnimatedLayout_setPriority(layout, 7);
    playToEnd(layout);

    s32 index = 0;
#ifndef VERSION_SCPS_15096
    if (kind == GALLERY_MOVIES)
        index = galleryMovies_getLastIndex();
#endif
    PointCursor_open(layouts->cursor, count, index);
    layouts->cursor->columns = PuzzlePanel::COLUMNS;
    LooseName &acceptSound = (LooseName &)layouts->cursor->acceptSound;     /* the panel plays its own */
    name.lo = 0;
    name.hi = 0;
    acceptSound = name;
    layouts->cursor->repeat = 2;
    layouts->cursor->speed = 0.4f;
    for (s32 i = 0; i < count; i++) {
        char part[64];
        ScreenPoint place;
        sprintf(part, "p%02d", i + 1);
        place.quad = Layout_getPicturePoint(layout->layout, Layout_findPictureOrFirst(layout->layout, part), 4);
        PointCursor_setPoint(layouts->cursor, i, place[0], place[1]);
    }
    PuzzlePanel_showPieces(self);
    self->refuseWait = 0;
}

void PuzzlePanel_construct_base(PuzzlePanel *self, s32 firstItem, s32 count, const char *textPrefix, s32 kind,
                                GalleryMenu *menu, const char *puzzle)
{
    PuzzlePanel_init(self, firstItem, count, textPrefix, kind, menu, puzzle);
}

void PuzzlePanel_construct(PuzzlePanel *self, s32 firstItem, s32 count, const char *textPrefix, s32 kind, GalleryMenu *menu,
                           const char *puzzle)
{
    PuzzlePanel_init(self, firstItem, count, textPrefix, kind, menu, puzzle);
}

/* Hides the window and closes the pointer. */
static inline __attribute__((always_inline)) void PuzzlePanel_end(PuzzlePanel *self)
{
    simd::Octaword name;

    setVtable(self, PuzzlePanel_vtable);
    removeText(self->title);
    LayoutSet *layouts = self->menu->layouts;
    if (layouts) {
        setName(&name, self->puzzle);
        AnimatedLayout_show(LayoutSet_find(layouts, name), false);
        AnimatedLayout_show(LayoutSet_findText(layouts, "ui_gallery_puzzle_window"), false);
        AnimatedLayout_show(LayoutSet_findText(layouts, "ui_gallery_help"), false);
        PointCursor_close(layouts->cursor);
    }
    GalleryPanel_destruct_base(self);
}

void PuzzlePanel_destruct_base(PuzzlePanel *self)
{
    PuzzlePanel_end(self);
}

void PuzzlePanel_destruct(PuzzlePanel *self)
{
    PuzzlePanel_end(self);
}

void PuzzlePanel_delete(PuzzlePanel *self)
{
    PuzzlePanel_end(self);
    _ZdlPv(self);
}

/* Shows the pieces of the things that the player has. The pieces behind the last thing are dark. The 30th movie keeps its
 * covered piece until the player has it. */
void PuzzlePanel_showPieces(PuzzlePanel *self)
{
    LayoutSet *layouts = self->menu->layouts;
    AnimatedLayout *puzzle = LayoutSet_find(layouts, makeName(self->puzzle));

    for (s32 i = 0; i < PuzzlePanel::MAX_PIECES; ++i) {
        char name[64];
        sprintf(name, "p%02d", i + 1);
        s32 part = Layout_findPicture(puzzle->layout, name);
        if (part < 0)
            continue;
        if (i < self->count) {
            if (hasItem(self->firstItem, i))
                Layout_setPictureFlags(puzzle->layout, part, 4);
            else if (((self->kind ^ GALLERY_MOVIES) | (i ^ 29)) == 0)
                AnimatedLayout_setPartFrame(puzzle, "p30", 1.0f);
            else
                Layout_clearPictureFlags(puzzle->layout, part, 4);
            Layout_setPictureColor(puzzle->layout, part, 1, 1.0f, 1.0f, 1.0f);
        } else {
            Layout_setPictureColor(puzzle->layout, part, 1, 0.5f, 0.5f, 0.5f);
        }
    }
}

static inline AnimatedLayout *findLayout(LayoutSet *layouts, const char *text, simd::Octaword &name)
{
    setName(&name, text);
    return LayoutSet_find(layouts, name);
}

static inline void setPuzzleLight(PuzzlePanel *self, LayoutSet *layouts, simd::Octaword &name)
{
    AnimatedLayout *layout = findLayout(layouts, self->puzzle, name);
    if (layout)
        AnimatedLayout_setColor(layout, self->light.value, self->light.value, self->light.value);
}

static inline void hideWindow(PuzzlePanel *self, simd::Octaword &name)
{
    AnimatedLayout *layout = findLayout(self->menu->layouts, "ui_gallery_puzzle_window", name);
    if (layout)
        playBack(layout);
}

/* Shows the name of the thing under the pointer. CROSS opens the viewer for it; a movie closes the panel instead, and its
 * file name goes to the owner of the menu. The name of a missing thing is "gallery_veiled", but the last movie shows none. */
void PuzzlePanel_update(PuzzlePanel *self)
{
    simd::Octaword name;
    char text[128];
    simd::Octaword other;

    if (self->isClosed)
        return;
    if (self->isClosing) {
        if (!screenFade_isBusy()) {
            LayoutSet_showAll(self->menu->layouts, false);
            self->isClosed = true;
        }
        return;
    }
    LayoutSet *layouts = self->menu->layouts;
    MenuTween_update(&self->light);
    setPuzzleLight(self, layouts, name);

    if (self->viewer) {
        self->viewer->update();
        self->light.target = 0.4f;
        if (self->viewer->isClosed) {
            PointCursor_jumpTo(layouts->cursor, self->viewer->index);
            delete self->viewer;
            self->viewer = 0;
            PointCursor_clearResult(layouts->cursor);
            PointCursor_setShown(layouts->cursor, true);
            AnimatedLayout_show(findLayout(layouts, self->puzzle, name), true);
            AnimatedLayout *layout = findLayout(layouts, "ui_gallery_help", name);
            if (layout)
                layout->time.target = layout->layout->data->length - 1.0f;
            PuzzlePanel_showPieces(self);
            setPuzzleLight(self, layouts, name);
            layout = LayoutSet_findText(self->menu->layouts, "ui_gallery_puzzle_window");
            if (layout) {
                AnimatedLayout_show(layout, true);
                playToEnd(layout);
            }
        }
        return;
    }

    self->index = layouts->cursor->index;
    self->light.target = 1.0f;
    MenuPad *pad = menuKeys;
    if (self->titleIndex != self->index || !(u8)SHandle_isAlive(self->title)) {
        removeText(self->title);
        s32 index = self->index;
        if (hasItem(self->firstItem, index)) {
            sprintf(text, "%s_%d", self->textPrefix, index + 1);
            other = self->titleStyle;
            self->title = text_create("itemtext", text, &other);
        } else if (self->kind != GALLERY_MOVIES || index < 29) {
            name = self->titleStyle;
            self->title = text_create("itemtext", "gallery_veiled", &name);
        }
        if ((u8)SHandle_isAlive(self->title)) {
            PLACE_LABEL(SHandle_h2p(self->title), self->titlePlace);
            TextLabel_setCentred(SHandle_h2p(self->title), 1);
            TextLabel_setStays(SHandle_h2p(self->title), 1);
            TextLabel_setScale(SHandle_h2p(self->title), m2c_ee_vec4_bits(1.1f, 1.1f, 1, 1));
        }
        self->titleIndex = self->index;
    }

    if (MenuKeys_get(pad, 0) == MENU_CANCEL) {
        screenFade_toBlack(1.0f);
        self->isClosing = true;
    } else if (MenuKeys_get(pad, 0) == MENU_ACCEPT) {
        if (hasItem(self->firstItem, self->index)) {
            sound_play(self->acceptSound);
            switch (self->kind) {
            case GALLERY_TEXTS: {
                TextViewer *viewer = (TextViewer *)_Znwj(sizeof(TextViewer));
                TextViewer_construct(viewer, self->textPrefix, self->firstItem, self->count, self->index, self->menu);
                self->viewer = viewer;
                removeText(self->title);
                removeText(self->menu->title);
                simd::Octaword *puzzle = &other;
                setName(puzzle, self->puzzle);
                AnimatedLayout_show(LayoutSet_find(layouts, *puzzle), false);
                hideWindow(self, name);
                break;
            }
            case GALLERY_PICTURES: {
                const GalleryEntry *entry = self->menu->getEntry();
                PictureViewer *viewer = (PictureViewer *)_Znwj(sizeof(PictureViewer));
                PictureViewer_construct(viewer, self->textPrefix, entry->firstItem, entry->count, self->index, self->menu);
                self->viewer = viewer;
                s32 firstItem = entry->firstItem, count = entry->count;
                viewer->pictures = count;
                viewer->firstPage = firstItem;
                removeText(self->title);
                removeText(self->menu->title);
                hideWindow(self, name);
                break;
            }
            case GALLERY_HINTS: {
                const GalleryEntry *entry = self->menu->getEntry();
                HintViewer *viewer = (HintViewer *)_Znwj(sizeof(HintViewer));
                HintViewer_construct(viewer, self->textPrefix, entry->firstItem, entry->count, self->index, self->menu);
                self->viewer = viewer;
                s32 firstItem = entry->firstItem, count = entry->count;
                viewer->pictures = count;
                viewer->firstPage = firstItem;
                removeText(self->title);
                removeText(self->menu->title);
                hideWindow(self, name);
                break;
            }
            case GALLERY_MUSIC: {
                const GalleryEntry *entry = self->menu->getEntry();
                MusicViewer *viewer = (MusicViewer *)_Znwj(sizeof(MusicViewer));
                MusicViewer_construct(viewer, self->textPrefix, entry->firstItem, entry->count, self->index, self->menu);
                self->viewer = viewer;
                break;
            }
            case GALLERY_MOVIES: {
                const GalleryMovie *movie = &galleryMovies[self->index];
                music_endAll();
                switch (movie->kind) {
                case GalleryMovie::REAL_TIME:
                    sprintf(text, "strdemo_%s", movie->name);
                    if (movie->name[strlen(movie->name) - 1] == '_') {
                        const char *ending;
                        if (playerStatus.character == PLAYER_BOY)
                            ending = "b";
                        else
                            ending = "g";
                        strcat(text, ending);
                    }
                    setName(&other, text);
                    {
                        /* matching device: the register keeps this copy apart from the one for a film, so that the two
                         * endings are only merged from the call on. Both halves are loaded before the first store. */
                        register u128 lo asm("t6") = other.lo;
                        u128 hi = other.hi;
                        asm("" : "+r"(lo), "+r"(hi));
                        self->nextScene.lo = lo;
                        self->nextScene.hi = hi;
                    }
                    screenFade_toBlack(1.0f);
                    self->isClosing = true;
#ifndef VERSION_SCPS_15096
                    galleryMovies_setLastIndex(self->index);
#endif
                    break;
                case GalleryMovie::FILM:
                    sprintf(text, "mpegdemo_%s", movie->name);
                    setName(&other, text);
                    self->nextScene = other;
                    screenFade_toBlack(1.0f);
                    self->isClosing = true;
#ifndef VERSION_SCPS_15096
                    galleryMovies_setLastIndex(self->index);
#endif
                    break;
                }
                break;
            }
            }
        } else {
            if (!self->refuseWait) {
                sound_play(self->refuseSound);
                self->refuseWait = 50;
            }
            PointCursor_clearResult(layouts->cursor);
        }
    }

    s32 wait = self->refuseWait - 1;
    if (wait <= 0)
        wait = 0;
    self->refuseWait = wait;
}

/* ---- QuestionPanel --------------------------------------------------------------------------------------------------- */

/* Opens the window with the question. The one for a training is in the file "monitor". */
static inline __attribute__((always_inline)) void QuestionPanel_init(QuestionPanel *self, s32 question, s32 number,
                                                                     GalleryMenu *menu)
{
    GalleryPanel_construct(self, 0, 1, "", 9, menu);
    setVtable(self, QuestionPanel_vtable);
    self->question = question;
    self->answer = ANSWER_NO;
    self->number = number;
    const char *key = galleryQuestions[question];
    YesNoWindow *&place = self->window;
    YesNoWindow *window = (YesNoWindow *)_Znwj(sizeof(YesNoWindow));
    YesNoWindow_construct(window, question == QuestionPanel::TUTORIAL ? "monitor" : "gallery_text", key, 0, false, true);
    place = window;
}

void QuestionPanel_construct_base(QuestionPanel *self, s32 question, s32 number, GalleryMenu *menu)
{
    QuestionPanel_init(self, question, number, menu);
}

void QuestionPanel_construct(QuestionPanel *self, s32 question, s32 number, GalleryMenu *menu)
{
    QuestionPanel_init(self, question, number, menu);
}

/* matching device: self by reference, otherwise the call becomes a jump. */
static inline void endPanel(GalleryPanel *const &self)
{
    GalleryPanel_destruct_base(self);
}

static inline __attribute__((always_inline)) void QuestionPanel_removeWindow(QuestionPanel *self)
{
    setVtable(self, QuestionPanel_vtable);
    YesNoWindow *window = self->window;
    if (window) {
        YesNoWindow_destruct(window);
        _ZdlPv(window);
    }
}

void QuestionPanel_destruct_base(QuestionPanel *self)
{
    QuestionPanel_removeWindow(self);
    endPanel(self);
}

void QuestionPanel_destruct(QuestionPanel *self)
{
    QuestionPanel_removeWindow(self);
    endPanel(self);
}

void QuestionPanel_delete(QuestionPanel *self)
{
    QuestionPanel_removeWindow(self);
    GalleryPanel_destruct_base(self);
    _ZdlPv(self);
}

/* After a yes it starts the minigame or the training, or gives the genie the song. The car is changed by CarPanel. */
void QuestionPanel_update(QuestionPanel *self)
{
    simd::Octaword name;

    if (self->window) {
        YesNoWindow_update(self->window);
        if (YesNoWindow_isClosed(self->window)) {
            self->isClosed = true;
            self->answer = YesNoWindow_getAnswer(self->window);
            if (self->answer == ANSWER_YES) {
                switch (self->question) {
                case QuestionPanel::MINIGAME:
                    setName(&name, gallery_minigames[self->number]);
                    stageCommand_breakGame(&name);
                    break;
                case QuestionPanel::SONG:
                    setName(&name, "COM2_SYS_OK1");
                    sound_play(name);
                    genieSongs_select(self->number);
                    break;
                case QuestionPanel::TUTORIAL:
                    setName(&name, tutorialEntries[self->number].stage);
                    stageCommand_enterTutorial(&name, 2);
                    break;
                }
            }
            YesNoWindow *window = self->window;
            if (window) {
                YesNoWindow_destruct(window);
                _ZdlPv(window);
            }
            self->window = 0;
        } else {
            YesNoWindow_draw(self->window);
        }
    }
}

/* ---- SongPanel ------------------------------------------------------------------------------------------------------- */

/* Makes a scene with the four minidiscs on a wheel, 10 in front of the camera, and the genie below. The first song is always
 * there, the others are things of the gallery. */
static inline __attribute__((always_inline)) void SongPanel_init(SongPanel *self, GalleryMenu *menu)
{
    GalleryPanel_construct(self, 0, SongPanel::SONGS, "mgn", GALLERY_SONGS, menu);
    setVtable(self, SongPanel_vtable);
    self->title = 0;
    self->stream = -1;
    self->unknown_15C = 0;
    self->question = 0;
    self->degrees = 0;
    self->turnsLeft = 0;
    self->isClosing = false;
    self->background = 0;
    self->bobAngle = 0;

    simd::Octaword name;
    ModelScenes *scenes = getSceneManager();
    setName(&name, "default");
    ModelScene *scene = SceneManager_create(scenes, &name);
    Scene_addDefaultLights(scene);
    View *view = D_0064943C;
    SceneCamera_setSize(view, 512, pictureHeight);
    SceneCamera_lookAt(view, vector(0.0f, 0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 1.0f, 0.0f), vector(0.0f, -1.0f, 0.0f, 0.0f), 0.0f);
    SceneCamera_setAngle(view, 10.0f);
    SceneCamera_setWide(view, 1);

    self->isOwned[0] = true;
    {
        s32 i = 0;
        const PlayerStatus *status = &playerStatus;
        const bool *item = (const bool *)&status->collected[ITEM_SONGS];
        for (; i < SongPanel::SONGS - 1; ++i)
            movedBy(self, i)->isOwned[1] = *item++;
    }

    Matrix world, turn, other, size;
    for (s32 i = 0; i < SongPanel::SONGS; ++i) {
        const SongEntry *songs = songEntries;
        s32 offset = sizeof(SongEntry) * i;
        /* matching device: subtracting the negated offset keeps the table as the first operand of the sum. */
        s32 back = -offset;
        const SongEntry *song = (const SongEntry *)((s32)songs - back);
        f32 tilt = -0.5235986114f;
        /* matching device: takes the place between this constant and the next one. */
        asm("" : "+f"(tilt));
        f32 x = song->x;
        f32 z = song->z;
        s128 xy;
        /* matching device: the third operand counts one more use of the entry, which puts it in t7. */
        asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(0.0f), "r"(x), "r"(song));
        s128 zw = m2c_ee_ppacw_bits(0.0f, z);
        world = moved(turn, m2c_ee_ppacw(zw, xy));
        turn = turnX(other, tilt);
        turn.row[3] = asPoint(vector(0.0f, 0.0f, 10.0f, 0.0f));
        turn = multiply(other, turn, world);
        /* matching device: copy the rows one by one, so that the last one is stored directly from vf0. */
        Matrix &small = scaled(size, 0.01f);
        other.row[0] = small.row[0];
        other.row[1] = small.row[1];
        other.row[2] = small.row[2];
        other.row[3] = (s128)unit;
        /* matching device: keep the position in t6. */
        register s128 position asm("$14") = turn.row[3];
        other.row[3] = asPoint(position);
        world = other;
        setName(&name, ((const SongEntry *)(offset + (s32)songs))->model);
        movedBy(self, i * sizeof(StageModel *))->models[0] = Scene_createModel(scene, &name, &world, 0);
        Model_setTint(movedBy(self, i * sizeof(StageModel *))->models[0], vector(0.3f, 0.3f, 0.3f, 1.0f), 1.0f);
        if (!movedBy(self, i)->isOwned[0])
            movedBy(self, i * sizeof(StageModel *))->models[0]->isVisible = false;
    }

    size = scaled(other, 0.03f);
    turn = turnY(world, PI);
    size = multiply(other, turn, size);
    size.row[3] = asPoint(vector(0.0f, -0.5f, 10.0f, 0.0f));
    setName(&name, "pl_b_mgc_djinn");
    self->genie = Scene_createModel(scene, &name, &size, 0);
    void *motion = self->genie->motion;
    setName(&name, "pl_b_mgc_djinn_dnc1");
    Animator_setMotionByName(motion, &name);
    self->playedSong = -1;

    LayoutSet *layouts = menu->layouts;
    {
        AnimatedLayout *arrows = LayoutSet_findText(layouts, "ui_gallery_arrow");
        if (arrows) {
            AnimatedLayout_show(arrows, true);
            AnimatedLayout_setPriority(arrows, 0);
            arrows->time.wraps = true;
            playToEnd(arrows);
        }
    }
    {
        AnimatedLayout *help = LayoutSet_play(layouts, "ui_gallery_help");
        if (help)
            AnimatedLayout_setPriority(help, 0);
    }
    music_fadeTo(0.0f, 1.0f);
    AnimatedLayout *help = LayoutSet_findText(menu->layouts, "ui_gallery_help");
    if (help)
        playToEnd(help);
}

void SongPanel_construct_base(SongPanel *self, GalleryMenu *menu)
{
    SongPanel_init(self, menu);
}

void SongPanel_construct(SongPanel *self, GalleryMenu *menu)
{
    SongPanel_init(self, menu);
}

/* Stops the music and removes the scene. */
static inline __attribute__((always_inline)) void SongPanel_end(SongPanel *self)
{
    simd::Octaword name;

    setVtable(self, SongPanel_vtable);
    removeText(self->title);
    delete self->question;
    screenModels_deleteAll();
    if (self->stream >= 0) {
        SoundStream_close(self->stream);
        self->stream = -1;
    }
    ModelScenes *scenes = getSceneManager();
    setName(&name, "default");
    SceneManager_remove(scenes, &name);
    GalleryPanel_destruct_base(self);
}

void SongPanel_destruct_base(SongPanel *self)
{
    SongPanel_end(self);
}

void SongPanel_destruct(SongPanel *self)
{
    SongPanel_end(self);
}

void SongPanel_delete(SongPanel *self)
{
    SongPanel_end(self);
    _ZdlPv(self);
}

/* The Japanese version puts the middle of the title on the right side; in the later ones it begins on the left. */
#ifdef VERSION_SCPS_15096
#define SONG_TITLE_X 400
#define SONG_TITLE_CENTRED 1
#else
#define SONG_TITLE_X 32
#define SONG_TITLE_CENTRED 0
#endif

/* Makes the name of the song in front. */
void SongPanel_showTitle(SongPanel *self)
{
    char key[96];
    simd::Octaword titleStyle;

    removeText(self->title);
    sprintf(key, "mgn_%d", self->index);
    titleStyle = self->titleStyle;
    self->title = text_create("itemtext", key, &titleStyle);
    PLACE_LABEL(SHandle_h2p(self->title), m2c_ee_vec4_bits(SONG_TITLE_X, 32, 1, 1));
    TextLabel_setCentred(SHandle_h2p(self->title), SONG_TITLE_CENTRED);
    TextLabel_setStays(SHandle_h2p(self->title), 1);
}

/* The genie begins another motion. */
static inline void playMotion(SongPanel *self, simd::Octaword &name, const char *text)
{
    void *motion = self->genie->motion;
    setName(&name, text);
    Animator_setMotionByName(motion, &name);
}

/* Turns the wheel by 10 degrees in each frame until the chosen disc is in front; that one is twice as large, bright and goes
 * up and down. The music and the dance of the genie change with it. CROSS asks whether he shall take the song. */
void SongPanel_update(SongPanel *self)
{
    if (self->isClosed)
        return;
    if (self->isClosing) {
        if (!screenFade_isBusy()) {
            screenModels_deleteAll();
            LayoutSet_showAll(self->menu->layouts, false);
            self->isClosed = true;
        }
        return;
    }

    simd::Octaword name;
    setName(&name, "ui_gallery_majin");
    gallery_drawBackground(&name, self->background, self->background);
    SceneCamera_update(D_0064943C);
    SceneManager_draw(getSceneManager());
    Animator_advance(self->genie->motion, 1, 0, game_pictureTime);
    self->bobAngle += 0.09424775839f;
    if (self->bobAngle > PI)
        self->bobAngle -= PI;

    s32 target = self->index * 90;
    if (self->degrees >= 360)
        self->degrees -= 360;
    if (self->degrees < 0)
        self->degrees += 360;
    if (abs(target - self->degrees) <= 10)
        self->degrees = target;
    else if (self->turnsLeft)
        self->degrees -= 10;
    else
        self->degrees += 10;

    v2di zero = (v2di)(s128)0;
    for (s32 i = 0; i < SongPanel::SONGS; ++i) {
        Matrix local, world, other, size, product;
        f32 tilt = -0.5235986f;
        const SongEntry *song;
        /* matching device: add the table and the offset in this order, after the tilt is loaded. */
        asm("addu %0,%1,%2" : "=&r"(song) : "r"(songEntries), "r"(i * sizeof(SongEntry)), "f"(tilt));
        f32 z = song->z;
        f32 x = song->x;
        /* matching device: load Z, then X, and finish both loads before the vector is made. */
        asm("" : "+r"(x) : "r"(z));
        asm("" : "+r"(z) : "r"(song));
        local = movedWithZero(world, vector(x, 0.0f, z, 0.0f), zero);
        world = turnX(other, tilt);
        size = turnY(product, self->degrees * RADIANS);
        world = multiply(other, world, size);
        world.row[3] = asPoint(vector(0, 0, 10, 0));
        world = multiply(product, world, local);
        if (i == self->index) {
            Model_setTint(self->models[i], vector(1, 1, 1, 1), 1);
            f32 height = fastSin(self->bobAngle) * 0.1f;
            product = scaledInVf1(size, 0.02f);
            Vec position = (Vec)world.row[3];
            product.row[3] = asPoint((s128)__builtin_mips5900_vadd(15, position, (Vec)withY((s128)zero, height), position));
            local = product;
        } else {
            Model_setTint(self->models[i], vector(0.3f, 0.3f, 0.3f, 1), 1);
            product = scaledRowByRow(size, 0.01f);
            product.row[3] = asPoint(world.row[3]);
            local = product;
        }
        Model_setMatrix(self->models[i], &local);
    }

    if (self->question) {
        self->question->update();
        if (!self->question->isClosed)
            return;
        if (self->question->answer == ANSWER_YES)
            D_006499C0 = self->index;
        delete self->question;
        self->question = 0;
        playMotion(self, name, songEntries[self->index].motion);
        AnimatedLayout *help = LayoutSet_findText(self->menu->layouts, "ui_gallery_help");
        if (help)
            playToEnd(help);
        return;
    }

    MenuPad *pad = menuKeys;
    s32 input = MenuKeys_get(pad, 0);
    if (self->index * 90 == self->degrees) {
        s32 step = 0;
        if (input == MENU_RIGHT || input == MENU_PAGE_RIGHT) {
            self->turnsLeft = 0;
            step = 1;
        } else if (input == MENU_LEFT || input == MENU_PAGE_LEFT) {
            self->turnsLeft = 1;
            step = -1;
        }
        do {
            self->index += step;
            if (self->index >= self->count)
                self->index = 0;
            if (self->index < 0)
                self->index = self->count - 1;
        } while (!self->isOwned[self->index]);
    }

    bool isNew = false;
    if (self->playedSong != self->index) {
        sound_play(self->moveSound);
        self->playedSong = self->index;
        isNew = true;
    }
    if (isNew) {
        SongPanel_showTitle(self);
        if (self->stream >= 0) {
            SoundStream_close(self->stream);
            self->stream = -1;
        }
        /* matching device: hide the constant address so that it stays the first operand of the sum. */
        register const SongEntry *songs asm("s1") = songEntries;
        asm("" : "+r"(songs));
        const SongEntry *song = songs + self->index;
        self->stream = SoundStream_open(song->sound);
        SoundStream_setLoop(self->stream, 1);
        SoundStream_play(self->stream);
        SoundStream_setVolume(self->stream, (s32)(SoundConfig_getMusicVolume(D_006981A8, 1.0f) * 100.0f));
        playMotion(self, name, songs[self->index].motion);
    }

    if (MenuKeys_get(pad, 0) == MENU_ACCEPT) {
        QuestionPanel *question = (QuestionPanel *)_Znwj(sizeof(QuestionPanel));
        QuestionPanel_construct(question, QuestionPanel::SONG, self->index, self->menu);
        self->question = question;
        playMotion(self, name, "pl_b_mgc_djinn_cmd");
        AnimatedLayout *help = LayoutSet_findText(self->menu->layouts, "ui_gallery_help");
        if (help)
            playBack(help);
    } else if (MenuKeys_get(pad, 0) == MENU_CANCEL) {
        screenFade_toBlack(1);
        self->isClosing = true;
        sound_play(self->cancelSound);
        if (self->stream >= 0) {
            SoundStream_close(self->stream);
            self->stream = -1;
        }
        music_fadeTo(1, 1);
    }

    self->background += 0.001f;
    if (self->background > 1.0f)
        self->background -= 1.0f;
}

/* ---- CarPanel -------------------------------------------------------------------------------------------------------- */

/* matching device: a pair of lanes that also names the three rows of the size. It gives the rows the priority of the
 * coordinates and decides which vector registers they get. */
static inline s128 pairWithRows(f32 high, f32 low, Vec x, Vec y, Vec z)
{
    s128 result;
    asm("ppacw %0,%1,%2" : "=r"(result) : "r"(high), "r"(low), "j"(x), "j"(y), "j"(z));
    return result;
}

/* Makes the models of the four cars on a wheel. The first one is always there; the girl has cars of her own. */
static inline __attribute__((always_inline)) void CarPanel_init(CarPanel *self, GalleryMenu *menu)
{
    GalleryPanel_construct(self, 0, CarPanel::CARS, "mn4", GALLERY_CARS, menu);
    setVtable(self, CarPanel_vtable);
    self->title = 0;
    self->text = 0;
    self->unknown_168 = false;
    self->question = 0;
    CarPanel_showTexts(self);
    self->degrees = 0;
    self->turnsLeft = 0;
    self->whiteTime = 0;
    self->background = 0.0f;
    self->angles[0] = 0.0f;
    self->angles[1] = 0.0f;
    self->angles[2] = 0.0f;
    self->angles[3] = 0.0f;
    self->isOwned[0] = true;
    self->isClosing = false;
    {
        s32 i = 0;
        const PlayerStatus *status = &playerStatus;
        const bool *item = (const bool *)&status->collected[ITEM_CARS];
        for (; i < CarPanel::CARS - 1; ++i)
            movedBy(self, i)->isOwned[1] = *item++;
    }

    for (s32 i = 0; i < CarPanel::CARS; ++i) {
        Matrix local, other, size, world, product;
        local = turnY(other, self->angles[i]);

        /* The size and the place on the wheel. */
        Matrix_construct(&world);
        Vec v = (Vec)simd_Vector_make(0.08f, 0.08f, 0.08f, 0.0f);
        Vec rowX = __builtin_mips5900_vsub(14, v, v, v);
        Vec rowY = __builtin_mips5900_vsub(13, v, v, v);
        Vec rowZ = __builtin_mips5900_vsub(11, v, v, v);
        Vec rowW = unit;
        world.row[3] = (s128)rowW;
        size.row[3] = (s128)rowW;
        const CarEntry *cars = carEntries;
        s32 offset = sizeof(CarEntry) * i;
        /* matching device: subtracting the negated offset keeps the table as the first operand of the sum. */
        s32 back = -offset;
        const CarEntry *car = (const CarEntry *)((s32)cars - back);
        f32 x = car->x;
        /* matching device: the way over 64 bits and the volatile load keep a copy of the address for Z. */
        s64 wide = (s32)car;
        const CarEntry *sameCar = (const CarEntry *)(s32)wide;
        f32 z = *(const volatile f32 *)&sameCar->z;
        s128 xy = pairWithRows(0.0f, x, rowX, rowY, rowZ);
        s128 zw = pairWithRows(0.0f, z, rowX, rowY, rowZ);
        s128 place = m2c_ee_ppacw(zw, xy);
        size.row[2] = (s128)rowZ;
        /* matching device: keep the two stores of Z on opposite sides of the copy, and X and Y alive behind them. */
        asm("" : "+j"(rowZ));
        asm("" : "+j"(rowX), "+j"(rowY) : "j"(rowZ));
        world.row[2] = (s128)rowZ;
        world.row[0] = (s128)rowX;
        world.row[1] = (s128)rowY;
        size.row[0] = (s128)rowX;
        size.row[1] = (s128)rowY;
        size.row[3] = asPoint(place);
        local = multiply(other, size, local);

        world = turnX(size, -0.5235986114f);
        other = turnY(product, self->degrees * RADIANS);
        world = multiply(size, world, other);
        world.row[3] = asPoint(vector(0.0f, 0.0f, 10.0f, 0.0f));
        world = multiply(product, world, local);

        char text[64];
        simd::Octaword name;
        strcpy(text, ((const CarEntry *)(offset + (s32)cars))->model);
        if (playerStatus.character == PLAYER_GIRL)
            text[3] = 'g';
        setName(&name, text);
        self->models[i] = screenModels_create(&name, &world);
        Model_setTint(self->models[i], vector(0.3f, 0.3f, 0.3f, 1.0f), 1.0f);
        if (!movedBy(self, i)->isOwned[0])
            self->models[i]->isVisible = false;
    }

    LayoutSet *layouts = menu->layouts;
    if (layouts) {
        LayoutSet_play(layouts, "ui_gallery_rcc_window");
        LayoutSet_play(layouts, "ui_gallery_namewindow");
        AnimatedLayout *layout = LayoutSet_play(layouts, "ui_gallery_arrow");
        if (layout) {
            AnimatedLayout_setPriority(layout, 0);
            layout->time.wraps = true;
        }
        layout = LayoutSet_play(layouts, "ui_gallery_help");
        if (layout)
            AnimatedLayout_setPriority(layout, 0);
    }
    AnimatedLayout *help = LayoutSet_findText(menu->layouts, "ui_gallery_help");
    if (help)
        playToEnd(help);
}

void CarPanel_construct_base(CarPanel *self, GalleryMenu *menu)
{
    CarPanel_init(self, menu);
}

void CarPanel_construct(CarPanel *self, GalleryMenu *menu)
{
    CarPanel_init(self, menu);
}

static inline __attribute__((always_inline)) void CarPanel_removeAll(CarPanel *self)
{
    setVtable(self, CarPanel_vtable);
    removeText(self->title);
    removeText(self->text);
    delete self->question;
    screenModels_deleteAll();
}

void CarPanel_destruct_base(CarPanel *self)
{
    CarPanel_removeAll(self);
    endPanel(self);
}

void CarPanel_destruct(CarPanel *self)
{
    CarPanel_removeAll(self);
    endPanel(self);
}

void CarPanel_delete(CarPanel *self)
{
    CarPanel_removeAll(self);
    GalleryPanel_destruct_base(self);
    _ZdlPv(self);
}

/* The player takes the car in front. The picture gets white for half a second; EntryMenu_close changes the car. */
void CarPanel_takeCar(CarPanel *self)
{
    simd::Octaword name;

    D_006499AC = self->index;
    self->chosen = self->index;
    setName(&name, "COM2_SYS_OK1");
    sound_play(name);
    screenFade_toWhite(0.5f);
    self->whiteTime = 30;
}

/* Makes the name of the car in front and the text about it. For the girl the first two cars have changed places. */
void CarPanel_showTexts(CarPanel *self)
{
    char key[64];
    simd::Octaword textStyle, titleStyle;
    s32 number;

    removeText(self->title);
    removeText(self->text);
    number = self->index;
    if (playerStatus.character == PLAYER_GIRL) {
        if (!number)
            number = 1;
        else if (number == 1)
            number = 0;
    }
    sprintf(key, "mn4_%d", number);
    titleStyle = self->titleStyle;
    self->title = text_create("itemtext", key, &titleStyle);
    PLACE_LABEL(SHandle_h2p(self->title), m2c_ee_vec4_bits(256, 32, 1, 1));
    TextLabel_setCentred(SHandle_h2p(self->title), 1);
    TextLabel_setStays(SHandle_h2p(self->title), 1);

    strcat(key, "_text");
    setName(&textStyle, "shop");
    self->text = text_create("itemtext", key, &textStyle);
    PLACE_LABEL(SHandle_h2p(self->text), m2c_ee_vec4_bits(64, 280, 1, 1));
    TextLabel_setStays(SHandle_h2p(self->text), 1);
}

/* As SongPanel_update; the car in front turns around itself. After a yes the player has the car. */
void CarPanel_update(CarPanel *self)
{
    if (self->isClosed)
        return;
    if (self->isClosing) {
        if (!screenFade_isBusy()) {
            screenModels_deleteAll();
            LayoutSet_showAll(self->menu->layouts, false);
            self->isClosed = true;
        }
        return;
    }

    simd::Octaword name;
    setName(&name, "ui_gallery_rcc");
    gallery_drawBackground(&name, self->background, self->background);

    s32 target = self->index * 90;
    if (self->degrees >= 360)
        self->degrees -= 360;
    if (self->degrees < 0)
        self->degrees += 360;
    if (abs(target - self->degrees) <= 10)
        self->degrees = target;
    else if (self->turnsLeft)
        self->degrees -= 10;
    else
        self->degrees += 10;

    f32 &angle = movedBy(self, self->index * sizeof(f32))->angles[0];
    angle += 0.008726643398f;
    if (angle > 6.283184052f)
        angle -= 6.283184052f;

    for (s32 i = 0; i < CarPanel::CARS; ++i) {
        if (i == self->index)
            Model_setTint(self->models[i], vector(1, 1, 1, 1), 1.0f);
        else
            Model_setTint(self->models[i], vector(0.2f, 0.2f, 0.2f, 1), 1.0f);
        Matrix local, other, size, world, product;
        local = turnY(other, self->angles[i]);

        /* The size and the place on the wheel. */
        Matrix_construct(&world);
        Vec v = (Vec)simd_Vector_make(0.08f, 0.08f, 0.08f, 0.0f);
        Vec rowX = __builtin_mips5900_vsub(14, v, v, v);
        Vec rowY = __builtin_mips5900_vsub(13, v, v, v);
        Vec rowZ = __builtin_mips5900_vsub(11, v, v, v);
        Vec rowW = unit;
        world.row[3] = (s128)rowW;
        const CarEntry *cars = carEntries;
        s32 offset = sizeof(CarEntry) * i;
        /* matching device: subtracting the negated offset keeps the table as the first operand of the sum. */
        s32 back = -offset;
        /* matching device: the entry is in t5, and table and offset stay alive behind the sum. */
        register const CarEntry *car asm("$13") = (const CarEntry *)((s32)cars - back);
        asm("" : "+r"(car) : "r"(cars), "r"(offset), "j"(rowZ));
        /* matching device: load X, then Z, into the registers from which the pairs are made. */
        register f32 x asm("$15") = car->x;
        register f32 z asm("$14") = car->z;
        asm("" : "+r"(z) : "r"(x));
        s128 xy = pairWithRows(0.0f, x, rowX, rowY, rowZ);
        s128 zw = pairWithRows(0.0f, z, rowX, rowY, rowZ);
        s128 place = m2c_ee_ppacw(zw, xy);
        size.row[2] = (s128)rowZ;
        /* matching device: stored as a vector, so that the row is not copied to another register. */
        *(Vec *)&world.row[2] = rowZ;
        world.row[0] = (s128)rowX;
        world.row[1] = (s128)rowY;
        size.row[0] = (s128)rowX;
        size.row[1] = (s128)rowY;
        size.row[3] = (s128)rowW;
        size.row[3] = asPoint(place);
        local = multiply(other, size, local);

        world = turnX(size, -0.3490657508f);
        other = turnY(product, self->degrees * RADIANS);
        world = multiply(size, world, other);
        world.row[3] = asPoint(vector(0.0f, 0.2f, 10.0f, 0.0f));
        world = multiply(product, world, local);
        Model_setMatrix(self->models[i], &world);
    }
    self->background += 0.001f;
    if (self->background > 1.0f)
        self->background -= 1.0f;

    if (self->question) {
        self->question->update();
        if (!self->question->isClosed)
            return;
        if (self->question->answer == ANSWER_YES)
            CarPanel_takeCar(self);
        delete self->question;
        self->question = 0;
        CarPanel_showTexts(self);
        AnimatedLayout *layout = LayoutSet_findText(self->menu->layouts, "ui_gallery_rcc_window");
        if (layout)
            layout->time.target = layout->layout->data->length - 1.0f;
        layout = LayoutSet_findText(self->menu->layouts, "ui_gallery_help");
        if (layout)
            playToEnd(layout);
        return;
    }
    if (self->whiteTime > 0) {
        if (--self->whiteTime == 0)
            screenFade_fromLast(0.8f);
        return;
    }

    MenuPad *pad = menuKeys;
    bool hasTurned = false;
    s32 input = MenuKeys_get(pad, 0);
    s32 previous = self->index;
    s32 step = 0;
    if (input == MENU_RIGHT || input == MENU_PAGE_RIGHT) {
        self->turnsLeft = 0;
        step = 1;
        hasTurned = true;
    } else if (input == MENU_LEFT || input == MENU_PAGE_LEFT) {
        self->turnsLeft = 1;
        step = -1;
        hasTurned = true;
    }
    do {
        self->index += step;
        if (self->index >= self->count)
            self->index = 0;
        if (self->index < 0)
            self->index = self->count - 1;
    } while (!self->isOwned[self->index]);
    if (previous != self->index)
        sound_play(self->moveSound);
    if (hasTurned)
        CarPanel_showTexts(self);

    if (MenuKeys_get(pad, 0) == MENU_ACCEPT) {
        QuestionPanel *question = (QuestionPanel *)_Znwj(sizeof(QuestionPanel));
        QuestionPanel_construct(question, QuestionPanel::CAR, self->index, self->menu);
        self->question = question;
        removeText(self->text);
        AnimatedLayout *layout = LayoutSet_findText(self->menu->layouts, "ui_gallery_rcc_window");
        if (layout)
            layout->time.target = 0.0f;
        layout = LayoutSet_findText(self->menu->layouts, "ui_gallery_help");
        if (layout)
            playBack(layout);
    } else if (MenuKeys_get(pad, 0) == MENU_CANCEL) {
        screenFade_toBlack(1.0f);
        sound_play(self->cancelSound);
        self->isClosing = true;
    }
}

/* ---- GalleryMenu: what all menus do ---------------------------------------------------------------------------------- */

/* Opens a panel on the chosen object; the one before is deleted. */
void GalleryMenu_setPanel(GalleryMenu *self, GalleryPanel *panel)
{
    delete self->panel;
    self->panel = panel;
}

void GalleryMenu_destruct_base(GalleryMenu *self)
{
    delete self->panel;
    self->panel = 0;
}

/* An iterator over the files in a folder of the file manager. */
struct FileIterator {
    void *entry;
};

struct LayoutFileEntry {
    const char *name;
    s32 unknown_04;
    void *data;
    s32 size;
};

struct LayoutFileReader { void *data; u8 pad04[12]; };
struct LayoutFileList { void *entries; };

void FileList_construct(FileIterator *);
void FileList_destruct(FileIterator *);
s32 FileList_atEnd(FileIterator *);
s32 FileList_getSize(FileIterator *);
const char *FileList_getName(FileIterator *);
void FileList_next(FileIterator *);
void *FileList_getData(FileIterator *);
s32 FileReader_listDirectory(FileManager *, FileIterator *, const char *folder, const char *extension);
void PackageSection_construct(LayoutFileList *);
void PackageSection_destruct(LayoutFileList *);
s32 PackageSection_getCount(LayoutFileList *);
LayoutFileEntry *PackageSection_getEntry(LayoutFileList *, s32 index);
void PackageReader_construct(LayoutFileReader *, void *file);
void PackageReader_destruct(LayoutFileReader *);
void PackageReader_getSection(LayoutFileReader *, const char *type, LayoutFileList *);
void PackageReader_addResources(LayoutFileReader *);         /* loads the textures of the file */
void PackageReader_removeResources(LayoutFileReader *);         /* frees them */
}

struct FoundFiles : FileIterator {
    bool isAtEnd() { return FileList_atEnd(this); }
    void next() { FileList_next(this); }
    void *data() { return FileList_getData(this); }
    s32 size() { return FileList_getSize(this); }
    const char *name() { return FileList_getName(this); }
};

struct LayoutReader : LayoutFileReader {
    LayoutReader(void *file) { PackageReader_construct(this, file); }
    ~LayoutReader() { PackageReader_destruct(this); }
};

struct LayoutList : LayoutFileList {
    LayoutList() { PackageSection_construct(this); }
    ~LayoutList() { PackageSection_destruct(this); }
    s32 count() { return PackageSection_getCount(this); }
    LayoutFileEntry *at(s32 index) { return PackageSection_getEntry(this, index); }
};

extern "C" {

/* Loads one of the four files with layouts and all texts of the gallery. A layout whose name ends with "_b" is only for the
 * boy, one with "_g" only for the girl. In the station it hides the energy and the gadget buttons. */
void GalleryMenu_loadLayouts(GalleryMenu *self, GalleryMenu::LayoutFile layoutFile)
{
    self->layoutFile = layoutFile;
    bool isBoy = playerStatus.character == PLAYER_BOY;
    spriteLayers_create(GalleryMenu::LAYER, 32, 32);
    FileManager *files = fileReader();
    if (layoutFile == GalleryMenu::UI_STATION_GALLERY)
        FileReader_endPreload(files);
    strcpy(self->layoutPath, gallery_layoutFiles[self->layoutFile]);
    strcat(self->layoutPath, ".sz");
    void *file = FileReader_load(files, self->layoutPath, FileReader_getDefaultAllocator(files), 0);
    strcpy(self->layoutPath, gallery_layoutFiles[self->layoutFile]);

    LayoutReader reader(file);
    simd::Octaword name;
    LayoutList list;
    LayoutSet *layouts = (LayoutSet *)_Znwj(sizeof(LayoutSet));
    LayoutSet_construct(layouts);
    self->layouts = layouts;
    PackageReader_addResources(&reader);
    PackageReader_getSection(&reader, "uis", &list);
    for (s32 i = 0; i < list.count(); ++i) {
        const char *text = list.at(i)->name;
        const char *ending = text + strlen(text) - 2;
        if (!strcmp(ending, "_b") && !isBoy)
            continue;
        if (!strcmp(ending, "_g") && isBoy)
            continue;
        setName(&name, text);
        LayoutSet_add(self->layouts, &name, list.at(i)->data, GalleryMenu::LAYER);
        AnimatedLayout *layout = LayoutSet_find(self->layouts, name);
        AnimatedLayout_show(layout, false);
        Layout_visitPictures(layout->layout);
    }

    FileReader_load(files, "/etc/shop/gallery_text.bin.sz", FileReader_getDefaultAllocator(files), 0);
    if (!isDemo())
        FileReader_load(files, "/etc/shop/itemtext.bin.sz", FileReader_getDefaultAllocator(files), 0);
    FoundFiles found;
    FoundFiles *texts = &found;
    FileList_construct(texts);
    FileReader_listDirectory(files, texts, "/etc/shop", "bin");
    FoundFiles *it = texts;
    /* matching device: keep the iterator apart from the pointer to it. */
    asm("" : "+r"(it));
    for (; !it->isAtEnd(); it->next()) {
        void *data = it->data();
        s32 size = it->size();
        text_addFile(data, size, it->name(), 2);
    }
    texts = it;
    if (self->layoutFile == GalleryMenu::UI_STATION_GALLERY) {
        StatusEnergy_fadeTo(D_006A3318, 0.0f, 0.08f);
        GadgetButtons_fadeTo(gadgetButtons_instance, 0.0f, 0.08f);
    }
    /* matching device: keep the copy back as a move of its own. */
    asm("" : "+r"(it));
    FileList_destruct(texts);
}

void GalleryMenu_updateLayouts(GalleryMenu *self)
{
    if (self->layouts)
        LayoutSet_update(self->layouts);
}

void GalleryMenu_drawLayouts(GalleryMenu *self)
{
    if (self->layouts)
        LayoutSet_draw(self->layouts);
}

/* Undoes GalleryMenu_loadLayouts. */
void GalleryMenu_freeLayouts(GalleryMenu *self)
{
    char *path = self->layoutPath;
    FileManager *files = fileReader();
    LayoutReader reader(FileReader_load(files, path, FileReader_getDefaultAllocator(files), 0));
    LayoutList list;

    PackageReader_removeResources(&reader);
    FileReader_free(files, path);
    LayoutSet_clear(self->layouts);
    LayoutSet *layouts = self->layouts;
    if (layouts) {
        LayoutSet_destruct(layouts);
        _ZdlPv(layouts);
    }
    self->layouts = 0;
    removeText(self->title);
    spriteLayers_delete(GalleryMenu::LAYER);
    text_removeFile("gallery_text");
    FileReader_free(files, "/etc/shop/gallery_text.bin");
    if (!isDemo()) {
        text_removeFile("itemtext");
        FileReader_free(files, "/etc/shop/itemtext.bin");
    }
    if (self->layoutFile == GalleryMenu::UI_STATION_GALLERY) {
        StatusEnergy_fadeTo(D_006A3318, 1.0f, 0.08f);
        GadgetButtons_fadeTo(gadgetButtons_instance, 1.0f, 0.08f);
    }
}

/* Updates the panel if one is open. Otherwise LEFT and RIGHT choose the next available object: the camera flies to it in half
 * a second, it lights up and its name is shown. CROSS takes it, TRIANGLE closes the menu. */
void GalleryMenu_choose(GalleryMenu *self)
{
    if (self->panel) {
        self->panel->update();
        if (self->panel->isClosed) {
            delete self->panel;
            self->panel = 0;
            AnimatedLayout *window = LayoutSet_find(self->layouts, makeName("ui_gallery_window"));
            if (window)
                AnimatedLayout_show(window, true);
            GalleryMenu_showTitle(self);
            AnimatedLayout *help = LayoutSet_findText(self->layouts, "ui_gallery_help");
            if (help)
                playToEnd(help);
        }
        return;
    }
    if (self->isCancelled) {
        self->isClosed = true;
        return;
    }
    if (self->isClosed) {
        self->isClosed = true;
        return;
    }

    MenuPad *pad = menuKeys;
    s32 step = 0;
    s32 input = MenuKeys_get(pad, 2);
    if (input == MENU_RIGHT || input == MENU_PAGE_RIGHT)
        step = 1;
    else if (input == MENU_LEFT || input == MENU_PAGE_LEFT)
        step = -1;
    do {
        self->index += step;
        if (self->index < 0)
            self->index = self->count - 1;
        if (self->index >= self->count)
            self->index = 0;
    } while (!self->isAvailable[self->index]);

    if (self->shownIndex != self->index) {
        if (self->shownIndex >= 0) {
            RoomObject *object = entities_find(makeName(self->entries[self->shownIndex].object));
            if (object) {
                GalleryItemIF *item = (GalleryItemIF *)object->query(NAME_galleryItemIF);
                if (item)
                    item->setChosen(false);
            }
            sound_play(self->moveSound);
        }
        cameras_changeByName(makeName(self->entries[self->index].object), 0, 0.5f);
        GalleryMenu_showTitle(self);
        self->shownIndex = self->index;
        RoomObject *object = entities_find(makeName(self->entries[self->index].object));
        if (object) {
            GalleryItemIF *item = (GalleryItemIF *)object->query(NAME_galleryItemIF);
            if (item) {
                item->setChosen(true);
                item->getMatrix(self->itemMatrix);
            }
        }
    }

    if (MenuKeys_get(pad, 0) == MENU_ACCEPT) {
        self->isAccepted = true;
    } else if (MenuKeys_get(pad, 0) == MENU_CANCEL) {
        RoomObject *object = entities_find(makeName(self->entries[self->index].object));
        if (object) {
            GalleryItemIF *item = (GalleryItemIF *)object->query(NAME_galleryItemIF);
            if (item)
                item->setChosen(false);
        }
        LayoutSet_showAll(self->layouts, false);
        sound_play(self->cancelSound);
        self->isCancelled = true;
    }
}

static inline void setUnit(Matrix &matrix)
{
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    matrix.row[3] = w;
    matrix.row[1] = y;
    matrix.row[0] = x;
    matrix.row[2] = z;
}

/* Makes a camera for each object, with the name of the object: 30 in front of it, where its Z axis points. The three rooms
 * have functions of their own instead. */
void GalleryMenu_addCameras(GalleryMenu *self)
{
    self->oldCamera = cameras_getCurrent()->name;
    for (s32 i = 0; i < self->count; ++i) {
        RoomObject *object = entities_find(makeName(self->entries[i].object));
        Matrix matrix;
        Matrix_construct(&matrix);
        if (object) {
            object->getMatrix(0, &matrix);
        } else {
            /* matching device: the unit matrix is copied twice. */
            Matrix copy, other;
            Matrix_construct(&other);
            setUnit(other);
            copy = other;
            matrix = copy;
        }
        ItemCamera *camera = (ItemCamera *)_Znwj(sizeof(ItemCamera));
        Camera_construct_base(camera, makeName(self->entries[i].object));
        setVtable(camera, ItemCamera_vtable);
        camera->fixedTarget = matrix.row[3];
        Vec z = (Vec)matrix.row[2];
        Vec position = (Vec)matrix.row[3];
        Vec offset = __builtin_mips5900_vmulf(15, z, 30.0f, z);
        (Vec &)camera->fixedPosition = __builtin_mips5900_vadd(15, position, offset, position);
        cameras_add(camera);
    }
}

/* Goes back to the camera of before in one second and removes the others. */
void GalleryMenu_removeCameras(GalleryMenu *self)
{
    simd::Octaword name;

    cameras_changeByName(self->oldCamera, 0, 1.0f);
    for (s32 i = 0; i < self->count; i++) {
        setName(&name, itemOf(self->entries, i).object);
        Camera *camera = cameras_find(&name);
        if (camera)
            cameras_remove(camera);
    }
}

/* ---- Tables ---------------------------------------------------------------------------------------------------------- */

/* The screen in the room with the games shows a picture of the chosen one. */
void gameMonitor_show(u32 game)
{
    StageModel *monitor = Scene_findModel(SceneManager_getFirst(getSceneManager()), makeName("tra_a_tv04"));
    if (monitor) {
        if (game >= 3)
            Model_restoreTextures(monitor);
        else
            Model_replaceTexture(monitor, makeName("i_tra_a_monita_g00"), makeName(gameMonitor_textures[game]));
    }
}

/* The mask of the comparison as a truth value. */
static inline bool isSame(u128 a, u128 b)
{
    typedef short v8hi __attribute__((vector_size(16)));
    v4si equal = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    v8hi packed = __builtin_mips5900_ppach((v8hi)(s128)0, (v8hi)equal);
    s128 wide = (s128)packed;
    u64 words = wide;
    s32 same;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(same) : "r"(words));
    return same;
}

static inline s32 hasName(const simd::Octaword &a, const simd::Octaword *b)
{
    s32 same = false;
    if (isSame(a.lo, b->lo))
        same = isSame(a.hi, b->hi) != 0;
    return same;
}

/* The object with this name in the room with the exhibits or in the theater, or null. */
const GalleryEntry *galleryEntries_find(const simd::Octaword *object)
{
    simd::Octaword name;

    for (u32 i = 0; i < 9; i++) {
        const GalleryEntry *entry = &galleryEntries_exhibits[i];
        setName(&name, entry->object);
        if ((u8)hasName(name, object))
            return entry;
    }
    for (u32 i = 0; i < 3; i++) {
        const GalleryEntry *entry = &galleryEntries_theater[i];
        setName(&name, entry->object);
        if ((u8)hasName(name, object))
            return entry;
    }
    return 0;
}

static inline __attribute__((always_inline)) u8 isNamed(const simd::Octaword *wanted, const char *text)
{
    simd::Octaword name;
    setName(&name, text);
    /* matching device: the register, and a value that is finished before it becomes a byte. */
    register u128 lo __asm__("t6") = wanted->lo;
    s32 same = EQ128(name.lo, lo) && EQ128(name.hi, wanted->hi);
    __asm__("" : "+r"(same));
    return same;
}

/* Does the object stand in the room with the films and the music, not in the one with the exhibits? */
s32 galleryEntries_isInTheater(const simd::Octaword *object)
{
    for (u32 i = 0; i < 3; i++) {
        if (isNamed(object, galleryEntries_theater[i].object))
            return true;
    }
    return false;
}

/* ---- Making the owners ----------------------------------------------------------------------------------------------- */

void Reference_set(void **reference, void *target);

/* For ScreenLauncherEntity. The menu itself is made in the first update. */
GalleryLauncher *GalleryLauncher_create(s32 room)
{
    GalleryLauncher *self = (GalleryLauncher *)_Znwj(sizeof(GalleryLauncher));
    self->room = room;
    self->wasActive = false;
    setVtable(self, GalleryLauncher_vtable);
    self->isActive = false;
    self->menu = 0;
    Reference_set(&self->unknown_10, 0);
    self->isOpen = false;
    return self;
}

/* The book of the caught monkeys has a scene of its own; all other objects share EntryScene. */
GameScene *gallery_createScene(const simd::Octaword *object, bool startsMusic)
{
    simd::Octaword name;
    setName(&name, "gallery_book");

    s32 isBook = false;
    if (EQ128(object->lo, name.lo))
        isBook = EQ128(object->hi, name.hi) != 0;
    if ((u8)isBook) {
        BookScene *scene = (BookScene *)_Znwj(sizeof(BookScene));
        scene->isEntered = false;
        setVtable(scene, BookScene_vtable);
        ProcessList_construct(&scene->drawList);
        return scene;
    }
    EntryScene *scene = (EntryScene *)_Znwj(sizeof(EntryScene));
    scene->isEntered = false;
    setVtable(scene, EntryScene_vtable);
    EntryMenu_construct(&scene->menu, object);
    scene->object = *object;
    scene->startsMusic = startsMusic;
    return scene;
}

/* ---- Names of the saved games: probably a part of the memory card. The Japanese version has only one pair of names. ---- */

#ifndef VERSION_SCPS_15096
extern const char *D_006923B0, *D_006923B4;     /* Japan */
extern const char *D_006923B8, *D_006923BC;     /* America */
extern const char *D_006923C0, *D_006923C4;     /* Europe */
extern const char *D_006923C8, *D_006923CC;     /* Korea */

/* The folder on the memory card, by the edition of the game. */
const char *saveNames_getFolder(void)
{
    if (language_isEuropean)
        return D_006923C0;
    if (language_current == EDITION_JP)
        return D_006923B0;
    if (language_current == EDITION_US)
        return D_006923B8;
    if (language_current == EDITION_KR)
        return D_006923C8;
    return 0;
}

/* The format of the name of a saved game, for its number. */
const char *saveNames_getFileFormat(void)
{
    if (language_isEuropean)
        return D_006923C4;
    if (language_current == EDITION_JP)
        return D_006923B4;
    if (language_current == EDITION_US)
        return D_006923BC;
    if (language_current == EDITION_KR)
        return D_006923CC;
    return 0;
}
#endif

/* ---- ItemCamera ------------------------------------------------------------------------------------------------------ */

/* matching device: the reference keeps the call from becoming a jump at the end of the callers. */
static inline void endCamera(ItemCamera *const &self)
{
    setVtable(self, ItemCamera_vtable);
    Camera_destruct_base(self);
}

void ItemCamera_destruct(ItemCamera *self)
{
    endCamera(self);
}

void ItemCamera_delete(ItemCamera *self)
{
    setVtable(self, ItemCamera_vtable);
    Camera_destruct_base(self);
    _ZdlPv(self);
}

/* The camera does not move: it copies its two places in each frame. */
void ItemCamera_update(ItemCamera *self)
{
    self->position = self->fixedPosition;
    self->target = self->fixedTarget;
}

/* ---- GalleryViewer and GalleryPanel: the base classes ---------------------------------------------------------------- */

/* The names of the sounds and of the kinds of letters are the same for all viewers. */
void GalleryViewer_construct(GalleryViewer *self, GalleryMenu *menu, s32 firstItem, s32 count, s32 index)
{
    self->menu = menu;
    setVtable(self, GalleryViewer_vtable);
    self->firstItem = firstItem;
    self->count = count;
    self->index = index;
    self->isClosed = false;
    setName(&self->closeSound, "COM2_SYS_Camera_Change2");
    setName(&self->zoomInSound, "COM3_NSYS_Camera_ZoomUP");
    setName(&self->zoomOutSound, "COM3_NSYS_Camera_ZoomDown");
    setName(&self->turnSound, "COM2_PC_Jump_Ground");
    setName(&self->titleStyle, "gallery_title");
    setName(&self->longTextStyle, "gallery_text_long");
    setName(&self->shortTextStyle, "gallery_text_short");
}

void GalleryViewer_destruct(GalleryViewer *self)
{
    setVtable(self, GalleryViewer_vtable);
}

void GalleryViewer_delete(GalleryViewer *self)
{
    setVtable(self, GalleryViewer_vtable);
    _ZdlPv(self);
}

/* What all panels share. The panel is empty until the class below it fills it. */
void GalleryPanel_construct(GalleryPanel *self, s32 firstItem, s32 count, const char *textPrefix, s32 kind, GalleryMenu *menu)
{
    self->count = count;
    setVtable(self, GalleryPanel_vtable);
    self->chosen = -1;
    self->firstItem = firstItem;
    self->kind = kind;
    self->menu = menu;
    self->nextScene.lo = 0;
    self->nextScene.hi = 0;
    self->index = 0;
    self->isClosed = false;
    self->viewer = 0;
    setName(&self->moveSound, "COM2_SYS_Gaget_System");
    setName(&self->cancelSound, "COM2_SYS_Camera_Change2");
    setName(&self->acceptSound, "COM2_SYS_OK1");
    setName(&self->refuseSound, "COM2_SYS_Buzzer");
    setName(&self->titleStyle, "gallery_title");
    strncpy(self->textPrefix, textPrefix, sizeof(self->textPrefix));
}

/* The destructor for the classes below it: deletes the viewer. */
void GalleryPanel_destruct_base(GalleryPanel *self)
{
    setVtable(self, GalleryPanel_vtable);
    delete self->viewer;
}

/* ---- GalleryMenu: the name of the chosen object ---------------------------------------------------------------------- */

/* Writes the name of the chosen object or training. */
void GalleryMenu_showTitle(GalleryMenu *self)
{
    simd::Octaword style, defaultStyle;

    removeText(self->title);
    if (isDemo()) {
        setName(&defaultStyle, "default");
        self->title = text_create("gallery_text", gallery_titles[self->index + self->firstTitle], &defaultStyle);
    } else {
        setName(&style, "gallery_title");
        self->title = text_create("gallery_text", gallery_titles[self->index + self->firstTitle], &style);
    }
    TextLabel_setCentred(SHandle_h2p(self->title), true);
    TextLabel_setStays(SHandle_h2p(self->title), true);
    PLACE_LABEL(SHandle_h2p(self->title), self->titlePlace);
    TextLabel_setScale(SHandle_h2p(self->title), self->titleScale);
}

/* Without a table for its room a menu knows only its first entry. */
const GalleryEntry *GalleryMenu_getEntry(GalleryMenu *self)
{
    return self->entries;
}

/* Only menus with the table of the music have names. */
const simd::Octaword *GalleryMenu_getMusicName(GalleryMenu *, s32)
{
    return 0;
}

/* matching device: the reference keeps the call from becoming a jump at the end of the callers. */
static inline void endMenu(GalleryMenu *const &self)
{
    setVtable(self, GalleryMenu_vtable);
    GalleryMenu_destruct_base(self);
}

void GalleryMenu_destruct(GalleryMenu *self)
{
    endMenu(self);
}

void GalleryMenu_delete(GalleryMenu *self)
{
    setVtable(self, GalleryMenu_vtable);
    GalleryMenu_destruct_base(self);
    _ZdlPv(self);
}

/* ---- GalleryLauncher ------------------------------------------------------------------------------------------------- */

static inline void GalleryLauncher_end(GalleryLauncher *self)
{
    setVtable(self, GalleryLauncher_vtable);
    if (self->menu) {
        self->menu->close();
        delete self->menu;
    }
    setVtable(self, ModalScreen_vtable);
}

void GalleryLauncher_destruct(GalleryLauncher *self)
{
    GalleryLauncher_end(self);
}

void GalleryLauncher_delete(GalleryLauncher *self)
{
    GalleryLauncher_end(self);
    _ZdlPv(self);
}

void GalleryLauncher_draw(GalleryLauncher *)
{
}

/* Makes and opens the menu of the room in the first frame, then updates it until it is closed. */
void GalleryLauncher_update(GalleryLauncher *self)
{
    if (!self->isActive)
        return;
    if (!self->isOpen) {
        s32 room = self->room;
        self->isOpen = true;
        switch (room) {
        case GalleryLauncher::EXHIBITS: {
            ExhibitMenu *menu = (ExhibitMenu *)_Znwj(sizeof(ExhibitMenu));
            GalleryMenu_construct(menu);
            setVtable(menu, ExhibitMenu_vtable);
            StationCommentSlot_construct(&menu->message);
            menu->isReady = false;
            menu->entries = galleryEntries_exhibits;
            menu->count = 9;
            menu->firstTitle = 3;      /* "gallery_name_book" */
            self->menu = menu;
            break;
        }
        case GalleryLauncher::TUTORIALS: {
            TutorialMenu *menu = (TutorialMenu *)_Znwj(sizeof(TutorialMenu));
            TutorialMenu_construct(menu);
            self->menu = menu;
            break;
        }
        case GalleryLauncher::GAMES: {
            GameMenu *menu = (GameMenu *)_Znwj(sizeof(GameMenu));
            GalleryMenu_construct(menu);
            setVtable(menu, GameMenu_vtable);
            StationCommentSlot_construct(&menu->message);
            menu->isReady = false;
            menu->entries = galleryEntries_games;
            menu->count = 3;
            menu->firstTitle = 12;     /* "gallery_name_game3" */
            self->menu = menu;
            break;
        }
        case GalleryLauncher::THEATER: {
            TheaterMenu *menu = (TheaterMenu *)_Znwj(sizeof(TheaterMenu));
            GalleryMenu_construct(menu);
            setVtable(menu, TheaterMenu_vtable);
            StationCommentSlot_construct(&menu->message);
            menu->firstTitle = 0;      /* "gallery_name_dvd" */
            menu->count = 3;
            menu->isReady = false;
            menu->entries = galleryEntries_theater;
#ifndef VERSION_SCPS_15096
            galleryMovies_setLastIndex(0);
#endif
            self->menu = menu;
            break;
        }
        }
        self->menu->open();
    } else if (self->menu) {
        self->menu->update();
        GalleryMenu *menu = self->menu;
        if (menu->isClosed) {
            self->isActive = false;
            self->isOpen = false;
            menu->close();
            delete self->menu;
            self->menu = 0;
        }
    }
}

/* ---- EntryMenu and its scene ----------------------------------------------------------------------------------------- */

/* object is the name of what the player took in the station. It has no table of objects: update finds the one entry. */
void EntryMenu_construct(EntryMenu *self, const simd::Octaword *object)
{
    GalleryMenu_construct(self);
    self->firstTitle = 0;
    /* matching device: the names as pairs of numbers; the compiler may then not change the order of their two halves. */
    u128 *name = (u128 *)&self->object, *nextScene = (u128 *)&self->nextScene;
    const u128 *from = (const u128 *)object;
    name[0] = from[0];
    self->musicNames = 0;
    self->frames = 0;
    self->entries = 0;
    setVtable(self, EntryMenu_vtable);
    self->count = 0;
    name[1] = from[1];
    nextScene[1] = 0;
    nextScene[0] = 0;
}

void EntryScene_destruct(EntryScene *self)
{
    setVtable(self, EntryScene_vtable);
    setVtable(&self->menu, GalleryMenu_vtable);
    GalleryMenu_destruct_base(&self->menu);
    setVtable(self, Scene_vtable);
}

void EntryScene_delete(EntryScene *self)
{
    setVtable(self, EntryScene_vtable);
    setVtable(&self->menu, GalleryMenu_vtable);
    GalleryMenu_destruct_base(&self->menu);
    setVtable(self, Scene_vtable);
    _ZdlPv(self);
}

/* Makes the three layers of sprites, opens the menu and lets the picture come in one second. */
void EntryScene_begin(EntryScene *self)
{
    if (self->startsMusic) {
        simd::Octaword stage;
        setName(&stage, "travel_a");
        music_prepare(&stage, 1);
    }
    MemoryManager_pushGroup("Gallery");
    spriteLayers_create(1, 8, 8);
    spriteLayers_create(3, 8, 8);
    spriteLayers_create(6, 8, 8);
    EntryMenu_open(&self->menu);
    screenFade_delete();
    screenFade_create();
    screenFade_fromBlack(1.0f);
}

/* Closes the menu and frees the three layers. */
s32 EntryScene_end(EntryScene *self)
{
    EntryMenu_close(&self->menu);
    spriteLayers_delete(1);
    spriteLayers_delete(3);
    spriteLayers_delete(6);
    MemoryManager_popGroup();
    return 2;
}

/* The bytes that are 0 become 0xFF, the others 0. */
static inline s128 zeroBytes(s128 value)
{
    s128 mask;
    /* matching device: the compiler would load a zero of its own instead of using register $0. */
    __asm__("pceqb %0,%1,$0" : "=r"(mask) : "r"(value));
    return mask;
}

/* Compares only the bytes that the pattern has. */
static inline s32 matchesPattern(s128 value, s128 pattern)
{
    s128 mask = zeroBytes(zeroBytes(pattern));
    s128 kept = (s128)__builtin_mips5900_pand((m2c_ee_v2di)value, (m2c_ee_v2di)mask);
    s128 same;
    s32 result;
    /* matching device: the comparison and its reduction to one flag as three statements, for the order of the registers. */
    __asm__("pceqw %0,%1,%2" : "=r"(same) : "r"(kept), "r"(pattern));
    __asm__("ppach %0,$0,%1" : "=r"(same) : "r"(same));
    __asm__("not %0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(same));
    return result;
}

static inline bool startsWith(const EntryScene *self, const simd::Octaword &start)
{
    return matchesPattern(self->menu.nextScene.lo, start.lo) && simd_matchesPattern(self->menu.nextScene.hi, start.hi);
}

/* When the menu is closed the game goes on with the film or the scene that the player chose ("mpegdemo_...", "strdemo_...").
 * Otherwise it goes back to the station, into the room where the object stands. */
GameScene *EntryScene_update(EntryScene *self)
{
    screenFade_update();
    EntryMenu_update(&self->menu);
    spriteLayers_draw();
    screenModels_draw();
    screenFade_draw();
    music_update();
    if (!self->menu.isClosed)
        return 0;
    if (startsWith(self, simd::Octaword(NAME_mpegdemo)))
        return MpegDemoScene_create(makeName((const char *)&self->menu.nextScene + (sizeof("mpegdemo_") - 1)), 1, 0);
    if (startsWith(self, simd::Octaword(NAME_strdemo)))
        return StrDemoScene_create(makeName((const char *)&self->menu.nextScene + (sizeof("strdemo_") - 1)), true);
    simd::Octaword place = makeName("player_gallery");
    if (galleryEntries_isInTheater(&self->object))
        place = makeName("player_theater");
    return createAreaScene(simd::Octaword(NAME_entryScene_station), place);
}

/* ---- BookScene: the book of the caught monkeys. Its update is in gallery/. ------------------------------------------- */

static inline void BookScene_free(BookScene *self)
{
    setVtable(self, BookScene_vtable);
    delete self->book;
    ProcessList_destruct(&self->drawList);
    setVtable(self, Scene_vtable);
}

void BookScene_destruct(BookScene *self)
{
    BookScene_free(self);
}

void BookScene_delete(BookScene *self)
{
    BookScene_free(self);
    _ZdlPv(self);
}

/* Makes a scene for the models of the monkeys and opens the book. */
void BookScene_begin(BookScene *self)
{
    simd::Octaword name;
    ModelScenes *scenes = getSceneManager();
    setName(&name, "default");
    SceneManager_create(scenes, &name);
    screenFade_delete();
    screenFade_create();
    ModalScreen *book = MonkeyBook_create();
    self->book = book;
    book->isActive = true;
    ProcessList_add(&self->drawList, ipicStreams_getTask());
    shadow_start(1);
}

/* Removes the scene with the models. The destructor deletes the book. */
s32 BookScene_end(BookScene *)
{
    simd::Octaword name;
    ModelScenes *scenes = getSceneManager();
    setName(&name, "default");
    SceneManager_remove(scenes, &name);
    shadow_stop();
    return 2;
}

/* ---- GalleryPanel and GalleryMenu, continued ------------------------------------------------------------------------- */

void GalleryPanel_destruct(GalleryPanel *self)
{
    setVtable(self, GalleryPanel_vtable);
    delete self->viewer;
}

void GalleryPanel_delete(GalleryPanel *self)
{
    setVtable(self, GalleryPanel_vtable);
    delete self->viewer;
    _ZdlPv(self);
}

/* All objects are available at first; the menus of the rooms look into the state of the player when they open. */
void GalleryMenu_construct(GalleryMenu *self)
{
    setVtable(self, GalleryMenu_vtable);
    self->index = 0;
    self->shownIndex = -1;
    Matrix_construct((Matrix *)self->itemMatrix);
    self->isClosed = false;
    self->isCancelled = false;
    self->isAccepted = false;
    self->layouts = 0;
    self->title = 0;
    self->firstTitle = 0;
    self->panel = 0;
    setName(&self->moveSound, "COM2_SYS_Gaget_System");
    setName(&self->cancelSound, "COM3_NSYS_Cansel");
    setName(&self->acceptSound, "COM2_SYS_OK1");
    for (s32 i = 0; i < GalleryMenu::MAX_ENTRIES; i++)
        self->isAvailable[i] = true;
    self->titlePlace = m2c_ee_vec4_bits(256.0f, 90.0f, 1.0f, 1.0f);
    self->titleScale = m2c_ee_vec4_bits(1.2f, 1.2f, 1.0f, 1.0f);
}

/* The destructor of the four menus that have a message. matching device: with "deletes" in one function, the last call does not
 * become a jump. */
extern "C++" {
template <class Menu>
static inline __attribute__((always_inline)) void endMenuWithMessage(Menu *menu, const void **vtable, bool deletes)
{
    Menu *self = menu;
    setVtable(self, vtable);
    StationCommentSlot_destruct(&menu->message);
    setVtable(self, GalleryMenu_vtable);
    GalleryMenu_destruct_base(self);
    if (deletes)
        _ZdlPv(self);
}
}

/* ---- TheaterMenu ----------------------------------------------------------------------------------------------------- */

void TheaterMenu_destruct(TheaterMenu *self)
{
    endMenuWithMessage(self, TheaterMenu_vtable, false);
}

void TheaterMenu_delete(TheaterMenu *self)
{
    endMenuWithMessage(self, TheaterMenu_vtable, true);
}

/* An object can be chosen if the player has at least one of its things. A demo disc shows a message instead. */
void TheaterMenu_open(TheaterMenu *self)
{
    GalleryMenu_loadLayouts(self, GalleryMenu::UI_STATION_GALLERY);
    if (!isDemo()) {
        self->addCameras();
        self->available = 0;
        const PlayerStatus *status = &playerStatus;
        s32 count = self->count;
        for (s32 i = 0; i < count; i++) {
            self->isAvailable[i] = false;
            const GalleryEntry *entry = &self->entries[i];
            s32 things = entry->count;
            for (s32 n = 0; n < things; n++) {
                if (movedBy(status, entry->firstItem + n)->collected[0]) {
                    self->isAvailable[i] = true;
                    self->available++;
                    break;
                }
            }
        }
        GalleryMenu_chooseFirst(self);
    }
    if (isDemo()) {
        StationCommentSlot_add(&self->message, "area", "not_use01");
        return;
    }
    StationCommentSlot_startIfNew(&self->message, "approach_theatre");
}

/* On a demo disc no cameras were made. */
void TheaterMenu_close(TheaterMenu *self)
{
    GalleryMenu_freeLayouts(self);
    if (!isDemo())
        self->removeCameras();
}

/* Shows the window, the arrows if there are two objects or more, and the pointer, which marks the chosen object. */
static inline void showRoom(GalleryMenu *self, const s32 &available)
{
    LayoutSet_play(self->layouts, "ui_gallery_window");
    if (available >= 2) {
        AnimatedLayout *arrows = LayoutSet_play(self->layouts, "ui_gallery_arrow");
        if (arrows)
            arrows->time.wraps = true;
    }
    LayoutSet_play(self->layouts, "ui_gallery_help");
    PointCursor_openWithoutInput(self->layouts->cursor);
    GalleryMenu_requestFiles(self);
}

/* Puts the pointer on the chosen object: from -1 to 1 becomes 0 to 1. */
static inline void pointAt(PointCursor *cursor, s128 place)
{
    PointCursor_setPoint(cursor, 0, lowWord(place) * 0.5f + 0.5f, secondWord(place) * 0.5f + 0.5f);
}

/* First the message, then the choice. When the player takes an object, the game leaves the station for its EntryScene; for the
 * music collection the music of the station stops (for the songs SongPanel fades it later). */
void TheaterMenu_update(TheaterMenu *self)
{
    simd::Octaword name;

    GalleryMenu_updateLayouts(self);
    GalleryMenu_drawLayouts(self);
    if (self->isClosed)
        return;
    MessageHolder *message = &self->message;
    if (StationCommentSlot_isRunning(message)) {
        StationCommentSlot_update(message);
        return;
    }
    if (!self->isReady) {
        if (isDemo() || self->available == 0) {
            self->isClosed = true;
            return;
        }
        showRoom(self, self->available);
        self->isReady = true;
    }
    self->choose();
    s128 place = SceneCamera_toScreen(D_0064943C, self->itemMatrix[3]);
    pointAt(self->layouts->cursor, place);
    if (self->isAccepted) {
        self->isAccepted = false;
        setName(&name, "ui_gallery_window");
        AnimatedLayout *window = LayoutSet_find(self->layouts, name);
        if (window)
            window->isShown = false;
        removeText(self->title);
        const GalleryEntry *entry = self->getEntry();
        s32 kind = entry->kind;
        if (kind == GALLERY_SONGS) {
            /* The music goes on. (In the retail code this case has a branch of its own.) */
        } else if (kind == GALLERY_MUSIC) {
            costumeBgm_unload();
            costumeBgm_forgetName();
        }
        setName(&name, entry->object);
        stageCommand_breakGame(&name);
    }
}

/* The cameras stand at one place and look at the middle between the object and a point in the room. */
void TheaterMenu_addCameras(TheaterMenu *self)
{
    simd::Octaword name;
    Matrix matrix;

    self->oldCamera = cameras_getCurrent()->name;
    for (s32 i = 0; i < self->count; ++i) {
        setName(&name, itemOf(self->entries, i).object);
        RoomObject *object = entities_findByName(&name);
        Matrix_construct(&matrix);
        object->getMatrix(0, &matrix);
        ItemCamera *camera = (ItemCamera *)_Znwj(sizeof(ItemCamera));
        setName(&name, itemOf(self->entries, i).object);
        Camera_construct_base(camera, name);
        Vec room = (Vec)vector(92.0f, 21.1f, 60.1f, 0.0f);
        Vec place = (Vec)withY(matrix.row[3], 21.1f);
        setVtable(camera, ItemCamera_vtable);
        camera->fixedPosition = vector(29.5f, 31.1f, 27.2f, 1.0f);
        Vec sum = __builtin_mips5900_vadd(15, room, place, room);
        (Vec &)camera->fixedTarget = __builtin_mips5900_vmulf(15, sum, 0.5f, sum);
        cameras_add(camera);
    }
}

const GalleryEntry *TheaterMenu_getEntry(TheaterMenu *self)
{
    return &itemOf(galleryEntries_theater, self->index);
}

/* The names are not set in the room: only EntryMenu loads their table. */
const simd::Octaword *TheaterMenu_getMusicName(TheaterMenu *self, s32 index)
{
    const simd::Octaword *names = self->musicNames;
    return names ? names + index : 0;
}

/* ---- ExhibitMenu ----------------------------------------------------------------------------------------------------- */

void ExhibitMenu_destruct(ExhibitMenu *self)
{
    endMenuWithMessage(self, ExhibitMenu_vtable, false);
}

void ExhibitMenu_delete(ExhibitMenu *self)
{
    endMenuWithMessage(self, ExhibitMenu_vtable, true);
}

/* As TheaterMenu_open, but the first object, the book of the caught monkeys, can always be chosen. */
void ExhibitMenu_open(ExhibitMenu *self)
{
    GalleryMenu_loadLayouts(self, GalleryMenu::UI_STATION_GALLERY);
    if (!isDemo()) {
        self->addCameras();
        self->available = 0;
        const PlayerStatus *status = &playerStatus;
        s32 count = self->count;
        for (s32 i = 0; i < count; i++) {
            const GalleryEntry *entries = self->entries;
            self->isAvailable[i] = false;
            const GalleryEntry *entry = &entries[i];
            if (i == 0) {
                self->isAvailable[0] = true;
                self->available++;
            } else {
                s32 things = entry->count;
                for (s32 n = 0; n < things; n++) {
                    if (movedBy(status, entry->firstItem + n)->collected[0]) {
                        self->isAvailable[i] = true;
                        self->available++;
                        break;
                    }
                }
            }
        }
        GalleryMenu_chooseFirst(self);
    }
    if (isDemo()) {
        StationCommentSlot_add(&self->message, "area", "not_use01");
        return;
    }
    StationCommentSlot_startIfNew(&self->message, "approach_gallery");
}

void ExhibitMenu_close(ExhibitMenu *self)
{
    GalleryMenu_freeLayouts(self);
    if (!isDemo())
        self->removeCameras();
}

/* As TheaterMenu_update. */
void ExhibitMenu_update(ExhibitMenu *self)
{
    simd::Octaword name;

    GalleryMenu_updateLayouts(self);
    GalleryMenu_drawLayouts(self);
    if (self->isClosed)
        return;
    MessageHolder *message = &self->message;
    if (StationCommentSlot_isRunning(message)) {
        StationCommentSlot_update(message);
        return;
    }
    if (!self->isReady) {
        if (isDemo() || self->available == 0) {
            self->isClosed = true;
            return;
        }
        showRoom(self, self->available);
        self->isReady = true;
    }
    self->choose();
    s128 place = SceneCamera_toScreen(D_0064943C, self->itemMatrix[3]);
    pointAt(self->layouts->cursor, place);
    if (self->isAccepted) {
        setName(&name, "ui_gallery_window");
        AnimatedLayout *window = LayoutSet_find(self->layouts, name);
        if (window)
            window->isShown = false;
        removeText(self->title);
        setName(&name, self->getEntry()->object);
        stageCommand_breakGame(&name);
        self->isAccepted = false;
    }
}

/* As TheaterMenu_addCameras; the cameras look at a point nearer to the object. */
void ExhibitMenu_addCameras(ExhibitMenu *self)
{
    simd::Octaword name;
    Matrix matrix;

    self->oldCamera = cameras_getCurrent()->name;
    for (s32 i = 0; i < self->count; ++i) {
        setName(&name, itemOf(self->entries, i).object);
        RoomObject *object = entities_findByName(&name);
        Matrix_construct(&matrix);
        object->getMatrix(0, &matrix);
        ItemCamera *camera = (ItemCamera *)_Znwj(sizeof(ItemCamera));
        setName(&name, itemOf(self->entries, i).object);
        Camera_construct_base(camera, name);
        Vec room = (Vec)vector(78.3f, 15.1f, 6.9f, 0.0f);
        Vec place = (Vec)withY(matrix.row[3], 15.1f);
        setVtable(camera, ItemCamera_vtable);
        camera->fixedPosition = vector(53.9f, 27.2f, -10.1f, 1.0f);
        Vec part = __builtin_mips5900_vmulf(15, room, 0.3f, room);
        Vec rest = __builtin_mips5900_vmulf(15, place, 0.7f, place);
        (Vec &)camera->fixedTarget = __builtin_mips5900_vadd(15, part, rest, part);
        cameras_add(camera);
    }
}

const GalleryEntry *ExhibitMenu_getEntry(ExhibitMenu *self)
{
    return &itemOf(galleryEntries_exhibits, self->index);
}

/* There is no music among the exhibits. */
const simd::Octaword *ExhibitMenu_getMusicName(ExhibitMenu *, s32)
{
    return 0;
}

/* ---- GameMenu. Its open is in gallery/. ------------------------------------------------------------------------------ */

void GameMenu_destruct(GameMenu *self)
{
    endMenuWithMessage(self, GameMenu_vtable, false);
}

void GameMenu_delete(GameMenu *self)
{
    endMenuWithMessage(self, GameMenu_vtable, true);
}

void GameMenu_close(GameMenu *self)
{
    GalleryMenu_freeLayouts(self);
    if (!isDemo())
        self->removeCameras();
}

/* matching device: the reference keeps the call from becoming a jump. */
static inline void updateMessage(MessageHolder *const &message)
{
    StationCommentSlot_update(message);
}

/* matching device: the reference gives the address of the cursor a register of its own. */
static inline void setPointerOpacity(PointCursor *const &cursor, f32 opacity)
{
    PointCursor_setOpacity(cursor, opacity, 0.5f);
}

/* Shows a layout and plays it to its end. */
static inline void playLayout(AnimatedLayout *layout)
{
    AnimatedLayout_show(layout, true);
    playToEnd(layout);
}

/* As TheaterMenu_update, but a minigame begins after a question, without another scene in between. A screen in the room shows a
 * picture of the chosen game. */
void GameMenu_update(GameMenu *self)
{
    AnimatedLayout *layout;
    MessageHolder *message = &self->message;

    GalleryMenu_updateLayouts(self);
    GalleryMenu_drawLayouts(self);
    if (StationCommentSlot_isRunning(message)) {
        updateMessage(message);
        return;
    }
    if (!self->isReady) {
        if (isDemo()) {
            self->isClosed = true;
            return;
        }
        if (self->available == 0) {
            sound_play(self->cancelSound);
            self->isClosed = true;
            return;
        }
        layout = LayoutSet_findText(self->layouts, "ui_gallery_window");
        if (layout)
            playLayout(layout);
        if (self->available > 1) {
            layout = LayoutSet_findText(self->layouts, "ui_gallery_arrow");
            if (layout) {
                playLayout(layout);
                layout->time.wraps = true;
            }
        }
        layout = LayoutSet_findText(self->layouts, "ui_gallery_help");
        if (layout)
            playLayout(layout);
        PointCursor_openWithoutInput(self->layouts->cursor);
        self->isReady = true;
    }
    self->choose();
    gameMonitor_show(self->index);
    setPointerOpacity(self->layouts->cursor, self->panel ? 0.0f : 1.0f);
    s128 place = SceneCamera_toScreen(D_0064943C, self->itemMatrix[3]);
    pointAt(self->layouts->cursor, place);
    if (self->isAccepted) {
        QuestionPanel *question = (QuestionPanel *)_Znwj(sizeof(QuestionPanel));
        QuestionPanel_construct(question, QuestionPanel::MINIGAME, self->index, self);
        GalleryMenu_setPanel(self, question);
        layout = LayoutSet_findText(self->layouts, "ui_gallery_help");
        if (layout) {
            layout->time.target = 0.0f;
            layout->time.step = 1.0f;
        }
        self->isAccepted = false;
    }
}

/* All three cameras are the same. */
void GameMenu_addCameras(GameMenu *self)
{
    simd::Octaword name;
    Matrix matrix;

    self->oldCamera = cameras_getCurrent()->name;
    for (s32 i = 0; i < self->count; ++i) {
        setName(&name, itemOf(self->entries, i).object);
        RoomObject *object = entities_findByName(&name);
        Matrix_construct(&matrix);
        object->getMatrix(0, &matrix);
        ItemCamera *camera = (ItemCamera *)_Znwj(sizeof(ItemCamera));
        setName(&name, itemOf(self->entries, i).object);
        Camera_construct_base(camera, name);
        setVtable(camera, ItemCamera_vtable);
        camera->fixedTarget = vector(-121.5f, 21.9f, -38.6f, 1.0f);
        camera->fixedPosition = vector(-40.5f, 22.0f, -30.3f, 1.0f);
        cameras_add(camera);
    }
}

const GalleryEntry *GameMenu_getEntry(GameMenu *self)
{
    return &itemOf(galleryEntries_games, self->index);
}

const simd::Octaword *GameMenu_getMusicName(GameMenu *self, s32 index)
{
    const simd::Octaword *names = self->musicNames;
    return names ? names + index : 0;
}

/* ---- TutorialMenu ---------------------------------------------------------------------------------------------------- */

/* matching device: two lanes of a vector with an instruction of its own, so that the compiler does not move them. */
static inline v4si pairOf(f32 low, f32 high)
{
    v4si pair;
    __asm__("ppacw %0,%1,%2" : "=r"(pair) : "r"(high), "r"(low));
    return pair;
}

static inline s128 fromPairs(v4si xy, v4si zw) { return (s128)__builtin_mips5900_ppacw(zw, xy); }

/* matching device: the text is chosen before the place for the result. */
static inline void assignName(simd::Octaword &name, const char *text)
{
    name = makeName(text);
}

/* PlayerStatus::character. matching device: as a variable of its own, so that its load is independent of the stores before it. */
extern s32 playerCharacter asm("playerStatus");

/* The menu writes its names at the lower left. The wheel with the costumes shows the boy or the girl. */
void TutorialMenu_construct(TutorialMenu *self)
{
    GalleryMenu_construct(self);
    setVtable(self, TutorialMenu_vtable);
    StationCommentSlot_construct(&self->message);
    /* matching device: as a word, so that it stays before the constants of the vectors. */
    *(s32 *)&self->entries = 0;
    self->isReady = false;
    v4si zw = pairOf(1.0f, 0.0f);
    v4si size = pairOf(0.6f, 0.8f);
    v4si corner = pairOf(130.0f, 392.0f);
    s128 place = fromPairs(corner, zw);
    s128 scale = fromPairs(size, zw);
    self->count = TutorialMenu::ENTRIES;
    self->titlePlace = place;
    self->titleScale = scale;
    self->firstTitle = 16;
    bool isBoy = playerCharacter == PLAYER_BOY;
    self->gadgetBase = makeName("ui_training_menu");
    self->arrow = makeName("ui_training_arrow");
    self->arrow2 = makeName("ui_training_arrow2");
    self->help = makeName("ui_training_help");
    self->nameWindow = makeName("ui_training_name");
    assignName(self->costumeWheel, isBoy ? "ui_training_change_b" : "ui_training_change_g");
    self->gadgetWheel = makeName("ui_training_mecha");
    self->costumeBase = makeName("ui_training_menu_change");
    self->gadgetName = makeName("ui_training_mechaname");
    self->costumeName = makeName("ui_training_changename");
    self->hasCostumes = false;
}

/* ---- EntryMenu ------------------------------------------------------------------------------------------------------- */

void EntryMenu_destruct(EntryMenu *self)
{
    endMenu(self);
}

void EntryMenu_delete(EntryMenu *self)
{
    setVtable(self, GalleryMenu_vtable);
    GalleryMenu_destruct_base(self);
    _ZdlPv(self);
}

/* The songs and the cars have layout files of their own. */
void EntryMenu_open(EntryMenu *self)
{
    s32 kind = galleryEntries_find(&self->object)->kind;
    self->kind = kind;
    GalleryMenu::LayoutFile layoutFile = GalleryMenu::UI_CHANGE_MAJIN;
    if (kind != GALLERY_SONGS)
        layoutFile = kind == GALLERY_CARS ? GalleryMenu::UI_CHANGE_CAR : GalleryMenu::UI_GALLERY;
    GalleryMenu_loadLayouts(self, layoutFile);
    FileManager *files = fileReader();
    self->musicNames = (const simd::Octaword *)FileReader_load(files, "/etc/shop/itemtbl.bin.sz", FileReader_getDefaultAllocator(files), 0);
    self->chosen = -1;
}

/* matching device: the reference keeps the call from becoming a jump. */
static inline void changeCar(const s32 &car)
{
    rcCar_setKind(car);
}

/* If the player has taken a car, the game changes to it now. */
void EntryMenu_close(EntryMenu *self)
{
    GalleryMenu_freeLayouts(self);
    FileReader_free(fileReader(), "/etc/shop/itemtbl.bin");
    self->musicNames = 0;
    if (self->kind == GALLERY_CARS && self->chosen >= 0) {
        s32 car = D_006499AC;
        changeCar(car);
    }
}

/* After ten frames it opens the panel for the object; when that is closed, it takes the result and closes itself. */
void EntryMenu_update(EntryMenu *self)
{
    if (self->isClosed)
        return;
    GalleryMenu_updateLayouts(self);
    GalleryMenu_drawLayouts(self);
    if (self->frames++ < 10)
        return;
    if (self->panel) {
        self->panel->update();
        GalleryPanel *panel = self->panel;
        if (!panel->isClosed)
            return;
        self->nextScene = panel->nextScene;
        self->chosen = panel->chosen;
        delete panel;
        self->panel = 0;
        self->isClosed = true;
        return;
    }
    if (self->isClosed)
        return;
    const GalleryEntry *entry = galleryEntries_find(&self->object);
    self->entries = entry;
    /* matching device: no break at the end; it keeps the three last calls apart. */
    switch (entry->kind) {
    case GALLERY_CARS: {
        CarPanel *panel = (CarPanel *)_Znwj(sizeof(CarPanel));
        CarPanel_construct(panel, self);
        GalleryMenu_setPanel(self, panel);
        break;
    }
    default: {
        PuzzlePanel *panel = (PuzzlePanel *)_Znwj(sizeof(PuzzlePanel));
        PuzzlePanel_construct(panel, entry->firstItem, entry->count, entry->textPrefix, entry->kind, self, entry->puzzle);
        GalleryMenu_setPanel(self, panel);
        break;
    }
    case GALLERY_SONGS: {
        SongPanel *panel = (SongPanel *)_Znwj(sizeof(SongPanel));
        SongPanel_construct(panel, self);
        GalleryMenu_setPanel(self, panel);
    }
    }
}

/* The table with the names is a file; the names have 32 characters. */
const simd::Octaword *EntryMenu_getMusicName(EntryMenu *self, s32 index)
{
    const simd::Octaword *names = self->musicNames;
    return names ? names + index : 0;
}

/* ---- GalleryMenu, the rest ------------------------------------------------------------------------------------------- */

/* Asks for the files of the scene that follows, so that they are there when the player takes an object. */
void GalleryMenu_requestFiles(GalleryMenu *self)
{
    FileManager *files = fileReader();
    FileReader_preload(files, "/etc/shop/ui_gallery.pck.sz");
    FileReader_preload(files, "/etc/shop/itemtbl.bin.sz");
    FileReader_preload(files, "/etc/shop/itemtext.bin.sz");
    FileReader_preload(files, "/etc/shop/gallery_text.bin.sz");
    if (self->layoutFile == GalleryMenu::UI_CHANGE_MAJIN)
        FileReader_preload(files, "/etc/shop/ui_change_majin.pck.sz");
    if (self->layoutFile != GalleryMenu::UI_CHANGE_CAR)
        return;
    FileReader_preload(files, "/etc/shop/ui_change_car.pck.sz");
}

/* Chooses the first object that is available. */
void GalleryMenu_chooseFirst(GalleryMenu *self)
{
    for (s32 i = 0; i < self->count; i++) {
        if (self->isAvailable[i]) {
            self->index = i;
            return;
        }
    }
}

/* ---- TutorialMenu, continued ----------------------------------------------------------------------------------------- */

void TutorialMenu_destruct(TutorialMenu *self)
{
    endMenuWithMessage(self, TutorialMenu_vtable, false);
}

void TutorialMenu_delete(TutorialMenu *self)
{
    endMenuWithMessage(self, TutorialMenu_vtable, true);
}

/* The first gadget that the player has is in front. */
void TutorialMenu_open(TutorialMenu *self)
{
    GalleryMenu_loadLayouts(self, GalleryMenu::UI_STATION_GALLERY);
    self->addCameras();
    self->gadgetStep = 0;
    self->gadget = -1;
    self->isGadgetRow = true;
    self->costume = -1;
    self->costumeStep = 0;
    TutorialMenu_findEntries(self);
    GalleryMenu_chooseFirst(self);
    StationCommentSlot_startIfNew(&self->message, "approach_tutorial");
}

/* Unlike the rooms it does not ask for a demo disc. */
void TutorialMenu_close(TutorialMenu *self)
{
    GalleryMenu_freeLayouts(self);
    self->removeCameras();
}

/* Only what the player has can be chosen. Both wheels begin at their first available entry. */
void TutorialMenu_findEntries(TutorialMenu *self)
{
    const PlayerStatus *status = &playerStatus;
    for (s32 i = 0; i < self->count; i++) {
        if (tutorialEntries[i].isCostume) {
            if (status->items.costumes[tutorialEntries[i].number] == ITEM_OWNED) {
                self->hasCostumes = true;
                if (self->costume < 0)
                    self->costume = i;
            } else {
                self->isAvailable[i] = false;
            }
        } else {
            if (status->items.gadgets[tutorialEntries[i].number] == ITEM_OWNED) {
                if (self->gadget < 0)
                    self->gadget = i;
            } else {
                self->isAvailable[i] = false;
            }
        }
    }
    if (self->costume < 0)
        self->costume = TutorialMenu::GADGETS_END;
    if (self->gadget < 0)
        self->gadget = 0;
    self->index = self->gadget;
    self->gadgetFrame = self->gadget * TutorialMenu::FRAMES + TutorialMenu::FIRST_FRAME;
    self->costumeFrame = self->costume * TutorialMenu::FRAMES + TutorialMenu::FIRST_FRAME -
                         TutorialMenu::GADGETS_END * TutorialMenu::FRAMES;
}

/* One camera, which looks at a wall of the room. It flies there in 0.3 seconds. */
void TutorialMenu_addCameras(TutorialMenu *self)
{
    simd::Octaword name;

    self->oldCamera = cameras_getCurrent()->name;
    ItemCamera *camera = (ItemCamera *)_Znwj(sizeof(ItemCamera));
    setName(&name, "tutorial_camera");
    Camera_construct_base(camera, name);
    setVtable(camera, ItemCamera_vtable);
    cameras_add(camera);
    camera->fixedPosition = vector(-8.8f, 21.4f, 29.0f, 0.0f);
    camera->fixedTarget = vector(-8.8f, 21.4f, 80.0f, 0.0f);
    camera->update();
    setName(&name, "tutorial_camera");
    cameras_changeByName(name, 0, 0.3f);
}

/* Goes back to the camera of before in one second. */
void TutorialMenu_removeCameras(TutorialMenu *self)
{
    simd::Octaword name;

    cameras_changeByName(self->oldCamera, 0, 1.0f);
    setName(&name, "tutorial_camera");
    Camera *camera = cameras_find(&name);
    if (camera)
        cameras_remove(camera);
}

/* LEFT and RIGHT turn the wheel in front to the next available entry, UP and DOWN change between the wheels if the player has a
 * costume. */
void TutorialMenu_choose(TutorialMenu *self)
{
    if (self->panel) {
        self->panel->update();
        if (self->panel->isClosed) {
            delete self->panel;
            self->panel = 0;
            AnimatedLayout *layout = LayoutSet_find(self->layouts, makeName("ui_gallery_window"));
            if (layout)
                AnimatedLayout_show(layout, true);
            layout = LayoutSet_find(self->layouts, self->help);
            if (layout)
                layout->time.target = 10.0f;
        }
        return;
    }
    if (self->isCancelled || self->isClosed) {
        self->isClosed = true;
        return;
    }

    MenuPad *pad = menuKeys;
    s32 input = MenuKeys_get(pad, 2);
    s32 step = 0;
    if (input == MENU_RIGHT || input == MENU_PAGE_RIGHT)
        step = 1;
    else if (input == MENU_LEFT || input == MENU_PAGE_LEFT)
        step = -1;
    if (self->isGadgetRow) {
        do {
            self->index += step;
            if (self->index < 0)
                self->index = TutorialMenu::GADGETS_END - 1;
            if (self->index >= TutorialMenu::GADGETS_END)
                self->index = 0;
        } while (!self->isAvailable[self->index]);
        self->gadget = self->index;
        if (step)
            self->gadgetStep = step;
    } else {
        do {
            self->index += step;
            if (self->index < TutorialMenu::GADGETS_END)
                self->index = TutorialMenu::ENTRIES - 1;
            if (self->index >= TutorialMenu::ENTRIES)
                self->index = TutorialMenu::GADGETS_END;
        } while (!self->isAvailable[self->index]);
        self->costume = self->index;
        if (step)
            self->costumeStep = step;
    }
    if (self->shownIndex != self->index) {
        if (self->shownIndex >= 0)
            sound_play(self->moveSound);
        self->shownIndex = self->index;
    }

    if (MenuKeys_get(pad, 0) == MENU_ACCEPT) {
        self->isAccepted = true;
        return;
    }
    if (MenuKeys_get(pad, 0) == MENU_CANCEL) {
        self->isCancelled = true;
        sound_play(self->cancelSound);
        LayoutSet_showAll(self->layouts, false);
        return;
    }
    if (MenuKeys_get(pad, 0) == MENU_UP || MenuKeys_get(pad, 0) == MENU_DOWN) {
        if (self->isGadgetRow) {
            if (self->hasCostumes) {
                self->isGadgetRow = false;
                self->index = self->costume;
            }
        } else {
            self->isGadgetRow = true;
            self->index = self->gadget;
        }
    }
}

/* The name of a part of a costume: its last character, '0', becomes another digit. */
static inline void writePartName(char *text, s32 entry, s32 digit)
{
    strcpy(text, tutorialEntries[entry].part);
    /* matching device: the length is the first operand of the sum. */
    char *end = (char *)(strlen(text) + (u32)text);
    end[-1] = '0' + digit;
}

/* Stops all animations of a wheel at a frame; TutorialMenu_update moves its parts itself. */
static inline void stopAt(AnimatedLayout *wheel, f32 frame)
{
    wheel->animatesTexture = false;
    wheel->time.value = wheel->time.target = frame;
    wheel->time.step = 1.0f;
    wheel->animatesPlace = false;
    wheel->animatesOpacity = false;
    wheel->animatesScale = false;
}

/* Shows the layouts in the first frame. Then it turns the wheels by one frame of their animation in each frame of the game and
 * hides what is behind. The wheel that is not chosen is nearly transparent. A question opens on the entry that the player takes. */
void TutorialMenu_update(TutorialMenu *self)
{
    char part[32];
    AnimatedLayout *layout;

    GalleryMenu_updateLayouts(self);
    if (StationCommentSlot_isRunning(&self->message)) {
        StationCommentSlot_update(&self->message);
        return;
    }

    if (!self->isReady) {
        layout = LayoutSet_find(self->layouts, self->gadgetBase);
        if (layout) {
            AnimatedLayout_show(layout, true);
            layout->animatesOpacity = false;
            playToEnd(layout);
            layout->opacity.target = 1.0f;
            layout->opacity.step = 0.1f;
            layout->hasOpacity = true;
            Layout_setPriority(layout->layout, 7);
        }
        layout = LayoutSet_find(self->layouts, self->arrow);
        if (layout) {
            AnimatedLayout_show(layout, true);
            playToEnd(layout);
            layout->time.wraps = true;
            layout->opacity.step = 0.1f;
            layout->opacity.target = 1.0f;
            layout->hasOpacity = true;
        }
        layout = LayoutSet_find(self->layouts, self->help);
        if (layout) {
            AnimatedLayout_show(layout, true);
            playToEnd(layout);
        }
        layout = LayoutSet_find(self->layouts, self->nameWindow);
        if (layout) {
            AnimatedLayout_show(layout, true);
            playToEnd(layout);
            layout->y.value = layout->y.target = -0.5f;
            layout->y.mode = Tween::SMOOTH;
            layout->y.rate = 0.3f;
            layout->x.rate = 0.3f;
            layout->x.mode = Tween::SMOOTH;
            layout->x.value = layout->x.target = 0.2f;
        }
        layout = LayoutSet_play(self->layouts, (const char *)&self->gadgetName);
        if (layout) {
            AnimatedLayout_show(layout, false);
            layout->x.target = layout->x.value = -0.148f;
        }
        layout = LayoutSet_play(self->layouts, (const char *)&self->costumeName);
        if (layout) {
            AnimatedLayout_show(layout, false);
            layout->x.target = layout->x.value = 0.023f;
            layout->y.mode = Tween::SMOOTH;
            layout->y.rate = 0.3f;
        }
        if (self->hasCostumes) {
            layout = LayoutSet_find(self->layouts, self->arrow2);
            if (layout) {
                AnimatedLayout_show(layout, true);
                playToEnd(layout);
                layout->time.wraps = true;
                layout->opacity.step = 0.1f;
                layout->opacity.target = 1.0f;
                layout->hasOpacity = true;
            }
            layout = LayoutSet_find(self->layouts, self->costumeBase);
            if (layout) {
                AnimatedLayout_show(layout, true);
                /* matching device: one variable for the truth value and the mode. */
                s32 smooth = Tween::SMOOTH;
                layout->hasOpacity = smooth;
                playToEnd(layout);
                layout->opacity.target = 0.5f;
                layout->opacity.step = 0.1f;
                layout->y.value = layout->y.target = 0.6f;
                layout->y.rate = 0.3f;
                layout->y.mode = smooth;
                Layout_setPriority(layout->layout, 7);
            }
            layout = LayoutSet_find(self->layouts, self->costumeWheel);
            if (layout) {
                AnimatedLayout_show(layout, true);
                /* matching device: one variable for the truth value and the mode. */
                s32 smooth = Tween::SMOOTH;
                layout->opacity.value = 0.2f;
                stopAt(layout, self->costumeFrame);
                layout->hasOpacity = smooth;
                layout->y.mode = smooth;
                layout->opacity.step = 0.05f;
                layout->y.rate = 0.3f;
                layout->y.value = layout->y.target = 0.6f;
                layout->opacity.target = 1.0f;
                Layout_visitPictures(layout->layout);
                for (s32 i = TutorialMenu::GADGETS_END; i < TutorialMenu::ENTRIES; ++i) {
                    if (!self->isAvailable[i]) {
                        AnimatedLayout_setPartFrame(layout, tutorialEntries[i].part, 1.0f);
                        for (s32 n = 1; n < 3; ++n) {
                            writePartName(part, i, n);
                            AnimatedLayout_showPart(layout, part, false);
                        }
                    }
                }
            }
        }
        layout = LayoutSet_find(self->layouts, self->gadgetWheel);
        if (layout) {
            AnimatedLayout_show(layout, true);
            stopAt(layout, self->gadgetFrame);
            layout->hasOpacity = true;
            layout->opacity.step = 0.05f;
            layout->opacity.target = 1.0f;
            layout->opacity.value = 0.0f;
            for (s32 i = 0; i < TutorialMenu::GADGETS_END; ++i) {
                if (!self->isAvailable[i])
                    AnimatedLayout_setPartFrame(layout, tutorialEntries[i].part, 1.0f);
            }
        }
        self->isReady = true;
    }

    self->choose();
    if ((self->gadgetFrame - TutorialMenu::FIRST_FRAME) % TutorialMenu::GADGET_CIRCLE != self->gadget * TutorialMenu::FRAMES) {
        self->gadgetFrame += self->gadgetStep;
        if (self->gadgetFrame < TutorialMenu::FIRST_FRAME)
            self->gadgetFrame += TutorialMenu::GADGET_CIRCLE;
        else if (self->gadgetFrame >= TutorialMenu::FIRST_FRAME + TutorialMenu::GADGET_CIRCLE)
            self->gadgetFrame = TutorialMenu::FIRST_FRAME;
    }
    if ((self->costumeFrame - TutorialMenu::FIRST_FRAME) % TutorialMenu::COSTUME_CIRCLE !=
        self->costume * TutorialMenu::FRAMES - TutorialMenu::GADGETS_END * TutorialMenu::FRAMES) {
        self->costumeFrame += self->costumeStep;
        if (self->costumeFrame < TutorialMenu::FIRST_FRAME)
            self->costumeFrame += TutorialMenu::COSTUME_CIRCLE;
        else if (self->costumeFrame >= TutorialMenu::FIRST_FRAME + TutorialMenu::COSTUME_CIRCLE)
            self->costumeFrame = TutorialMenu::FIRST_FRAME;
    }

    if (!self->panel) {
        if (self->isGadgetRow) {
            layout = LayoutSet_find(self->layouts, self->nameWindow);
            if (layout) {
                layout->y.target = -0.6f;
                layout->x.target = 0.35f;
            }
            layout = LayoutSet_find(self->layouts, self->gadgetBase);
            if (layout)
                layout->opacity.target = 1.0f;
            layout = LayoutSet_find(self->layouts, self->arrow);
            if (layout) {
                layout->y.target = 0.0f;
                layout->y.step = 0.05f;
                layout->opacity.target = 1.0f;
            }
            layout = LayoutSet_find(self->layouts, self->gadgetWheel);
            if (layout)
                layout->opacity.target = 1.0f;
            if (self->hasCostumes) {
                layout = LayoutSet_find(self->layouts, self->costumeBase);
                if (layout) {
                    layout->opacity.target = 0.5f;
                    layout->y.target = 0.6f;
                }
                layout = LayoutSet_find(self->layouts, self->costumeWheel);
                if (layout) {
                    layout->opacity.target = 0.2f;
                    layout->y.target = 0.6f;
                }
                layout = LayoutSet_find(self->layouts, self->arrow2);
                if (layout)
                    layout->opacity.target = 1.0f;
            }
            layout = LayoutSet_find(self->layouts, self->gadgetName);
            if (layout) {
                AnimatedLayout_show(layout, true);
                layout->time.target = layout->time.value = self->gadget;
            }
            layout = LayoutSet_find(self->layouts, self->costumeName);
            if (layout) {
                AnimatedLayout_show(layout, false);
                layout->y.target = 0.0f;
            }
        } else {
            layout = LayoutSet_find(self->layouts, self->arrow);
            if (layout) {
                layout->y.target = 0.6f;
                layout->y.step = 0.05f;
                layout->opacity.target = 1.0f;
            }
            layout = LayoutSet_find(self->layouts, self->nameWindow);
            if (layout) {
                layout->y.target = -0.36f;
                layout->x.target = 0.05f;
            }
            layout = LayoutSet_find(self->layouts, self->gadgetBase);
            if (layout)
                layout->opacity.target = 0.5f;
            layout = LayoutSet_find(self->layouts, self->costumeBase);
            if (layout) {
                layout->opacity.target = 1.0f;
                layout->y.target = 0.6f;
            }
            layout = LayoutSet_find(self->layouts, self->gadgetWheel);
            if (layout)
                layout->opacity.target = 0.2f;
            layout = LayoutSet_find(self->layouts, self->costumeWheel);
            if (layout) {
                layout->opacity.target = 1.0f;
                layout->y.target = 0.6f;
            }
            layout = LayoutSet_find(self->layouts, self->arrow2);
            if (layout)
                layout->opacity.target = 1.0f;
            layout = LayoutSet_find(self->layouts, self->gadgetName);
            if (layout)
                AnimatedLayout_show(layout, false);
            layout = LayoutSet_find(self->layouts, self->costumeName);
            if (layout) {
                AnimatedLayout_show(layout, true);
                layout->y.target = 0.0f;
                layout->time.target = layout->time.value = self->costume - TutorialMenu::GADGETS_END;
            }
        }
    }

    /* A part is seen for 40 frames: 20 before and 20 after it is in front. */
    layout = LayoutSet_find(self->layouts, self->gadgetWheel);
    if (layout) {
        for (s32 i = 0; i < TutorialMenu::GADGETS_END; ++i) {
            s32 id = Layout_findPicture(layout->layout, tutorialEntries[i].part);
            s32 frame = self->gadgetFrame;
            if (i < 3) {
                if (frame >= 80)
                    frame -= TutorialMenu::GADGET_CIRCLE;
            } else if (i >= 6) {
                if (frame < 36)
                    frame += TutorialMenu::GADGET_CIRCLE;
            }
            bool isVisible = frame <= i * 10 + 45 && frame >= i * 10 + 5;
            Layout_setPicturePlaceFrame(layout->layout, id, frame);
            Layout_setPictureScaleFrame(layout->layout, id, frame, 1.0f, 1.0f);
            if (!isVisible)
                Layout_clearPictureFlags(layout->layout, id, SPRITE_ALWAYS);
            else
                Layout_setPictureFlags(layout->layout, id, SPRITE_ALWAYS);
        }
    }
    if (self->hasCostumes) {
        AnimatedLayout *wheel = LayoutSet_find(self->layouts, self->costumeWheel);
        if (wheel) {
            for (s32 i = TutorialMenu::GADGETS_END; i < TutorialMenu::ENTRIES; ++i) {
                s32 frame = self->costumeFrame;
                if (i < 11 && self->costumeFrame >= 70)
                    frame = self->costumeFrame - TutorialMenu::COSTUME_CIRCLE;
                if (i >= 13 && self->costumeFrame < 36)
                    frame = self->costumeFrame + TutorialMenu::COSTUME_CIRCLE;
                bool isVisible = frame <= i * 10 - 35 && frame >= i * 10 - 75;
                /* A costume has up to three parts; without the costume only the first one is seen, its outline (probably). */
                for (s32 n = 0; n < 3; ++n) {
                    writePartName(part, i, n);
                    s32 id = Layout_findPicture(wheel->layout, part);
                    if (id < 0)
                        break;
                    Layout_setPicturePlaceFrame(wheel->layout, id, frame);
                    Layout_setPictureScaleFrame(wheel->layout, id, frame, 1.0f, 1.0f);
                    if (!isVisible || (n > 0 && !self->isAvailable[i]))
                        Layout_clearPictureFlags(wheel->layout, id, SPRITE_ALWAYS);
                    else
                        Layout_setPictureFlags(wheel->layout, id, SPRITE_ALWAYS);
                }
            }
        }
    }

    if (self->isAccepted) {
        QuestionPanel *question = (QuestionPanel *)_Znwj(sizeof(QuestionPanel));
        QuestionPanel_construct(question, QuestionPanel::TUTORIAL, self->index, self);
        GalleryMenu_setPanel(self, question);
        layout = LayoutSet_find(self->layouts, self->arrow);
        if (layout)
            layout->opacity.target = 0.0f;
        layout = LayoutSet_find(self->layouts, self->arrow2);
        if (layout)
            layout->opacity.target = 0.0f;
        layout = LayoutSet_find(self->layouts, self->help);
        if (layout)
            layout->time.target = 0.0f;
        if (self->isGadgetRow) {
            layout = LayoutSet_find(self->layouts, self->costumeBase);
            if (layout)
                layout->opacity.target = 0.0f;
            layout = LayoutSet_find(self->layouts, self->costumeWheel);
            if (layout)
                layout->opacity.target = 0.0f;
        } else {
            layout = LayoutSet_find(self->layouts, self->gadgetBase);
            if (layout)
                layout->opacity.target = 0.0f;
            layout = LayoutSet_find(self->layouts, self->gadgetWheel);
            if (layout)
                layout->opacity.target = 0.0f;
            layout = LayoutSet_find(self->layouts, self->nameWindow);
            if (layout) {
                layout->y.target = -0.60999995f;
                layout->x.target = 0.05f;
            }
            layout = LayoutSet_find(self->layouts, self->costumeBase);
            if (layout)
                layout->y.target = 0.35f;
            layout = LayoutSet_find(self->layouts, self->costumeWheel);
            if (layout)
                layout->y.target = 0.35f;
            layout = LayoutSet_find(self->layouts, self->costumeName);
            if (layout)
                layout->y.target = -0.25f;
        }
        self->isAccepted = false;
    }
    GalleryMenu_drawLayouts(self);
}

}
