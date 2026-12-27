/*
 * The letters that are kept ready for drawing.
 *
 * All letters are drawn from one texture, "fontcache", with 16 x 16 places. When a letter is drawn that has no place, a free
 * one is taken, the page of the font that has the letter is unpacked, and its 32 x 32 pixels are copied. A place whose letter
 * has not been drawn for ten frames becomes free.
 *
 * The second part says in which character set a letter is (characterSets_find), by which font_loader chooses the font.
 */
#include "game/text/font_cache.h"
#include "game/text/library.h"
#include "m2c_ee_packed.h"

extern "C" {
extern CharacterSets *characterSets;
extern s32 language_current;                          /* the language */
extern u8 preference_hide_cockpit;                           /* not 0: no letters are drawn */
extern const s32 pictureHeight;                    /* the height of the screen */
extern u8 fontPageBuffer[];                         /* the unpacked page, one bit for each pixel */
extern void *letterEffects;                        /* the ways of drawing a letter */
extern s32 D_0063F8DC;                          /* the present texture, as a number of the display */
struct Display { u8 unknown_00[0x38]; void *packets; };
extern Display *renderContexts;

/* the textures */
void *getTexDb();                                  /* the list of textures */
u8 *TexDb_getPixels(void *textures, s32 texture);         /* the pixels */
s32 *TexDb_getColors(void *textures, s32 texture);        /* the palette */
s32 TexDb_findText(void *textures, const char *name);    /* the number of a texture, by its name */
void TexDb_removeAt(void *textures, s32 texture, s32);   /* gives it back */

PackedPage *Font_getPage(PackedPage *out, Font *font, u32 page);
s32 gzinf_getUnpackedSize(s32 *data);                           /* the size after unpacking */
void gzinf_unpack(s32 *data, s32 size, u8 *out, s32 outSize); /* unpacks (zlib) */
void fontFiles_getLetterOffsets(s32 code, s32 *left, s32 *top, s32 *right, s32 *bottom); /* corrections of the boxes, from the font_files */

void _ZSt20__throw_out_of_rangePKc(const char *) throw();
}

/* The list of the library, whose nodes are freed by a function of this file. */
extern "C" void CachedLetterList_freeNode(void *node, s32 count) throw();
extern "C" void CachedLetterList_clear(CachedLetterList *self);

struct CachedLetterList {
    typedef ListNode<CachedLetter *> Node;
    struct iterator : ListIterator<CachedLetter *> {
        iterator() {}
        iterator(Node *node) : ListIterator<CachedLetter *>(node) {}
        iterator(const iterator &other) : ListIterator<CachedLetter *>(other) {}
        iterator &operator++() { node = node->next; return *this; }
        iterator operator++(int) { iterator before = *this; node = node->next; return before; }
    };

    Node *head;

    CachedLetterList(const Allocator & = Allocator())
    {
        head = newHead();
        head->next = head;
        head->previous = head;
    }
    ~CachedLetterList()
    {
        CachedLetterList_clear(this);
        CachedLetterList_freeNode(head, 1);
    }
    static void *operator new(u32 size) { return _Znwj(size); }
    static Node *newHead()
    {
        void *memory = malloc(sizeof(Node));
        if (0 == memory)
            memory = malloc_alloc_oom_malloc(sizeof(Node));
        return (Node *)memory;
    }
    iterator begin() { return (Node *)head->next; }
    iterator end() { return head; }
    static Node *newNode(CachedLetter *const &letter)
    {
        Node *node = (Node *)malloc_alloc_allocate(sizeof(Node));
        makeCopy(&node->value, letter);
        return node;
    }
    iterator insert(iterator place, CachedLetter *const &letter)
    {
        Node *node = newNode(letter);
        node->next = place.node;
        node->previous = place.node->previous;
        place.node->previous->next = node;
        place.node->previous = node;
        return node;
    }
    void push(CachedLetter *const &letter) { insert(end(), letter); }
    iterator erase(iterator place)
    {
        ListLink *next = place.node->next;
        ListLink *previous = place.node->previous;
        Node *node = (Node *)place.node;
        previous->next = next;
        next->previous = previous;
        CachedLetterList_freeNode(node, 1);
        return iterator((Node *)next);
    }
    void remove(CachedLetter *letter)
    {
        for (iterator i = begin(); i != end(); ++i) {
            if (*i == letter) {
                erase(i);
                break;
            }
        }
    }
};

/* The iterator of a vector of the library. */
template <class T>
struct Place {
    T *item;

    Place() : item(0) {}
    explicit Place(T *const &item) : item(item) {}
    T *const &base() const { return item; }
    T &operator*() const { return *item; }
    Place &operator++() { ++item; return *this; }
};
template <class T> inline s32 operator-(const Place<T> &a, const Place<T> &b) { return a.base() - b.base(); }
template <class T> inline bool operator==(const Place<T> &a, const Place<T> &b) { return a.base() == b.base(); }
template <class T> inline bool operator!=(const Place<T> &a, const Place<T> &b) { return a.base() != b.base(); }

/* The same, compared by value. */
struct ListsPlace {
    CachedLetterList **item;

    CachedLetterList *&operator*() const { return *item; }
    ListsPlace &operator++() { ++item; return *this; }
};
inline bool operator!=(const ListsPlace &a, const ListsPlace &b) { return a.item != b.item; }
struct DeleteAll { void operator()(CachedLetterList *list) const { delete list; } };

extern "C" {
void CachedLetterLists_insert(CachedLetterLists *self, Place<CachedLetterList *> place, CachedLetterList *const &list) throw();
DeleteAll CachedLetterLists_deleteAll(ListsPlace first, ListsPlace last, DeleteAll action) throw();
void CachedLetterLists_free(CachedLetterList **first, s32 count) throw();
void CachedLetterLists_push(CachedLetterLists *self, CachedLetterList *const &list);
void MissingLetters_insert(MissingLetters *self, u16 *place, const u16 &letter);
Place<u16> MissingLetters_find(Place<u16> first, Place<u16> last, const u16 &letter, s32 category);
void CharacterSets_construct(CharacterSets *self);

/* The corners of a letter in a texture, in 1/16 pixels. */
struct TextureBox { s32 left, top, right, bottom; };

/* the functions of this file that nobody else uses */
void CachedLetter_reset(CachedLetter *self, s32 column, s32 row);
void CachedLetter_getTextureBox(CachedLetter *self, TextureBox *box, s32 code);
void FontCacheState_clearPlace(FontCacheState *self, s32 column, s32 row);
CachedLetter *FontCacheState_addLetter(FontCacheState *self, LetterSprite *sprite, s32 page);
void FontCacheState_doNothingAfterFrame(FontCacheState *self);
void fontCache_onLetterCopied(u8 *pixels, s32 x, s32 y, s32 width, s32 height);
}

/* The list to which a letter belongs. */
static inline CachedLetterList *&listOf(FontCacheState *self, u32 number)
{
    if (number >= (u32)(self->lists.last - self->lists.first))
        _ZSt20__throw_out_of_rangePKc("vector");
    return self->lists.first[number];
}

/* A place of the cache by its row and its column.
 * matching device: the address is made in two steps, from the beginning of the object. */
struct FromBeginning { s32 unused[2]; CachedLetter letter; };
static inline FromBeginning *placeAt(FontCacheState *self, s32 row, s32 column)
{
    CachedLetter *line = (CachedLetter *)((u8 *)self + row * (s32)sizeof(self->letters[0]));
    return (FromBeginning *)(line + column);
}

extern "C" {

/* --- The cache ------------------------------------------------------------------------------------------------------------ */

/* matching device: a type of its own, so that it does not share its place on the stack with the allocator of the lists. */
struct ListsAllocator { ListsAllocator() throw() {} } __attribute__((aligned(16)));
static inline void beginLists(FontCacheState *self, const ListsAllocator & = ListsAllocator())
{
    self->lists.first = 0;
    self->lists.last = 0;
    self->lists.limit = 0;
}

static inline void pushList(CachedLetterLists *self, CachedLetterList *const &list)
{
    CachedLetterList **end = self->last;
    if (end != self->limit) {
        new (end) CachedLetterList *(list);
        self->last = end + 1;
    } else {
        CachedLetterLists_insert(self, Place<CachedLetterList *>(end), list);
    }
}

/* The constructor, twice: an empty cache with its 100 lists. In the first copy the compiler put more code in line. The places
 * themselves are set up by FontCache_onInit. */
void FontCacheState_construct_base(FontCacheState *self)
{
    self->unpackedFont = 0;
    self->unpackedPage = 0;
    beginLists(self);
    self->frame = 0;
    self->nextRow = 0;
    self->nextColumn = 0;
    for (s32 i = 99; i >= 0; i--)
        pushList(&self->lists, new CachedLetterList);
}

void FontCacheState_construct(FontCacheState *self)
{
    self->unpackedFont = 0;
    self->unpackedPage = 0;
    beginLists(self);
    self->frame = 0;
    self->nextRow = 0;
    self->nextColumn = 0;
    for (s32 i = 99; i >= 0; i--) {
        List<CachedLetter *> *list = new List<CachedLetter *>;
        CachedLetterLists_push(&self->lists, (CachedLetterList *const &)list);
    }
}

/* Frees the places whose letters have not been drawn for more than ten frames, and counts the frame. */
void FontCacheState_freeUnused(FontCacheState *self)
{
    for (s32 row = 0; row < 16; row++) {
        for (s32 column = 0; column < 16; column++) {
            FromBeginning *place = placeAt(self, row, column);
            CachedLetter *letter = &place->letter;
            if (place->letter.isUsed && self->frame - place->letter.lastFrame > 10) {
                listOf(self, (u16)(place->letter.code % 100))->remove(letter);
                CachedLetter_reset(letter, column, row);
                FontCacheState_clearPlace(self, column, row);
            }
        }
    }
    self->frame++;
}

/* The destructor, twice: deletes the lists. */
struct ListsMemory : FontCacheState {
    void release(CachedLetterList **first, u32 count) { CachedLetterLists_free(first, count); }
    ~ListsMemory() { release(lists.first, lists.limit - lists.first); }
};
struct EndedState : ListsMemory {
    ~EndedState()
    {
        ListsPlace first = {lists.first}, last = {lists.last};
        CachedLetterLists_deleteAll(first, last, DeleteAll());
    }
};

void FontCacheState_destruct_base(FontCacheState *self)
{
    ((EndedState *)self)->~EndedState();
}

void FontCacheState_destruct(FontCacheState *self)
{
    ((EndedState *)self)->~EndedState();
}

/* Empty: probably showed the cache for tests. */
void FontCacheState_doNothingAfterFrame(FontCacheState *self)
{
    u8 unused[0x30];
}

/* Goes on to the next place. The later versions do not use the last row of the texture. */
void FontCacheState_nextPlace(FontCacheState *self)
{
    if (++self->nextColumn >= 16) {
        self->nextColumn = 0;
#ifdef VERSION_SCPS_15096
        if (++self->nextRow >= 16)
#else
        if (++self->nextRow >= 15)
#endif
            self->nextRow = 0;
    }
}

/* Takes the next free place. There is no way out if all are used. */
CachedLetter *FontCacheState_takePlace(FontCacheState *self)
{
    FromBeginning *place;
    CachedLetter *letter;
    for (;;) {
        place = placeAt(self, self->nextRow, self->nextColumn);
        letter = &place->letter;
        if (!place->letter.isUsed)
            break;
        FontCacheState_nextPlace(self);
    }
    place->letter.isUsed = 1;
    FontCacheState_nextPlace(self);
    return letter;
}

u8 *FontCacheState_getUnpackedPage(FontCacheState *self)
{
    return fontPageBuffer;
}

/* Makes a place of the texture transparent. */
void FontCacheState_clearPlace(FontCacheState *self, s32 column, s32 row)
{
    u8 *pixels = TexDb_getPixels(getTexDb(), self->texture);
    s32 y = row * 32;
    s32 left = column * 32;
    for (s32 top = y; y < top + 32; y++)
        for (s32 x = left; x < left + 32; x++)
            (pixels + x)[y * 512] = 0;
}

/* Empty: probably told the display which part of the texture had changed. */
void fontCache_onLetterCopied(u8 *pixels, s32 x, s32 y, s32 width, s32 height)
{
}

static inline bool isSet(u16 *bits, s32 i) { u16 *word = bits + (i >> 4); return ((u32)*word >> (i & 15)) & 1; }

/* Gives a letter a place and copies it there from its page of the font. A set bit is the background; the letter gets the
 * color 7, the strongest of the palette. "cell" of the sprite is the number of the letter in the page. */
CachedLetter *FontCacheState_addLetter(FontCacheState *self, LetterSprite *sprite, s32 page)
{
    /* matching device: a reference keeps the pointer on the stack, where the list takes its address. */
    CachedLetter *const &letter = FontCacheState_takePlace(self);
    u8 *pixels = TexDb_getPixels(getTexDb(), self->texture);
    u32 number = (u32)sprite->code % 100;
    letter->code = sprite->code;
    letter->font = (Font *)sprite->font;
    listOf(self, number)->push(letter);
    FontCache_unpackPage(textSystem_getFontCache(), (Font *)sprite->font, page);

    u16 *bits = (u16 *)FontCacheState_getUnpackedPage(self);
    Font *font = (Font *)sprite->font;
    s32 fromX = (sprite->cell % font->columns) * font->header->letterWidth;
    s32 fromY = (sprite->cell / font->columns) * font->header->letterHeight;
    s32 row = letter->row << 5;
    s32 left = letter->column << 5;
    s32 top = row;
    FontCacheState_clearPlace(self, letter->column, letter->row);

    s32 y;
    for (y = fromY; y < fromY + font->header->letterHeight; y++, row++) {
        FontHeader *header;
        s32 column = left;
        for (s32 x = fromX; x < fromX + (header = font->header)->letterWidth; x++, column++) {
            s32 at = column + (row << 9);
            if (isSet(bits, header->pageWidth * y + x))
                pixels[at] = 0;
            else
                pixels[at] = 7;
        }
    }
    /* The first loop has already reached this limit, so nothing happens here. */
    for (; y < fromY + font->header->letterHeight; y++) {
        s32 column = left;
        for (s32 x = fromX; x < fromX + font->header->letterWidth; x++, column++)
            pixels[column + (row << 9)] = 0;
    }
    fontCache_onLetterCopied(pixels, left, top, font->header->letterWidth, font->header->letterHeight);
    return letter;
}

/* The place of a letter, which is made if there is none. The later versions look at the code only: a letter is always taken
 * from the same font there. */
CachedLetter *FontCacheState_getLetter(FontCacheState *self, LetterSprite *sprite, s32 page)
{
    u32 code = sprite->code;
    CachedLetterList *list = listOf(self, code % 100);
    for (CachedLetterList::iterator i = list->begin(); i != list->end(); i++) {
        CachedLetter *letter = *i;
#ifdef VERSION_SCPS_15096
        if (letter->code == code && ((Font *)sprite->font)->number == letter->font->number) {
#else
        if (letter->code == code) {
#endif
            letter->lastFrame = self->frame;
            return letter;
        }
    }
    CachedLetter *letter = FontCacheState_addLetter(self, sprite, page);
    letter->lastFrame = self->frame;
    return letter;
}

/* Makes a place free. */
void CachedLetter_reset(CachedLetter *self, s32 column, s32 row)
{
    self->column = column;
    self->lastFrame = 0;
    self->isUsed = 0;
    self->code = 0;
    self->font = 0;
    self->row = row;
}

/* Corrects the box of single letters: that of the question mark of full width is 4 pixels less high. */
void letter_getOwnOffsets(s32 code, s32 *left, s32 *top, s32 *width, s32 *height)
{
    if (code == 0xFF1F)
        *height = -4;
}

/* The corners of a letter in the texture, in 1/16 pixels: left, top, right, bottom. Half a pixel is left out on each side, and
 * the font_files can correct the box. */
static inline void getOffsets(s32 code, s32 *left, s32 *top, s32 *right, s32 *bottom)
{
    *left = 0;
    *top = 0;
    *right = 0;
    *bottom = 0;
    fontFiles_getLetterOffsets(code, left, top, right, bottom);
}

void CachedLetter_getTextureBox(CachedLetter *self, TextureBox *box, s32 code)
{
    s32 own[4];
    s32 left, top, right, bottom;
    own[0] = 0;
    own[1] = 0;
    own[2] = 0;
    own[3] = 0;
    letter_getOwnOffsets(code, &own[0], &own[1], &own[2], &own[3]);
    FontHeader *header = self->font->header;
    s32 x = (self->column << 5) + own[0];
    s32 y = (self->row << 5) + own[1];
    s32 width = header->letterWidth + own[2];
    s32 height = header->letterHeight + own[3];
    box->left = (x << 4) + 8;
    box->top = (y << 4) + 8;
    box->right = ((x + width) << 4) - 8;
#ifdef VERSION_SCPS_15096
    box->bottom = ((y + height) << 4) + 8;
#else
    box->bottom = ((y + height) << 4) - 0x18;
#endif
    getOffsets(code, &left, &top, &right, &bottom);
    box->left += left;
    box->top += top;
#ifdef VERSION_SCPS_15096
    box->right += right;
    box->bottom += bottom;
#else
    box->right += right - 0x20;
    box->bottom += bottom + 0x10;
#endif
}

/* The same for the picture of a button, which has a texture of its own. */
void buttonPicture_getTextureBox(CachedLetter *unused, TextureBox *box)
{
    box->left = 8;
    box->top = 8;
    box->right = 0x148;
#ifdef VERSION_SCPS_15096
    box->bottom = 0x138;
#else
    box->bottom = 0x148;
#endif
}

void FontCache_construct_base(FontCache *self)
{
    FontCacheState *state = (FontCacheState *)_Znwj(sizeof(FontCacheState));
    FontCacheState_construct(state);
    self->state = state;
}

void FontCache_construct(FontCache *self)
{
    FontCacheState *state = (FontCacheState *)_Znwj(sizeof(FontCacheState));
    FontCacheState_construct(state);
    self->state = state;
}

void FontCache_destruct_base(FontCache *self)
{
    FontCacheState *state = self->state;
    if (state) {
        FontCacheState_destruct(state);
        _ZdlPv(state);
    }
}

void FontCache_destruct(FontCache *self)
{
    FontCacheState *state = self->state;
    if (state) {
        FontCacheState_destruct(state);
        _ZdlPv(state);
    }
}

u8 FontCache_setAfterFrameSwitch(FontCache *self, s32 on)
{
    FontCacheState *state = self->state;
    u8 before = state->unknown_04;
    state->unknown_04 = on;
    return before;
}

/* Eight colors of the palette: white, from transparent (0) to the alpha 0xE0 (7). */
void fontPalette_makeSteps(s32 *palette, s32 group)
{
    s32 i = (group * 8) & 0xFF;
    s32 first = i;
    s32 step = 0;
    do {
        palette[i] = (step << 29) + 0xFFFFFF;
        i = (i + 1) & 0xFF;
        step = (step + 1) & 0xFF;
    } while (i < first + 8);
}

/* The palette of the cache: 16 colors for letters, all others blue. */
void fontPalette_make(s32 *palette)
{
    s32 *color = palette;
    s32 i;
    for (i = 255; i >= 0; --i)
        *color++ = 0xFFFF0000;
    for (i = 0; i < 2; ++i)
        fontPalette_makeSteps(palette, i);
}

void FontCache_findTexture(FontCache *self)
{
    FontCacheState *state = self->state;
    state->texture = TexDb_findText(getTexDb(), "fontcache");
    fontPalette_make(TexDb_getColors(getTexDb(), self->state->texture));
}

/* When the text system starts. */
void FontCache_onInit(FontCache *self)
{
    for (s32 row = 0; row < 16; row++)
        for (s32 column = 0; column < 16; column++)
            CachedLetter_reset(&placeAt(self->state, row, column)->letter, column, row);
    FontCache_setAfterFrameSwitch(self, 0);
    FontCache_findTexture(self);
    FontCache_setAfterFrameSwitch(textSystem_getFontCache(), 1);
}

/* When the text system ends. */
void FontCache_onExit(FontCache *self)
{
    TexDb_removeAt(getTexDb(), self->state->texture, 0);
}

void FontCache_beforeFrame(FontCache *self)
{
}

/* After all letters of a frame have been drawn. */
void FontCache_afterFrame(FontCache *self)
{
    FontCacheState *state = self->state;
    if (state->unknown_04)
        FontCacheState_doNothingAfterFrame(state);
    FontCacheState_freeUnused(self->state);
}

void FontCache_onTestButton(FontCache *self)
{
}

/* Unpacks a page of a font, unless it is the last one that was unpacked. */
void FontCache_unpackPage(FontCache *self, Font *font, u32 page)
{
    s32 isOther = 0;
    FontCacheState *state = self->state;
    if (font != state->unpackedFont || state->unpackedPage != page)
        isOther = 1;
    if (isOther == 1) {
        PackedPage packed;
        Font_getPage(&packed, font, page);
        gzinf_unpack(packed.data, packed.size, fontPageBuffer, gzinf_getUnpackedSize(packed.data));
        self->state->unpackedFont = font;
        self->state->unpackedPage = page;
    }
}

}

/* --- Drawing -------------------------------------------------------------------------------------------------------------- */

/* One of the layers in which a letter is drawn, such as its shadow. */
struct LetterLayer {
    u64 color;                  /* 0x00 */
    u8 hasColor;                /* 0x08: the layer has this color in place of that of the letter */
    u64 blending;               /* 0x10: for the register ALPHA of the GS */
    f32 x, y;                   /* 0x18: how far it is moved, in pixels */
};

struct TextureNumber { s32 number; s32 unused[2]; };
struct TextureRequest { s32 unknown_00; TextureNumber *texture; s32 count; s32 unknown_0C[5]; };

extern "C" {

void *buttonPicture_get();                                  /* the handler of the tags for pictures of buttons */
s32 ButtonPicture_getTexture(void *handler, s32 code);             /* the texture of such a picture */
void letterEffects_create();                                   /* makes letterEffects */
LetterLayer *LetterEffects_get(void *effects, s32 effect, s32 *count);      /* the layers of an effect */
u64 LetterCopy_getColor(LetterLayer *layer, u64 color);       /* the color of a layer */

/* packets for the GS */
void GsState_construct(TextureRequest *);
s32 RenderContext_getState(void *packets, TextureRequest *);
void RenderContext_useState(void *packets, s32 texture);
void *RenderContext_beginPacket(void *packets, f32 z);              /* begins */
void RenderContext_endPacket(void *packets, void *end);           /* ends */
void *dmaPacket_addGsRegister(void *packet, u64 name, u64 value); /* sets a register */
void *dmaPacket_addTextureSettings(void *packet, s32 texture);
s32 GsStateEntry_useTexture(s32 texture, s32);
u64 gs_packRgbaq(s32 red, s32 green, s32 blue, s32 alpha, f32 q);      /* packs a color */
u64 gs_packXyz(s32 x, s32 y, s32 z);                 /* packs a place */
u64 gs_packUv(s32 u, s32 v);                        /* packs a place in the texture */
void *dmaPacket_addUvSprite(void *packet, u64 from, u64 to, u64 textureFrom, u64 textureTo, u64 color); /* a sprite */

/* The registers of the GS. */
enum { GS_CLAMP = 0x08, GS_ALPHA = 0x42, GS_TEST = 0x47 };

static inline u8 isPicture(void *handler, u16 code) { return (u32)(code - 0xFFEB) < 4; }

static inline LetterLayer *layersOf(void *effects, s32 effect, s32 *count) { return LetterEffects_get(effects, effect, count); }

/* Draws a letter, or the picture of a button, in all layers of its effect. The letter grows around its middle. */
void FontCache_drawLetter(FontCache *self, LetterSprite *sprite, s32 page)
{
    TextureBox box;
    TextureNumber number;
    TextureRequest request;
    s32 layers;
    s32 texture;
    /* What is outside of the screen is left out. The Japanese version allows more room above and below. */
#ifdef VERSION_SCPS_15096
    if (preference_hide_cockpit)
        return;
    if (sprite->y > 490.0f)
        return;
    if (sprite->y < -64.0f)
        return;
    f32 left = sprite->x;
#else
    f32 left = sprite->x;
    if (preference_hide_cockpit)
        return;
    if (sprite->y > 480.0f)
        return;
    if (sprite->y < -32.0f)
        return;
#endif
    if (left >= 513.0f)
        return;
    if (left < -64.0f)
        return;
    s32 isButton = 0;
    CachedLetter *letter = FontCacheState_getLetter(self->state, sprite, page);
    if (isPicture(buttonPicture_get(), sprite->code)) {
        isButton = 1;
        texture = ButtonPicture_getTexture(buttonPicture_get(), sprite->code);
        buttonPicture_getTextureBox(letter, &box);
    } else {
        texture = self->state->texture;
        CachedLetter_getTextureBox(letter, &box, sprite->code);
    }
    number.number = texture;
    void *packets = renderContexts->packets;
    GsState_construct(&request);
    request.texture = &number;
    request.count = 1;
    D_0063F8DC = RenderContext_getState(packets, &request);
    RenderContext_useState(packets, D_0063F8DC);
    layers = 0;
#ifndef VERSION_SCPS_15096
    if (letterEffects == 0)
        letterEffects_create();
#endif
    LetterLayer *layer;
    if (sprite->mode == 3)
        layer = layersOf(letterEffects, 3, &layers);
    else
        layer = layersOf(letterEffects, sprite->effect, &layers);
    void *packet = RenderContext_beginPacket(packets, 0.0f);
#ifndef VERSION_SCPS_15096
    /* The later versions set the test only once, and draw the picture of a button once and without the color of the text. */
    packet = dmaPacket_addGsRegister(packet, GS_TEST, 0x3000D);
    if (isButton)
        layers = 1;
#endif
    for (s32 i = 0; i < layers; i++) {
        u64 blending;
        u64 color = sprite->color;
        u64 alpha = color & 0xFF000000;
        if (sprite->mode == 3) {
            blending = layer->blending;
        } else {
            blending = layer->blending;
            color = LetterCopy_getColor(layer, color);
        }
        color &= ~(u64)0xFF000000;
        color |= alpha;
#ifdef VERSION_SCPS_15096
        packet = dmaPacket_addGsRegister(packet, GS_TEST, 0x3000D);
        if (isButton)
            packet = dmaPacket_addGsRegister(packet, GS_ALPHA, 0x44);
        else
            packet = dmaPacket_addGsRegister(packet, GS_ALPHA, blending);
#else
        if (isButton) {
            packet = dmaPacket_addGsRegister(packet, GS_ALPHA, 0xA);
            color = gs_packRgbaq(0x80, 0x80, 0x80, 0x80, 1.0f);
        } else {
            packet = dmaPacket_addGsRegister(packet, GS_ALPHA, blending);
        }
#endif
        packet = dmaPacket_addTextureSettings(packet, GsStateEntry_useTexture(D_0063F8DC, 0));
        s32 top = 0x800 - pictureHeight / 2;
        if (isButton)
            sprite->height = sprite->width = 21.0f;
        f32 centre = sprite->centred ? -sprite->width * 0.5f : 0.0f;
        f32 width = sprite->width * sprite->scaleX;
        /* matching device: volatile, so that both sizes are loaded again. */
        f32 height = *(volatile f32 *)&sprite->height * sprite->scaleY;
        s32 x = (s32)((sprite->x - (width - *(volatile f32 *)&sprite->width) * 0.5f + layer->x + centre) * 16.0f);
        s32 y = (s32)((sprite->y - (height - sprite->height) * 0.5f + layer->y) * 16.0f);
        s32 widthInUnits = (s32)(width * 16.0f);
        s32 heightInUnits = (s32)(height * 16.0f);
        layer++;
        packet = dmaPacket_addGsRegister(packet, GS_CLAMP, 0x7F8007F800AULL);
        /* The GS has its middle at 2048, 2048; the screen is 512 pixels wide. */
        x += 0x7000;
        s32 screenY = (top << 4) + y;
        u64 from = gs_packXyz(x, screenY, sprite->z);
        x += widthInUnits;
        screenY += heightInUnits;
        u64 to = gs_packXyz(x, screenY, sprite->z);
        u64 textureFrom = gs_packUv(box.left, box.top);
        u64 textureTo = gs_packUv(box.right, box.bottom);
        packet = dmaPacket_addUvSprite(packet, from, to, textureFrom, textureTo, color);
    }
    RenderContext_endPacket(packets, packet);
}

/* --- Character sets ------------------------------------------------------------------------------------------------------- */

extern s128 nameIso8859_1, nameKoreaUnicode, nameBig5Unicode, nameJis0208, nameGb2312Unicode, nameFf00Unicode, nameLimitedJis;
s128 quadword_fromText(const char *text);                   /* a text of up to 16 letters as a name */

/* When the text system starts (not in the Japanese version). */
void characterSets_create(s32 usesRanges)
{
    CharacterSets *sets = (CharacterSets *)_Znwj(sizeof(CharacterSets));
    CharacterSets_construct(sets);
    /* matching device: stored as a pointer, so that the store stays in front of the load of the language. */
    *(void **)&sets->usesRanges = (void *)usesRanges;
    characterSets = sets;
    switch (language_current) {
    case 0:
    case 1:
        characterSets->region = FONT_REGION_JAPAN;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        characterSets->region = FONT_REGION_WEST;
        break;
    case 14:
        characterSets->region = FONT_REGION_KOREA;
        break;
    }
}

void characterSet_getRange(s32 set, u16 *first, u16 *last)
{
    switch (set) {
    case CHARACTER_SET_FF00_UNICODE:
        *first = 0xFF00;
        *last = 0xFFFF;
        break;
    case CHARACTER_SET_ISO8859_1:
        *first = 0;
        *last = 0x1FF;
        break;
    case CHARACTER_SET_KOREA_UNICODE:
        *first = 0xAC00;
        *last = 0xD7A3;
        break;
    case CHARACTER_SET_BIG5_UNICODE:
    case CHARACTER_SET_GB2312_UNICODE:
        *first = 0x4E00;
        *last = 0x9F9F;
        break;
    default:
        *last = 0;
        *first = 0;
        break;
    case CHARACTER_SET_LIMITED_JIS:
        *first = 0x2000;
        *last = 0x30FF;
        break;
    }
}

u32 characterSets_find(s32 code)
{
    u16 letter = code;
    u32 *set = (u32 *)characterSets->order.first;
    u16 range[2];
    /* matching device: a loop with jumps, whose end stands in front of its body. */
next:
    if (set != (u32 *)characterSets->order.last)
        goto compare;
    asm volatile("" ::: "memory");
    return CHARACTER_SET_NONE;
compare:
    range[0] = 0;
    /* matching device: the addresses and the store in this order. */
    u16 *first = &range[0];
    asm volatile("" : "+r"(first) : "m"(range[0]));
    range[1] = 0;
    asm volatile("" : : : "memory");
    u16 *last = &range[1];
    asm volatile("" : "+r"(last));
    characterSet_getRange(*set, first, last);
    if (letter < range[0]) {
        set++;
        goto next;
    }
    if (letter <= range[1])
        return *set;
    set++;
    goto next;
}

s32 characterSet_fromName(s128 name)
{
    if (m2c_ee_eq128(name, nameIso8859_1))
        return CHARACTER_SET_ISO8859_1;
    if (m2c_ee_eq128(name, nameKoreaUnicode))
        return CHARACTER_SET_KOREA_UNICODE;
    if (m2c_ee_eq128(name, nameJis0208))
        return CHARACTER_SET_JIS0208;
    if (m2c_ee_eq128(name, nameBig5Unicode))
        return CHARACTER_SET_BIG5_UNICODE;
    if (m2c_ee_eq128(name, nameGb2312Unicode))
        return CHARACTER_SET_GB2312_UNICODE;
    if (m2c_ee_eq128(name, nameFf00Unicode))
        return CHARACTER_SET_FF00_UNICODE;
    /* matching device: the choice without a branch, with both numbers made first. */
    s128 last = nameLimitedJis;
    s32 number = CHARACTER_SET_LIMITED_JIS;
    s32 result = CHARACTER_SET_NONE;
    s64 isOther = m2c_ee_ne128(name, last);
    asm("movz %0, %1, %2" : "+r"(result) : "r"(number), "r"(isOther));
    return result;
}

/* The iterators as plain pointers. */
u16 *findMissing(u16 *first, u16 *last, const u16 &letter, s32 category) asm("MissingLetters_find");

/* Notes a letter that no font has, once. */
void characterSets_addMissing(s32 code)
{
    u16 letter = code;
    u16 *found = findMissing(characterSets->missing.first, characterSets->missing.last, letter, 0);
    CharacterSets *sets = characterSets;
    /* matching device: the end in a1, otherwise the compiler uses the equal pointer that was found. */
    register u16 *end asm("a1") = sets->missing.last;
    if (found == end) {
        MissingLetters *missing = &sets->missing;
        if (end != sets->missing.limit) {
            if (end)
                *end = letter;
            sets->missing.last = end + 1;
            /* matching device: keep the old end, so that the new one gets another register. */
            asm("" : : "r"(end));
        } else {
            MissingLetters_insert(missing, end, letter);
        }
    }
}

extern CharacterSets *volatile changingSets asm("characterSets");

/* Goes through the missing letters and does nothing with them: the original probably had a message there. */
void characterSets_walkMissing()
{
    /* matching device: a loop with jumps, which loads the object and the end of the list anew each time. */
    u16 *i = changingSets->missing.first;
next:
    if (i == changingSets->missing.last) {
        asm("" : : "r"(i));
        return;
    }
    i++;
    goto next;
}

s32 characterSets_usesRanges()
{
    return characterSets->usesRanges;
}

/* The tilde of full width becomes the wave dash, the sign for "times" an X of full width. The Japanese version also turns the
 * letters below FF into those of full width, but for the space. */
s32 letter_toFontForm(s32 code)
{
    u32 letter = code & 0xFFFF;
#ifdef VERSION_SCPS_15096
    if (letter == 0xFF5E)
        return 0x301C;
    if (letter == 0xD7)
        return 0xFF38;
    if (letter == ' ')
        return ' ';
    if (letter < 0xFF) {
        letter |= 0xFF00;
        letter = (u16)(letter - 0x20);
    }
    return letter;
#else
    s32 result = 0x301C;
    if (letter != 0xFF5E) {
        /* The test for the space is left from the older version and changes nothing. */
        s32 space = ' ';
        result = 0xFF38;
        if (letter != 0xD7)
            result = (letter ^ space) != 0 ? letter : ' ';
    }
    return result;
#endif
}

/* The same for its callers, who take the result as 16 bits. */
u16 fontForm(s32 code) asm("letter_toFontForm");

s32 letter_toFontFormCopy(u16 code)
{
    return fontForm(code);
}

s32 characterSets_getRegion()
{
    return characterSets->region;
}

/* The library "destroys" each number of the list, which does nothing. */
static inline void destroyEach(s32 *first, s32 *last)
{
    for (; first != last; first++)
        ;
}
static inline void freeList(CharacterSetList *list)
{
    s32 *first = list->first;
    s32 count = list->limit - first;
    if (count != 0)
        free(first);
}

void characterSets_delete()
{
    CharacterSets *sets = characterSets;
    if (sets) {
        s32 *last = sets->order.last;
        CharacterSetList *order = &sets->order;
        destroyEach(sets->order.first, last);
        freeList(order);
        u16 *missing = sets->missing.first;
        if (sets->missing.limit - missing != 0)
            free(missing);
        _ZdlPv(sets);
    }
    characterSets = 0;
}

/* Makes the names of the character sets. The compiler gives such a function two parameters: whether objects are made or
 * destroyed, and a priority. */
void fontCache_initStatics(s32 begins, s32 priority)
{
    if (((priority ^ 0xFFFF) | (begins ^ 1)) == 0) {
        nameIso8859_1 = quadword_fromText("ISO8859_1");
        nameKoreaUnicode = quadword_fromText("KoreaUnicode");
        nameBig5Unicode = quadword_fromText("Big5Unicode");
        nameJis0208 = quadword_fromText("JIS0208");
        nameGb2312Unicode = quadword_fromText("Gb2312Unicode");
        nameFf00Unicode = quadword_fromText("FF00Unicode");
        nameLimitedJis = quadword_fromText("LIMITED_JIS");
    }
}

/* At the start of the program. */
void fontCache_runInitStatics()
{
    fontCache_initStatics(1, 0xFFFF);
}

}

/* --- Code of the C++ library ----------------------------------------------------------------------------------------------
 *
 * What the compiler made from the templates of the library for the lists and vectors above. */

static inline void *newMemory(u32 size)
{
    void *memory = malloc(size);
    if (0 == memory)
        memory = malloc_alloc_oom_malloc(size);
    return memory;
}
template <class T> static inline T *newItems(u32 count) { return 0 == count ? 0 : (T *)newMemory(count * sizeof(T)); }
template <class T> static inline void freeItems(T *first, u32 count) { if (0 != count) free(first); }
template <class T> static inline T *copyItems(const T *first, const T *last, T *out)
{
    memmove(out, first, sizeof(T) * (last - first));
    return out + (last - first);
}
template <class T> static inline T *copyItemsBackward(const T *first, const T *last, T *end)
{
    const s32 count = last - first;
    memmove(end - count, first, sizeof(T) * count);
    return end - count;
}
template <class T> static inline Place<T> copyPlaces(Place<T> first, Place<T> last, Place<T> out)
{
    return Place<T>(copyItems(first.base(), last.base(), out.base()));
}
template <class T> static inline Place<T> copyPlacesBackward(Place<T> first, Place<T> last, Place<T> end)
{
    return Place<T>(copyItemsBackward(first.base(), last.base(), end.base()));
}

/* std::vector::_M_insert_aux: puts an item at a place; a full vector gets twice the memory. */
#define INSERT_ITEM(T)                                                                                                 \
{                                                                                                                      \
    if (self->last != self->limit) {                                                                                   \
        new (self->last) T(*(self->last - 1));                                                                         \
        ++self->last;                                                                                                  \
        T copy = item;                                                                                                 \
        copyPlacesBackward(place, Place<T>(self->last - 2), Place<T>(self->last - 1));                                 \
        *place.base() = copy;                                                                                          \
    } else {                                                                                                           \
        const u32 oldSize = u32(self->last - self->first);                                                             \
        const u32 size = oldSize != 0 ? 2 * oldSize : 1;                                                               \
        Place<T> first(newItems<T>(size));                                                                             \
        Place<T> last(first);                                                                                          \
        last = copyPlaces(Place<T>(self->first), place, first);                                                        \
        new (last.base()) T(item);                                                                                     \
        ++last;                                                                                                        \
        last = copyPlaces(place, Place<T>(self->last), last);                                                          \
        freeItems(self->first, self->limit - self->first);                                                             \
        self->first = first.base();                                                                                    \
        self->last = last.base();                                                                                      \
        self->limit = first.base() + size;                                                                             \
    }                                                                                                                  \
}

extern "C" {

void CachedLetterLists_insert(CachedLetterLists *self, Place<CachedLetterList *> place, CachedLetterList *const &item) throw()
INSERT_ITEM(CachedLetterList *)

/* Deletes all lists. */
DeleteAll CachedLetterLists_deleteAll(ListsPlace first, ListsPlace last, DeleteAll action) throw()
{
    for (; first != last; ++first)
        action(*first);
    return action;
}

void CachedLetterLists_free(CachedLetterList **first, s32 count) throw()
{
    if (count != 0)
        free(first);
}

void CachedLetterLists_push(CachedLetterLists *self, CachedLetterList *const &list)
{
    if (self->last != self->limit) {
        new (self->last) CachedLetterList *(list);
        ++self->last;
    } else {
        CachedLetterLists_insert(self, Place<CachedLetterList *>(self->last), list);
    }
}

void CachedLetterList_freeNode(void *node, s32 count) throw()
{
    if (count != 0)
        free(node);
}

/* Frees all nodes but the head. */
void CachedLetterList_clear(CachedLetterList *self)
{
    ListLink *node = self->head->next;
    while (node != self->head) {
        ListLink *old = node;
        node = node->next;
        CachedLetterList_freeNode(old, 1);
    }
    ListLink *head = self->head;
    head->next = head;
    head->previous = head;
}

/* std::find, which tests four items in each step. */
Place<u16> MissingLetters_find(Place<u16> first, Place<u16> last, const u16 &letter, s32 category)
{
    for (s32 steps = (last - first) >> 2; steps > 0; --steps) {
        if (*first == letter)
            return first;
        ++first;
        if (*first == letter)
            return first;
        ++first;
        if (*first == letter)
            return first;
        ++first;
        if (*first == letter)
            return first;
        ++first;
    }
    switch (last - first) {
    case 3:
        if (*first == letter)
            return first;
        ++first;
    case 2:
        if (*first == letter)
            return first;
        ++first;
    case 1:
        if (*first == letter)
            return first;
        ++first;
    case 0:
    default:
        return last;
    }
}

/* fntpkt collects the letters of a text with the same function. */
void insertLetter(MissingLetters *self, Place<u16> place, const u16 &letter) asm("MissingLetters_insert");
void insertLetter(MissingLetters *self, Place<u16> place, const u16 &item)
INSERT_ITEM(u16)

}

/* A set as the library knows it: a type of its own, whose items are copied one by one. */
struct SetItem { s32 set; };
struct ByItem {};
struct SetItems { SetItem *first, *last, *limit; };

extern "C" {
void CharacterSetList_push(CharacterSetList *self, const s32 &set);
void insertSet(SetItems *self, Place<SetItem> place, const SetItem &set) throw() asm("CharacterSetList_insert");
SetItem *copyNewSets(Place<SetItem> first, Place<SetItem> last, SetItem *out, ByItem) throw() asm("CharacterSetList_copyNew");
SetItem *copySetsBackward(SetItem *first, SetItem *last, SetItem *end, ByItem) throw() asm("CharacterSetList_copyBackward");

static inline void beginSets(const Allocator &) {}
static inline void addSet(CharacterSetList *self, const s32 &set) { CharacterSetList_push(self, set); }

/* The constructor: no missing letters, and the order in which the sets are searched. */
void CharacterSets_construct(CharacterSets *self)
{
    beginSets(Allocator()), beginSets(Allocator());
    self->order.limit = 0;
    self->missing.first = 0;
    self->missing.last = 0;
    self->missing.limit = 0;
    self->order.first = 0;
    self->order.last = 0;
    addSet(&self->order, CHARACTER_SET_NONE);
    addSet(&self->order, CHARACTER_SET_KOREA_UNICODE);
    addSet(&self->order, CHARACTER_SET_BIG5_UNICODE);
    addSet(&self->order, CHARACTER_SET_GB2312_UNICODE);
    addSet(&self->order, CHARACTER_SET_JIS0208);
    addSet(&self->order, CHARACTER_SET_FF00_UNICODE);
    addSet(&self->order, CHARACTER_SET_ISO8859_1);
    addSet(&self->order, CHARACTER_SET_LIMITED_JIS);
}

void CharacterSetList_push(CharacterSetList *self, const s32 &set)
{
    if (self->last != self->limit) {
        new (self->last) s32(set);
        ++self->last;
    } else {
        SetItems *items = (SetItems *)self;
        insertSet(items, Place<SetItem>(items->last), *(const SetItem *)&set);
    }
}

static inline Place<SetItem> copyToNew(Place<SetItem> first, Place<SetItem> last, Place<SetItem> out)
{
    return Place<SetItem>(copyNewSets(first, last, out.base(), ByItem()));
}
static inline Place<SetItem> moveBackward(Place<SetItem> first, Place<SetItem> last, Place<SetItem> end)
{
    return Place<SetItem>(copySetsBackward(first.base(), last.base(), end.base(), ByItem()));
}
/* Destroys the old items, which does nothing: only the empty loop is left. */
static inline __attribute__((always_inline)) void destroySets(Place<SetItem> &first, SetItem *last)
{
    if (first.base() != last) {
        /* matching device: copies of both ends in registers of their own. */
        register SetItem *item asm("t6") = first.base();
        register SetItem *end asm("t5") = last;
        register SetItem *next asm("t7");
        asm("" : "+r"(item), "+r"(end) : "r"(last));
        for (;;) {
            next = item + 1;
            asm("" : "+r"(next) : "r"(item));
            if (next == end)
                break;
            item = next;
        }
        asm("" : "=m"(first) : "m"(*next));
        const_cast<SetItem *&>(first.base()) = next;
    }
}

/* The same as INSERT_ITEM, for these items. */
void insertSet(SetItems *self, Place<SetItem> place, const SetItem &set) throw()
{
    if (self->last != self->limit) {
        makeCopy(self->last, *(self->last - 1));
        ++self->last;
        SetItem copy = set;
        moveBackward(place, Place<SetItem>(self->last - 2), Place<SetItem>(self->last - 1));
        *place.base() = copy;
    } else {
        const u32 oldSize = u32(self->last - self->first);
        const u32 size = oldSize != 0 ? 2 * oldSize : 1;
        Place<SetItem> first(newItems<SetItem>(size));
        Place<SetItem> last(first);
        last = copyToNew(Place<SetItem>(self->first), place, first);
        makeCopy(last.base(), set);
        ++last;
        SetItem *newLast = copyToNew(place, Place<SetItem>(self->last), last).base();
        asm("" : "+r"(newLast), "+m"(self->first));
        Place<SetItem> old(self->first);
        /* matching device: the last item is read after the place has been stored. */
        asm("" : "+m"(self->last) : "m"(old));
        register SetItem *oldLast asm("t7") = self->last;
        destroySets(old, oldLast);
        freeItems(self->first, self->limit - self->first);
        self->first = first.base();
        self->last = newLast;
        self->limit = first.base() + size;
    }
}

SetItem *copyNewSets(Place<SetItem> first, Place<SetItem> last, SetItem *out, ByItem) throw()
{
    SetItem *to = out;
    for (; first != last; ++first, ++to)
        makeCopy(&*to, *first);
    return to;
}

SetItem *copySetsBackward(SetItem *first, SetItem *last, SetItem *end, ByItem) throw()
{
    for (s32 count = last - first; count > 0; --count)
        *--end = *--last;
    return end;
}

}
