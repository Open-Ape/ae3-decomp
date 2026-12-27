/*
 * The data base of the textures: finds a texture by its name, wherever it was loaded. A texture is an entry with the values for the
 * renderer, a slot in an array that the renderer reads, and a line in the map of the names.
 *
 * The functions TexDb_... are for the rest of the game; the work is done by TextureTable_... at the end of the file.
 */
#include "game/screen/texture_db.h"
#include "name_compare.h"

typedef unsigned int size_t;

inline void *operator new(size_t, void *place) throw() { return place; }

/* The renderer, as far as it is needed here. */
struct Renderer {
    u8 unknown_00[0x1C];
    TextureSlot *textures;      /* 0x1C */
    s32 textureCount;           /* 0x20 */
};

typedef TextureEntry *EntryPointer;

/* The allocator of a vector. It holds nothing, but the object that is made for it keeps hideNames from ending with a jump. */
struct EntryAllocator {
    EntryAllocator() {}
    EntryAllocator(const EntryAllocator &) {}
    ~EntryAllocator() {}
};

/* std::vector<TextureEntry *> */
struct EntryVector {
    EntryPointer *first, *last, *end;

    ~EntryVector();
    EntryPointer *at(u32 i)
    {
        EntryPointer *place = first;
        place += i;
        return place;
    }
};

struct EntryIterator {
    EntryPointer *current;

    explicit EntryIterator(EntryPointer *const &place) : current(place) {}
};

/* Is called for every name of a map (NameMap_forEach). */
struct NameVisitor {
    virtual void call(const simd::Octaword &name, void *value) = 0;
    virtual ~NameVisitor() {}
};

/* The same with the type of the value. */
struct TextureVisitor : NameVisitor {
    virtual void call(const simd::Octaword &name, void *value) { visit(name, (TextureEntry *)value); }
    virtual void visit(const simd::Octaword &name, TextureEntry *entry) = 0;
};

extern "C" {
extern Renderer *i3dRender;
extern TexDb *texDb;
/* The names of the buffers of the screen. */
extern simd::Octaword screenTextureShown, screenTextureDrawn, screenTextureDepth;
extern const u8 fontCacheTim2[];

void free(void *block);
void *memcpy(void *to, const void *from, size_t bytes);
void *memmove(void *to, const void *from, size_t bytes);
char *strncpy(char *to, const char *from, size_t size);
s32 strcmp(const char *a, const char *b);
void Octaword_fromText(TextureName *out, const char *text);
void *MemoryManager_allocate(s32 size, const char *file, const char *function);  /* allocates, with a note for the developers */
void MemoryManager_free(void *block);                                        /* and frees */

/* The pool */
void MemoryPool_construct(TexturePool *self, s32 size, s32 perBlock, s32 unknown);
TextureEntry *MemoryPool_allocate(TexturePool *self);
void MemoryPool_free(TexturePool *self, TextureEntry *entry);

/* The map */
void NameMap_construct(NameMap *self);                                    /* constructor */
void NameMap_add(NameMap *self, const TextureName *name, TextureEntry *entry);  /* add */
TextureEntry *NameMap_find(NameMap *self, const void *name);         /* find */
void NameMap_remove(NameMap *self, const TextureName *name);           /* remove */
void NameMap_clear(NameMap *self);                                    /* removes all */
void NameMap_forEach(NameMap *self, NameVisitor *visitor);              /* calls the visitor for each name */

/* The renderer */
s32 GsTexture_loadTim2(GsTexture *out, const void *tim2, s32 picture, u8 alpha);
s32 GsPalette_loadTim2(GsPalette *out, const void *tim2, s32 picture, u8 alpha);     /* not 0: the file has no palette */
void GsTexture_setUsesAlpha(GsTexture *self, s64 usesAlpha);
void GsTexture_clear(GsTexture *self);                                    /* clears it */
void GsPalette_clear(GsPalette *self);
s32 I3dModelData_bindTextures(void *model, const TextureSlot *textures, u32 count);
u64 *dmaPacket_addDirect(u64 *out, u16 quadwords, u8 kind, s64 address);      /* begins a block of a draw list */
s32 I3dRender_setTextures(Renderer *self, TextureSlot *textures, s32 count);

/* Where the buffers of the screen are in the video memory, in pages */
s64 screen_getDrawPage();                                               /* the picture that is being drawn */
s64 screen_getDisplayPage();                                            /* the picture that is shown */
s64 screen_getDepthPage();                                              /* the depth buffer */
s32 i3dManager_getTexturePageCount();                                                    /* how many pages there are for textures: 0xB0 or 0x80 */

void vector_free_Texture(EntryPointer *first, u32 count);
void vector_pushBack_Texture(EntryVector *self, const EntryPointer &entry);
void vector_insert_Texture(EntryVector *self, EntryIterator place, const EntryPointer &entry);
}

inline EntryVector::~EntryVector()
{
    vector_free_Texture(first, end - first);
}

/*
 * Gives every texture the name "meganeika" and remembers them. Then no model and no menu finds a texture any more. Probably a test
 * of the developers; what the word means here is not known.
 */
struct TextureHider : TextureVisitor {
    TextureTable *table;        /* 0x04 */
    NameMap *map;             /* 0x08 */
    EntryVector hidden;         /* 0x0C */

    TextureHider(TextureTable *table, NameMap *map, const EntryAllocator & = EntryAllocator()) : table(table), map(map)
    {
        hidden.first = 0;
        hidden.last = 0;
        hidden.end = 0;
    }
    virtual void visit(const simd::Octaword &name, TextureEntry *entry);
};

/* Fills a free slot. Returns its number; if all are taken it is -1, and the memory in front of the array is overwritten. */
inline s32 TextureSlots::take(const TextureSlot &slot)
{
    s32 number;
    if (used < count)
        number = numbers[used++];
    else
        number = -1;
    at(number) = slot;
    return number;
}

extern "C" {

TexDb *getTexDb()
{
    if (!texDb) {
        TexDb *db = new TexDb;
        db->table = 0;
        texDb = db;
    }
    return texDb;
}

void TexDb_initialize(TexDb *self, const void *debugFont)
{
    TextureTable *table = (TextureTable *)operator new(sizeof(TextureTable));
    TextureTable_construct(table, debugFont, TEXTURE_PLACES);
    self->table = table;
    TexDb_giveToRenderer(self);
#ifndef VERSION_SCPS_15096
    TexDb_add(self, "fontcache", fontCacheTim2, true);
#endif
}

s32 TexDb_add(TexDb *self, const char *name, const void *tim2, s32 inFront)
{
    return TextureTable_add(self->table, name, tim2, inFront);
}

void TexDb_addWithPalette(TexDb *self, const char *name, const char *picture, const void *tim2)
{
    TextureTable_addWithPalette(self->table, name, picture, tim2);
}

s32 TexDb_addWithColors(TexDb *self, const char *name, const char *picture, void *colors)
{
    return TextureTable_addWithColors(self->table, name, picture, colors);
}

/* The renderer keeps the address of the array and its size. */
void TexDb_giveToRenderer(TexDb *self)
{
    TextureTable *table = self->table;
    Renderer *renderer = i3dRender;
    s32 count = table->count;
    TextureSlot *slots = table->slots;
    I3dRender_setTextures(renderer, slots, count);
}

void TexDb_uploadInStrips(TexDb *self, s32 number)
{
    self->table->at(number).texture->upload = UPLOAD_STRIPS;
}

void TexDb_uploadInBlocks(TexDb *self, s32 number, s32 programB)
{
    self->table->at(number).texture->upload = (u8)programB ? UPLOAD_BLOCKS_B : UPLOAD_BLOCKS_A;
}

void TexDb_uploadNothing(TexDb *self, s32 number)
{
    self->table->at(number).texture->upload = UPLOAD_NOTHING;
}

void *TexDb_getPixels(TexDb *self, s32 number)
{
    TextureTable *table = self->table;
    if (number < SCREEN_TEXTURE_FIRST)
        return table->at(number).texture->levels[0].pixels;
    return 0;
}

void *TexDb_getColors(TexDb *self, s32 number)
{
    TextureTable *table = self->table;
    if (number < SCREEN_TEXTURE_FIRST)
        return table->at(number).palette->colors;
    return 0;
}

s32 TexDb_findText(TexDb *self, const char *text)
{
    TextureName name;
    Octaword_fromText(&name, text);
    return TextureTable_find(self->table, &name.name);
}

s32 TexDb_find(TexDb *self, const simd::Octaword *name)
{
    return TextureTable_find(self->table, name);
}

static inline void getSize(TextureTable *table, s32 number, s32 *width, s32 *height)
{
    if (number < SCREEN_TEXTURE_FIRST) {
        TextureSlot *slot = &table->at(number);
        *width = slot->texture->width;
        *height = slot->texture->height;
    } else {
        *width = SCREEN_TEXTURE_WIDTH;
        *height = pictureHeight;
    }
}

void TexDb_getSize(TexDb *self, s32 number, s32 *width, s32 *height)
{
    getSize(self->table, number, width, height);
}

s32 TexDb_getCount(TexDb *self)
{
    return self->table->used;
}

s32 TexDb_getNames(TexDb *self, TextureName *out, s32 room)
{
    return TextureTable_getNames(self->table, out, room);
}

const void *TexDb_getName(TexDb *self, s32 number)
{
    return TextureTable_getName(self->table, number);
}

s64 TexDb_getLodK(TexDb *self, s32 number)
{
    return self->table->at(number).texture->lodK;
}

s32 TexDb_getLodL(TexDb *self, s32 number)
{
    return self->table->at(number).texture->lodL;
}

s32 TexDb_usesAlpha(TexDb *self, s32 number)
{
    return self->table->at(number).texture->usesAlpha;
}

void TexDb_setLodL(TexDb *self, s32 number, u64 value)
{
    self->table->at(number).texture->lodL = value;
}

void TexDb_setLodK(TexDb *self, s32 number, u64 value)
{
    self->table->at(number).texture->lodK = value;
}

void TexDb_setUsesAlpha(TexDb *self, s32 number, u64 value)
{
    self->table->at(number).texture->usesAlpha = value;
}

/* The only caller (DrawList_addTextureGroup) adds up the textures of a group and compares the sum with 128, but does nothing with the answer. A
 * number of a buffer of the screen is not allowed here. */
s32 TexDb_getPages(TexDb *self, s32 number)
{
    TextureTable *table = self->table;
    s32 width, height;
    getSize(table, number, &width, &height);
    s32 pages = getPicturePages(table->at(number).texture->format, width, height);
    if (table->at(number).palette)
        pages++;
    return pages;
}

s32 TexDb_getFormat(TexDb *self, s32 number)
{
    return self->table->at(number).texture->format;
}

void TexDb_bindModel(TexDb *self, void *model)
{
    I3dModelData_bindTextures(model, self->table->slots, self->table->count);
}

void TexDb_removeAt(TexDb *self, s32 number, const void *source)
{
    if (number >= 0) {
        TextureTable *table = self->table;
        TextureTable_remove(table, table->at(number).name, source);
    }
}

void TexDb_remove(TexDb *self, const char *name, const void *source)
{
    TextureTable_remove(self->table, name, source);
}

/*
 * The registers for a buffer of the screen. page: its place in the video memory in pages of 8 KB; width and height in pixels. The
 * texture counts as 512 * 512 with 32 bits; what is outside of width and height shows the last pixels.
 */
static inline void construct(ScreenTexture *self, u64 page, u64 width, u64 height)
{
    self->tex0.value = (page << 5) | ((width >> 6) << 14) | (0x99ULL << 26);
    self->clamp.value = 10 | (width << 14) | (height << 34);
    self->tex1.address = 0x14;
    self->tex1.value = 0x60;    /* smooth when it is made larger or smaller */
    self->clamp.address = 8;
    self->tex0.address = 6;
}

void ScreenTexture_construct_base(ScreenTexture *self, u64 page, u64 width, u64 height)
{
    construct(self, page, width, height);
}

void ScreenTexture_construct(ScreenTexture *self, u64 page, u64 width, u64 height)
{
    construct(self, page, width, height);
}

u64 *TexDb_writeScreenTexture(TexDb *self, u64 *out, s32 number)
{
    ScreenTexture registers __attribute__((aligned(16)));
    s64 page;
    u64 height = pictureHeight;

    switch (number) {
    case SCREEN_TEXTURE_SHOWN:
    default:
        page = screen_getDisplayPage();
        break;
    case SCREEN_TEXTURE_DEPTH:
        page = screen_getDepthPage();
        break;
    case SCREEN_TEXTURE_DRAWN:
        page = screen_getDrawPage();
        break;
    }
    ScreenTexture_construct(&registers, page, SCREEN_TEXTURE_WIDTH, height);

    out = dmaPacket_addDirect(out, 4, 0x10, 0);
    out[0] = (1ULL << 60) | 0x8003;     /* three registers follow, the last part of this block */
    out[1] = 14;                        /* each with its address behind it */
    out += 2;
    u64 *end = out + sizeof(registers) / sizeof(u64);
    memcpy(out, &registers, sizeof(registers));
    return end;
}

/* While the names are hidden, nothing that is in the data base now is found by its name. */
void TexDb_hideNames(TexDb *self)
{
    TextureTable *table = self->table;
    NameMap *map = &table->byName;
    table->hider = new TextureHider(table, map);
    NameMap_forEach(map, table->hider);
    NameMap_clear(map);
}

/* The address of the deleted object stays in the table. */
void TexDb_restoreNames(TexDb *self)
{
    TextureTable *table = self->table;
    TextureHider *hider = table->hider;
    /* matching device: the end stands in the loop and is written without the methods of the vector. */
    for (u32 i = 0;; i++) {
        if (i >= (u32)(hider->hidden.last - hider->hidden.first)) {
            s32 count = hider->hidden.last - hider->hidden.first;
            memmove(hider->hidden.first, hider->hidden.last, 0);
            hider->hidden.last -= count;
            delete table->hider;
            return;
        }
        TextureEntry *entry = *hider->hidden.at(i);
        NameMap_add(hider->map, &entry->name, entry);
        TextureEntry *entered = *hider->hidden.at(i);
        hider->table->at(entered->number).name = entered->name.text;
    }
}

u64 log2RoundedUp(s32 value)
{
    s32 exponent = 0;
    while ((1 << exponent) < value)
        exponent++;
    return exponent;
}

}

/* A picture file, as the libraries of the console define it. */
struct Tim2 {
    char id[4];                 /* 0x00: "TIM2" */
    u8 version;
    u8 format;
    u16 pictures;
    u8 unused_08[8];
    u32 totalSize;              /* 0x10: here the header of the picture begins */
    u32 clutSize;
    u32 imageSize;
    u16 headerSize;
    u16 clutColors;
    u8 pictureFormat;           /* 0x20 */
    u8 levels;
    u8 clutType;
    u8 imageType;               /* 3: 32 bits */
    u16 width;
    u16 height;
    u64 tex0;                   /* 0x28 */
    u64 tex1;                   /* 0x30 */
    u32 registers;
    u32 texClut;
    u32 pixels[1];              /* 0x40 */
};

/*
 * A mistake of the original: `+` binds more tightly than `?`, so the size is always 0x10 and never 0x40 bytes plus something. The
 * header alone is written beyond the end of the block. The only call found is that of TextureTable_construct, without pixels.
 */
void *TexDb::createTM2(int unused, int width, int height, bool withoutPixels)
{
    Tim2 *file = (Tim2 *)MemoryManager_allocate(0x40 + withoutPixels ? 0x10 : width * height * 4, "USER TIM2", __PRETTY_FUNCTION__);
    s32 pixels = width * height;
    strncpy(file->id, "TIM2", 4);
    u64 bufferWidth = width / 64;
    file->version = 4;
    file->format = 0;
    file->pictures = 1;
    file->totalSize = pixels * 4 + 0x30;
    file->clutSize = 0;
    file->imageSize = pixels * 4;
    file->headerSize = 0x30;
    file->clutColors = 0;
    file->pictureFormat = 0;
    file->levels = 1;
    file->clutType = 0;
    file->imageType = 3;
    file->width = width;
    file->height = height;
    u64 heightBits = log2RoundedUp(height) << 30;
    file->tex0 = (bufferWidth << 14) | (log2RoundedUp(width) << 26) | heightBits | (1ULL << 34);
    file->tex1 = 0x60;
    file->registers = 0;
    file->texClut = 0;
    if (!withoutPixels) {
        u32 *pixel = file->pixels;
        for (s32 i = 0; i < width * height; i++)
            pixel[i] = 0x80000000;      /* black, not transparent */
    }
    return file;
}

extern "C" {

void TexDb_freeTM2(void *tim2)
{
    MemoryManager_free(tim2);
}

/* Goes through all names and does nothing with them: probably the rest of a list for the developers. */
void TexDb_visitNames(TexDb *self)
{
    TextureTable_visitNames(self->table);
}

/* The initialiser of this file, as the compiler makes it: the names of the buffers of the screen. */
void texDb_initStatics(s32 init, s32 priority)
{
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
        static const TextureName shown = {".disp"}, drawn = {".draw"}, depth = {".z"};
        screenTextureShown = shown.name;
        screenTextureDrawn = drawn.name;
        screenTextureDepth = depth.name;
    }
}

void texDb_runInitStatics()
{
    texDb_initStatics(1, 0xFFFF);
}

/* What the original had inside the classes. */

s32 getPicturePages(u32 format, s32 width, s32 height)
{
    switch (format) {
    case FORMAT_32:
    case FORMAT_24:
        return ((width + 63) / 64) * ((height + 31) / 32);
    case FORMAT_16:
        return ((width + 63) / 64) * ((height + 63) / 64);
    case FORMAT_8:
        return ((width + 127) / 128) * ((height + 63) / 64);
    case FORMAT_4:
        return ((width + 127) / 128) * ((height + 127) / 128);
    default:
        return 0;
    }
}

void TextureHider::visit(const simd::Octaword &name, TextureEntry *entry)
{
    vector_pushBack_Texture(&hidden, entry);
    table->at(entry->number).name = "meganeika";
}

/*
 * Makes the empty table. The font of the developers, if there is one, gets four slots, one for each of its four palettes. "freeAll" is
 * a texture as large as the whole part of the video memory for textures, and nothing is sent for it. Effects over the whole screen
 * (pauseMenu_filterPicture and three more) name it as their texture: then all others have to leave, and the effect draws its own pictures there.
 */
void TextureTable_construct(TextureTable *self, const void *debugFont, s32 count)
{
    TextureSlots_construct(self, count);
    MemoryPool_construct(&self->pool, sizeof(TextureEntry), 32, 0);
    NameMap_construct(&self->byName);
    self->hider = 0;
    if (debugFont) {
        TextureSlot slot;
        TextureTable_add(self, "dbgfont", debugFont, false);
        slot = self->slots[0];
        GsTexture_setUsesAlpha(slot.texture, true);
        slot.paletteNumber = 1;
        self->take(slot);
        slot.paletteNumber = 2;
        self->take(slot);
        slot.paletteNumber = 3;
        self->take(slot);
    }
    void *tim2 = TexDb::createTM2(0, 512, i3dManager_getTexturePageCount() / 8 * 32, true);
    s32 number = TextureTable_add(self, "freeAll", tim2, false);
    self->at(number).texture->upload = UPLOAD_NOTHING;
    TexDb_freeTM2(tim2);
}

s32 TextureTable_find(TextureTable *self, const simd::Octaword *name)
{
    if (*(const char *)name == '.')
        return findScreenTexture(self, *name);
    TextureEntry *entry = NameMap_find(&self->byName, name);
    return entry ? entry->number : TEXTURE_NOT_FOUND;
}

/* Takes an entry out of the map and marks its slot as free. */
static inline void removeFirst(TextureTable *self, TextureEntry *entry)
{
    NameMap_remove(&self->byName, &entry->name);
    s32 number = entry->number;
    TextureSlot *slot = &self->slots[number];
    slot->name = "***empty***";
    slot->texture = 0;
    slot->palette = 0;
    slot->paletteNumber = 0;
    self->numbers[--self->used] = number;
}

/* Looks for an entry behind the first one of the chain and removes it. */
static inline void removeBehind(TextureTable *self, TextureEntry *previous, const void *source)
{
    for (TextureEntry *entry = previous->next; entry; entry = entry->next) {
        if (entry->source == source) {
            previous->next = entry->next;
            MemoryPool_free(&self->pool, entry);
            return;
        }
        previous = entry;
    }
}

void TextureTable_remove(TextureTable *self, const char *text, const void *source)
{
    TextureName name;
    TextureEntry *first;
    TextureEntry *entry;

    Octaword_fromText(&name, text);
    entry = first = NameMap_find(&self->byName, &name);
    if (!first)
        return;
    if (!source) {
        removeFirst(self, first);
        while (entry) {
            TextureEntry *next = entry->next;
            MemoryPool_free(&self->pool, entry);
            entry = next;
        }
        return;
    }
    if (first->source == source) {
        TextureEntry *next = first->next;
        if (next) {
            TextureSlot *slot = &self->slots[first->number];
            TextureTable_load(self, slot, next, next->source);
            next->number = first->number;
            NameMap_remove(&self->byName, &first->name);
            NameMap_add(&self->byName, &next->name, next);
            MemoryPool_free(&self->pool, first);
        } else {
            removeFirst(self, first);
            MemoryPool_free(&self->pool, first);
        }
    } else {
        removeBehind(self, first, source);
    }
}

s32 TextureTable_getNames(TextureTable *self, TextureName *out, s32 room)
{
    s32 written = 0;
    s32 count = self->count;
    for (s32 i = 0; i < count; i++) {
        const char *text = self->at(i).name;
        if (strcmp("***empty***", text) != 0) {
            TextureName name;
            written++;
            Octaword_fromText(&name, text);
            out[written - 1] = name;
            if (written >= room)
                break;
        }
    }
    return written;
}

void TextureTable_visitNames(TextureTable *self)
{
    s32 count = self->count;
    for (s32 i = 0; i < count; i++) {
        TextureSlot *slot = self->slots + i;
        strcmp("***empty***", slot->name);
    }
}

s32 TextureTable_addWithColors(TextureTable *self, const char *text, const char *picture, void *colors)
{
    TextureName name;
    TextureSlot slot;

    Octaword_fromText(&name, text);
    s32 known = TextureTable_find(self, &name.name);
    if (known >= 0)
        return known;
    TextureEntry *entry = MemoryPool_allocate(&self->pool);
    Octaword_fromText(&entry->name, text);
    entry->source = colors;
    entry->number = -1;
    entry->next = 0;
    Octaword_fromText(&name, picture);
    TextureEntry *original = NameMap_find(&self->byName, &name);
    if (!original) {
        MemoryPool_free(&self->pool, entry);
        return TEXTURE_NOT_FOUND;
    }
    GsTexture *texture = &entry->texture;
    *texture = original->texture;
    slot.texture = texture;
    entry->palette = original->palette;
    slot.palette = &entry->palette;
    slot.name = entry->name.text;
    entry->palette.colors = colors;
    slot.paletteNumber = 0;
    s32 number = self->take(slot);
    entry->number = number;
    if (!TextureTable_enter(self, entry, false))
        MemoryPool_free(&self->pool, entry);
    return number;
}

s32 TextureTable_addWithPalette(TextureTable *self, const char *text, const char *picture, const void *tim2)
{
    TextureName name;
    TextureSlot slot;

    Octaword_fromText(&name, text);
    s32 known = TextureTable_find(self, &name.name);
    if (known >= 0)
        return known;
    TextureEntry *entry = MemoryPool_allocate(&self->pool);
    Octaword_fromText(&entry->name, text);
    entry->source = tim2;
    entry->number = -1;
    entry->next = 0;
    Octaword_fromText(&name, picture);
    TextureEntry *original = NameMap_find(&self->byName, &name);
    if (!original) {
        MemoryPool_free(&self->pool, entry);
        return TEXTURE_NOT_FOUND;
    }
    GsTexture *texture = &entry->texture;
    *texture = original->texture;
    slot.texture = texture;
    GsPalette_clear(&entry->palette);
    slot.palette = GsPalette_loadTim2(&entry->palette, tim2, 0, false) ? 0 : &entry->palette;
    slot.name = entry->name.text;
    slot.paletteNumber = 0;
    s32 number = self->take(slot);
    entry->number = number;
    if (!TextureTable_enter(self, entry, false))
        MemoryPool_free(&self->pool, entry);
    return number;
}

s32 TextureTable_add(TextureTable *self, const char *text, const void *tim2, u8 inFront)
{
    TextureName name;
    TextureSlot slot;

    TextureEntry *entry = MemoryPool_allocate(&self->pool);
    Octaword_fromText(&entry->name, text);
    entry->source = tim2;
    entry->number = -1;
    entry->next = 0;
    Octaword_fromText(&name, text);
    s32 number = TextureTable_find(self, &name.name);
    if (number < 0) {
        TextureTable_load(self, &slot, entry, tim2);
        number = self->take(slot);
        entry->number = number;
    }
    if (!TextureTable_enter(self, entry, inFront))
        MemoryPool_free(&self->pool, entry);
    return number;
}

const void *TextureTable_getName(TextureTable *self, s32 number)
{
    if (number < SCREEN_TEXTURE_FIRST)
        return self->at(number).name;
    if (number == SCREEN_TEXTURE_DRAWN)
        return &screenTextureDrawn;
    if (number == SCREEN_TEXTURE_SHOWN)
        return &screenTextureShown;
    if (number == SCREEN_TEXTURE_DEPTH)
        return &screenTextureDepth;
    return 0;
}

/* The functions of the vector. The one that lets it grow (vector_insert_Texture) is in src/cpp/0052. */

void vector_free_Texture(EntryPointer *first, u32 count)
{
    if (count != 0)
        free(first);
}

void vector_pushBack_Texture(EntryVector *self, const EntryPointer &entry)
{
    if (self->last != self->end) {
        new (self->last) EntryPointer(entry);
        ++self->last;
    } else {
        vector_insert_Texture(self, EntryIterator(self->last), entry);
    }
}

EntryPointer *vector_copyBackward_Texture(EntryPointer *first, EntryPointer *last, EntryPointer *end)
{
    s32 count = last - first;
    EntryPointer *to = end - count;
    memmove(to, first, count * sizeof(EntryPointer));
    return to;
}

void TextureSlots_construct(TextureSlots *self, s32 count)
{
    self->count = count;
    self->slots = new TextureSlot[count];
    self->numbers = new u16[count];
    for (s32 i = 0; i < count; i++) {
        self->slots[i].texture = 0;
        self->slots[i].palette = 0;
        self->slots[i].name = "***empty***";
    }
    for (s32 i = 0; i < count; i++)
        self->numbers[i] = i;
    self->used = 0;
}

static inline bool operator==(const simd::Octaword &a, const simd::Octaword &b)
{
    /* matching device: the whole comparison in one piece, otherwise the compiler moves an address between its instructions. */
    return sameNameAsm4(a.lo, b.lo) && sameNameAsm4(a.hi, b.hi);
}

s32 findScreenTexture(TextureTable *self, const simd::Octaword &name)
{
    if (name == screenTextureShown)
        return SCREEN_TEXTURE_SHOWN;
    if (name == screenTextureDrawn)
        return SCREEN_TEXTURE_DRAWN;
    if (name == screenTextureDepth)
        return SCREEN_TEXTURE_DEPTH;
    return TEXTURE_NOT_FOUND;
}

/* Returns 0 if the same source has been entered under this name before: then the caller gives the entry back. */
s32 TextureTable_enter(TextureTable *self, TextureEntry *entry, u8 inFront)
{
    NameMap *map = &self->byName;
    TextureEntry *first = NameMap_find(map, entry);

    if (first) {
        TextureEntry *other = first;
        do {
            if (other->source == entry->source)
                return 0;
            other = other->next;
        } while (other);

        if (inFront) {
            entry->next = first;
            TextureTable_load(self, &self->slots[first->number], entry, entry->source);
            entry->number = first->number;
            NameMap_remove(map, &first->name);
            NameMap_add(map, &entry->name, entry);
        } else {
            entry->next = first->next;
            first->next = entry;
        }
    } else {
        NameMap_add(map, &entry->name, entry);
    }
    return 1;
}

/* Makes the values for the renderer from a TIM2 file and fills the slot. */
void TextureTable_load(TextureTable *self, TextureSlot *slot, TextureEntry *entry, const void *tim2)
{
    GsTexture *texture = &entry->texture;
    GsPalette *palette = &entry->palette;
    GsTexture_clear(texture);
    GsTexture_loadTim2(texture, tim2, 0, false);
    slot->texture = texture;
    GsPalette_clear(palette);
    palette = GsPalette_loadTim2(palette, tim2, 0, false) ? 0 : palette;
    slot->name = entry->name.text;
    slot->palette = palette;
    slot->paletteNumber = 0;
}

}
