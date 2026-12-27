/*
 * The layers of flat pictures over the scene. The first part has the functions for the menus: layers by their numbers, and one
 * sprite. The methods of SpriteLayer stand at the end, as inline functions of the class do in the executable.
 */
#include "game/screen/sprite_layer.h"
#include "m2c_ee_packed.h"

typedef simd::Floats Floats;

struct TextureDatabase;

struct Rotation;
extern "C" void Matrix_construct(Rotation *self);      /* constructor of a matrix, without effect */

/* A turn, one row for each axis. */
struct Rotation {
    u128 rows[4];

    Rotation() { Matrix_construct(this); }
};

struct QuadCorner {
    u32 place;                  /* x and y in 16ths of a pixel; the middle of the screen is 2048, 2048 */
    u32 texel;                  /* the same for the texture */
    u32 color;
};

/* What the draw list takes. */
struct Quad {
    u8 textureMode;             /* bits 0 and 2: clamps x and y; 0x80: no texture */
    u8 blend;                   /* SpriteBlend, up to 11 */
    s16 texture;
    QuadCorner corners[4];
};

extern "C" {
extern s32 pictureHeight;          /* the height of the screen in pixels */
extern s32 isWideScreen;          /* 1 for the wide screen */

extern SpriteLayer *spriteLayers[SPRITE_LAYERS];
extern b8 spriteLayers_isCleared;
extern u8 spriteBlends[];
extern u8 spriteTextureModes[];
extern const char *spriteLayers_names[];

/* Memory with a name for the debugger: the class and the function that takes it. */
void *MemoryManager_allocate(u32 size, const char *name, const char *function);
void MemoryManager_free(void *block);

/* The data base of the textures, made at the first call. */
TextureDatabase *getTexDb();
s32 TexDb_findText(TextureDatabase *self, const char *name);     /* the number of a texture, below 0 if there is none */
void TexDb_getSize(TextureDatabase *self, s32 texture, s32 *width, s32 *height);

/* The draw list of a layer: the textures it will need, then each quad. */
void drawList_addTextures(s32 list, const s32 *textures, s32 count);
void drawList_addQuad(s32 list, const Quad *quad);

s32 screen_isPictureDropped();            /* not 0: this frame is left out; the texts and other drawing functions skip it as well */
/* The beginning and the end of a part of the frame, probably for a display of the times. Both are empty in the finished game. */
void profiler_beginSection(const char *name, u32 color);
void profiler_endSection(const char *name);

u128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);     /* a vector from four numbers */
f32 fastSin(f32 angle);
f32 fastCos(f32 angle);
Rotation *Matrix_multiply(Rotation *out, const Rotation *first, const Rotation *second);  /* the product */
}

/* Quad::blend for each SpriteBlend. */
u8 spriteBlends[] = { 0, 1, 2, 3, 4, 5 };

/* Quad::textureMode for each SpriteTextureMode. */
u8 spriteTextureModes[] = { 0, 1, 0, 4, 0, 5, 0x80 };

/* The names of the layers, for a debug menu or a message; nothing in the finished game uses them. */
const char *spriteLayers_names[SPRITE_LAYERS] = {
    "LAYER_WIPE", "LAYER_WINDOW_0", "LAYER_WINDOW_1", "LAYER_00", "LAYER_01", "LAYER_02", "LAYER_03", "LAYER_04",
    "LAYER_05", "LAYER_06", "LAYER_07", "LAYER_08", "LAYER_09", "LAYER_10", "LAYER_11", "LAYER_12", "LAYER_13",
    "LAYER_14", "LAYER_15", "LAYER_16", "LAYER_17", "LAYER_18", "LAYER_19", "LAYER_20", "LAYER_21", "LAYER_22",
    "LAYER_23", "LAYER_24", "LAYER_25", "LAYER_26", "LAYER_27", "LAYER_28", "LAYER_29", "LAYER_BG"
};

/* ------------------------------------------------------------------------------------------------- layers by their numbers */

/* Whether there is a layer of that number. The first call clears the table. */
s32 spriteLayers_exists(s32 number)
{
    if (!spriteLayers_isCleared) {
        for (s32 i = 0; i < SPRITE_LAYERS; i++)
            spriteLayers[i] = 0;
        spriteLayers_isCleared = true;
    }
    return spriteLayers[number] != 0;
}

b8 spriteLayers_create(s32 number, s32 textures, s32 sprites)
{
    if (spriteLayers_exists(number))
        return false;
    SpriteLayer *layer = new SpriteLayer(number, textures, sprites);
    if (layer) {
        spriteLayers[number] = layer;
        return true;
    }
    return false;
}

static inline void deleteLayer(SpriteLayer *&layer)
{
    if (layer) {
        delete layer;
        layer = 0;
    }
}

void spriteLayers_delete(s32 number)
{
    if (number == SPRITE_LAYERS) {
        for (s32 i = 0; i < SPRITE_LAYERS; i++)
            deleteLayer(spriteLayers[i]);
    } else {
        deleteLayer(spriteLayers[number]);
    }
}

s32 spriteLayers_addTexture(s32 number, const char *name)
{
    s32 place = -1;
    SpriteLayer *layer = spriteLayers[number];
    if (layer)
        place = layer->addTexture(name);
    return place;
}

void spriteLayers_removeTextureAt(s32 number, s32 place)
{
    SpriteLayer *layer = spriteLayers[number];
    if (layer)
        layer->textures[place] = -1;
}

void spriteLayers_removeTexture(s32 number, const char *name)
{
    SpriteLayer *layer = spriteLayers[number];
    if (layer)
        layer->removeTexture(name);
}

s32 spriteLayers_findTexture(s32 number, const char *name)
{
    s32 place = -1;
    SpriteLayer *layer = spriteLayers[number];
    if (layer)
        place = layer->findTexture(name);
    return place;
}

/*
 * What all sprites have at first: the whole texture in its own colors, in the upper left corner, without a size.
 * matching device: in two parts, because the two callers set the last color at different places.
 */
static inline void setFirstPlace(Sprite *self)
{
    self->textureMode = TEXTURE_CLAMPED;
    self->tile = -1;
    self->pivotY = self->pivotX = self->growY = self->growX = self->anchorY = self->anchorX =
        self->corners[0].y = self->corners[0].x = self->y = self->x = 0.0f;
    self->scale[2] = self->scale[1] = self->scale[0] = 1.0f;
    self->colors[2] = self->colors[1] = self->colors[0] = 0x80808080;
}

static inline void setFirstTexture(Sprite *self)
{
    self->rotation[2] = self->rotation[1] = self->rotation[0] = 0.0f;
    self->blend = BLEND_NORMAL;
    self->left = 0.0f;
    self->right = 1.0f;
    self->top = 0.0f;
    self->bottom = 1.0f;
}

Sprite *spriteLayers_newSprite(s32 number)
{
    Sprite *sprite = 0;
    SpriteLayer *layer = spriteLayers[number];
    if (layer) {
        sprite = layer->findSprite(~SPRITE_LINKED);
        if (sprite) {
            setFirstPlace(sprite);
            sprite->colors[3] = 0x80808080;
            setFirstTexture(sprite);
            sprite->flags = SPRITE_FROM_STORE | SPRITE_SHOWN | SPRITE_ONE_FRAME | SPRITE_LINKED;
        }
    }
    return sprite;
}

void spriteLayers_draw()
{
    if (screen_isPictureDropped())
        return;
    profiler_beginSection("SPRITE", 0x80000080);
    for (s32 i = SPRITE_LAYERS - 1; i >= 0; i--) {
        if (spriteLayers[i])
            spriteLayers[i]->draw();
    }
    profiler_endSection("SPRITE");
}

/* An empty function between those of the sprite layers and those of a single sprite; nothing calls it. */
/* Empty, and nobody calls it. */
extern "C" void spriteLayers_doNothing()
{
}

/* ----------------------------------------------------------------------------------------------------------------- one sprite */

void Sprite_reset(Sprite *self)
{
    self->link.previous = 0;
    self->flags = SPRITE_SHOWN;
    self->link.next = 0;
    self->link.sprite = self;
    self->link.layer = 0;
    setFirstPlace(self);
    setFirstTexture(self);
    self->colors[3] = 0x80808080;
}

Sprite::Sprite()
{
    Sprite_reset(this);
}

void Sprite_remove(Sprite *self)
{
    Sprite_setPriority(self, SPRITE_REMOVED, true);
}

Sprite::~Sprite()
{
    Sprite_remove(this);
}

void Sprite_setRect(Sprite *self, f32 left, f32 top, f32 right, f32 bottom)
{
    f32 zero = 0.0f;
    f32 width = right - left;
    f32 height = bottom - top;
    self->corners[1].y = zero;
    self->corners[2].x = zero;
    self->corners[0].x = left;
    self->corners[0].y = top;
    self->corners[3].x = width;
    self->corners[3].y = height;
    self->corners[1].x = width;
    self->corners[2].y = height;
    self->width = (s16)(width * 512.0f);
    self->height = (s16)(pictureHeight * height);
}

static inline f32 absolute(f32 x)
{
    f32 result;
    /* matching device: abs.s as an asm statement; the builtin is scheduled earlier and frees a delay slot. */
    __asm__("abs.s %0,%1" : "=f"(result) : "f"(x));
    return result;
}

/* The height in pixels comes from the width as well, which is probably a mistake. Nobody calls the function. */
void Sprite_setCorners(Sprite *self, f32 x0, f32 y0, f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3)
{
    f32 columns = 512.0f;
    f32 rows = pictureHeight;
    self->corners[0].x = x0;
    self->corners[0].y = y0;
    self->corners[1].x = x1 - x0;
    self->corners[1].y = y1 - y0;
    self->corners[2].y = y2 - y0;
    self->corners[3].y = y3 - y0;
    self->corners[2].x = x2 - x0;
    self->corners[3].x = x3 - x0;
    f32 left = absolute(x0) < absolute(x2) ? x0 : x2;
    f32 right = absolute(x3) < absolute(x1) ? x1 : x3;
    f32 width = right - left;
    self->width = (s16)(columns * width);
    self->height = (s16)(rows * width);
}

void Sprite_setTexture(Sprite *self, s32 texture, s32 width, s32 height)
{
    self->texture = texture;
    SpriteLayer *layer = spriteLayers[self->link.layer];
    if (layer) {
        const TextureSize &size = layer->textureSizes[texture];
        s32 textureWidth = size.width;
        s32 textureHeight = size.height;
        self->textureHeight = textureHeight;
        self->textureWidth = textureWidth;
    }
    if (width != -1) {
        f32 zero = 0.0f;
        self->left = zero;
        self->top = zero;
        self->width = width;
        self->height = height;
        self->right = 1.0f / (self->textureWidth / width);
        self->bottom = 1.0f / (self->textureHeight / height);
    } else {
        self->width = self->textureWidth;
        self->height = self->textureHeight;
    }

    /* The corners for this size. The place stays. */
    f32 columns = 512.0f;
    s32 rows = pictureHeight;
    f32 right = self->width / columns;
    f32 bottom = (f32)self->height / rows;
    self->corners[1].y = 0.0f;
    self->corners[2].x = 0.0f;
    self->corners[3].x = self->corners[1].x = right;
    self->corners[3].y = self->corners[2].y = bottom;
}

void Sprite_setPriority(Sprite *self, s32 priority, u8 inFront)
{
    if (priority == SPRITE_REMOVED) {
        if (self->link.next) {
            self->link.previous->next = self->link.next;
            self->flags &= ~SPRITE_LINKED;
            self->link.next->previous = self->link.previous;
            self->link.previous = 0;
            self->link.next = 0;
        }
        return;
    }
    self->flags |= SPRITE_LINKED;
    spriteLayers[self->link.layer]->place(priority, self, inFront);
}

/* --------------------------------------------------------------------------------------------------------------- one layer */

/* The number of the draw list is that of the layer plus 1, but 0 for the wipe and 34 for the background. */
inline SpriteLayer::SpriteLayer(int layer, int textures, int sprites)
{
    if (layer == LAYER_WIPE)
        list = 0;
    else if (layer == LAYER_BG)
        list = 34;
    else
        list = layer + 1;

    this->textures = 0;
    textureSizes = 0;
    textureCount = textures;
    if (textures > 0) {
        this->textures = new s32[textures];
        textureSizes = new TextureSize[textures];
        for (s32 i = 0; i < textureCount; i++)
            this->textures[i] = -1;
    }

    nextSprite = 0;
    this->sprites = 0;
    spriteCount = sprites;
    if (sprites > 0) {
        this->sprites = (Sprite *)MemoryManager_allocate(sprites * sizeof(Sprite), "SpriteLayer", __PRETTY_FUNCTION__);
        for (s32 i = 0; i < spriteCount; i++) {
            Sprite_reset(&this->sprites[i]);
            this->sprites[i].link.layer = layer;
        }
    }
    clearList();
}

inline SpriteLayer::~SpriteLayer()
{
    if (sprites) {
        for (s32 i = 0; i < spriteCount; i++)
            Sprite_remove(&sprites[i]);
        MemoryManager_free(sprites);
    }
    if (textureSizes)
        delete[] textureSizes;
    if (textures)
        delete[] textures;

    /* What is left was made with new. */
    SpriteLink *link = marks[SPRITE_PRIORITIES].previous;
    while (link) {
        Sprite *sprite = link->sprite;
        SpriteLink *previous = link->previous;
        if (sprite)
            delete sprite;
        link = previous;
    }
}

/* The next sprite of the store that has all flags of the mask; with ~flags, the next one that lacks one of these flags. The search
 * begins behind the last one found. */
inline Sprite *SpriteLayer::findSprite(s32 mask)
{
    b8 wanted = true;
    if (mask < 0) {
        wanted = false;
        mask = ~mask;
    }
    s32 i = 0;
    s32 index = nextSprite;
    s32 count = spriteCount;
    Sprite *found = 0;
    for (; i < count; i++) {
        Sprite *sprite = &sprites[index];
        if (((sprite->flags & mask) == mask) == wanted)
            found = sprite;
        index++;
        if (index >= count)
            index = 0;
        if (found) {
            nextSprite = index;
            return found;
        }
    }
    return found;
}

/* The place of a texture, a new one if the layer does not have it. -1: no such texture, or no free place. */
inline s32 SpriteLayer::addTexture(const char *name)
{
    s32 texture = TexDb_findText(getTexDb(), name);
    if (texture >= 0) {
        for (s32 i = 0; i < textureCount; ++i) {
            if (textures[i] == texture)
                return i;
        }
        for (s32 i = 0; i < textureCount; ++i) {
            if (textures[i] == -1) {
                s32 width, height;
                textures[i] = texture;
                TexDb_getSize(getTexDb(), texture, &width, &height);
                textureSizes[i].width = width;
                textureSizes[i].height = height;
                return i;
            }
        }
        texture = -1;
    }
    return texture;
}

inline void SpriteLayer::removeTexture(const char *name)
{
    s32 texture = TexDb_findText(getTexDb(), name);
    if (texture < 0)
        return;
    for (s32 i = 0; i < textureCount; i++) {
        if (textures[i] == texture) {
            textures[i] = -1;
            return;
        }
    }
}

inline s32 SpriteLayer::findTexture(const char *name)
{
    s32 place = -1;
    s32 texture = TexDb_findText(getTexDb(), name);
    if (texture >= 0) {
        for (s32 i = 0; i < textureCount; i++) {
            if (textures[i] == texture) {
                place = i;
                break;
            }
        }
    }
    return place;
}

/* The same as simd_Vector_make. */
static inline u128 makeVector(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy = m2c_ee_ppacw_bits(y, x);
    u128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline f32 firstOf(u128 v)
{
    f32 x;
    /* matching device: extract the low word without a conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 secondOf(u128 v)
{
    return firstOf(m2c_ee_prot3w(v));
}

static inline Rotation operator*(const Rotation &first, const Rotation &second)
{
    Rotation both;
    Matrix_multiply(&both, &first, &second);
    return both;
}

/* Turns a point. */
static inline u128 operator*(const Rotation &m, u128 point)
{
    /* matching device: read all rows first, so they stay in registers over the loop. */
    u128 a = m.rows[0], b = m.rows[1], c = m.rows[2], d = m.rows[3];
    Floats p = (Floats)point, t, r;
    t = __builtin_mips5900_vmulbc(15, (Floats)a, p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Floats)b, p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Floats)c, p, 4, t);
    r = __builtin_mips5900_vmaddbc(15, t, (Floats)d, p, 8, r);
    return (u128)r;
}

/* The turns around the three axes. */
static inline Rotation turnX(f32 angle)
{
    Rotation turn;
    f32 sine = fastSin(angle);
    f32 cosine = fastCos(angle);
    u128 x = makeVector(1.0f, 0.0f, 0.0f, 0.0f);
    u128 y = simd_Vector_make(0.0f, cosine, sine, 0.0f);
    u128 z = simd_Vector_make(0.0f, -sine, cosine, 0.0f);
    u128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    turn.rows[0] = x;
    turn.rows[1] = y;
    turn.rows[2] = z;
    turn.rows[3] = w;
    return Rotation(turn);
}

static inline Rotation turnY(f32 angle)
{
    Rotation turn;
    f32 sine = fastSin(angle);
    f32 cosine = fastCos(angle);
    u128 x = makeVector(cosine, 0.0f, -sine, 0.0f);
    u128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    u128 z = simd_Vector_make(sine, 0.0f, cosine, 0.0f);
    u128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    turn.rows[0] = x;
    turn.rows[1] = y;
    turn.rows[2] = z;
    turn.rows[3] = w;
    return Rotation(turn);
}

static inline Rotation turnZ(f32 angle)
{
    Rotation turn;
    f32 sine = fastSin(angle);
    f32 cosine = fastCos(angle);
    u128 x = makeVector(cosine, sine, 0.0f, 0.0f);
    u128 y = simd_Vector_make(-sine, cosine, 0.0f, 0.0f);
    u128 z = simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f);
    u128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    turn.rows[0] = x;
    turn.rows[1] = y;
    turn.rows[2] = z;
    turn.rows[3] = w;
    return Rotation(turn);
}

/*
 * Hands the sprites to the draw list, the last one first, so that the first one covers the others. Afterwards it calls afterDraw,
 * takes out the sprites that were for one frame, and clears SPRITE_SHOWN_ONCE. A sprite whose four corners have no alpha is not
 * drawn, and beforeDraw is not called for it, but all the rest happens.
 */
inline void SpriteLayer::draw()
{
    /* The textures without the free places. */
    s32 *needed = new s32[textureCount];
    s32 neededCount = 0;
    for (s32 i = 0; i < textureCount; i++) {
        if (textures[i] != -1)
            needed[neededCount++] = textures[i];
    }
    drawList_addTextures(list, needed, neededCount);
    delete[] needed;

    SpriteLink *link = marks[SPRITE_PRIORITIES].previous;
    f32 height = pictureHeight;
    f32 half = height * 0.5f;
    f32 width = 512.0f;
    /* The edges of the screen in the coordinates of the draw list. */
    f32 left = 1792.0f;
    f32 right = 2304.0f;
    f32 top = 2048.0f - half;
    f32 bottom = top + height;
    while (link) {
        Sprite *sprite = link->sprite;
        SpriteLink *previous = link->previous;
        if (sprite) {
            u32 flags = sprite->flags;
            if ((flags & (SPRITE_LINKED | SPRITE_SHOWN)) == (SPRITE_LINKED | SPRITE_SHOWN)
                || (flags & (SPRITE_LINKED | SPRITE_SHOWN_ONCE)) == (SPRITE_LINKED | SPRITE_SHOWN_ONCE)) {
                if ((sprite->colors[0] | sprite->colors[1] | sprite->colors[2] | sprite->colors[3]) & 0xFF000000) {
                    if (flags & SPRITE_CALLS_BEFORE)
                        sprite->beforeDraw();

                    Quad quad;
                    /* matching device: a two-dimensional array keeps the index of the first vertex loop. */
                    f32 places[4][2];
                    SpritePoint pivot;
                    f32 w = sprite->width, h = sprite->height;
                    /* The corners in pixels, seen from the pivot. */
                    pivot.x = -w * sprite->pivotX;
                    pivot.y = -h * sprite->pivotY;
                    places[0][0] = pivot.x;
                    places[0][1] = pivot.y;
                    f32 scaledWidth = w * sprite->scale[0] * sprite->scale[2];
                    f32 scaledHeight = h * sprite->scale[1] * sprite->scale[2];
                    places[0][0] = pivot.x - (scaledWidth - w) * sprite->growX - w * sprite->anchorX;
                    places[0][1] = pivot.y - (scaledHeight - h) * sprite->growY - h * sprite->anchorY;
                    /* From parts of the screen to pixels. */
                    scaledWidth = width * sprite->scale[0] * sprite->scale[2];
                    scaledHeight = height * sprite->scale[1] * sprite->scale[2];
                    for (s32 i = 1; i < 4; i++) {
                        places[i][0] = places[0][0] + sprite->corners[i].x * scaledWidth;
                        places[i][1] = places[0][1] + sprite->corners[i].y * scaledHeight;
                    }
                    if (sprite->rotation[0] != 0.0f || sprite->rotation[1] != 0.0f || sprite->rotation[2] != 0.0f) {
                        Rotation m;
                        m = turnX(sprite->rotation[0]) * turnY(sprite->rotation[1]) * turnZ(sprite->rotation[2]);
                        for (s32 i = 0; i < 4; i++) {
                            u128 v = m * makeVector(places[i][0], places[i][1], 0.0f, 0.0f);
                            places[i][0] = firstOf(v);
                            places[i][1] = secondOf(v);
                        }
                    }
                    /* Seen from the upper left corner again. */
                    f32 pivotY = pivot.y;
                    for (s32 i = 0; i < 4; i++) {
                        places[i][0] -= pivot.x;
                        places[i][1] -= pivotY;
                    }

                    /* The place on the screen. The three parts of the wide screen are 64 pixels apart. */
                    f32 x, y;
                    if (flags & SPRITE_FROM_RIGHT) {
                        x = sprite->x + width * sprite->corners[0].x;
                        if (isWideScreen == 1 && (flags & SPRITE_WIDE)) {
                            x *= 0.75f;
                            for (s32 i = 0; i < 4; i++)
                                places[i][0] *= 0.75f;
                            if (flags & SPRITE_WIDE_LEFT)
                                x = right - x - 128.0f;
                            else if (flags & SPRITE_WIDE_CENTER)
                                x = right - x - 64.0f;
                            else if (flags & SPRITE_WIDE_RIGHT)
                                x = right - x;
                        } else {
                            x = right - x;
                        }
                    } else {
                        x = sprite->x + width * sprite->corners[0].x;
                        if (isWideScreen == 1 && (flags & SPRITE_WIDE)) {
                            x *= 0.75f;
                            for (s32 i = 0; i < 4; i++)
                                places[i][0] *= 0.75f;
                            if (flags & SPRITE_WIDE_LEFT)
                                x = x + left;
                            else if (flags & SPRITE_WIDE_CENTER)
                                x = x + left + 64.0f;
                            else if (flags & SPRITE_WIDE_RIGHT)
                                x = x + left + 128.0f;
                        } else {
                            x = x + left;
                        }
                    }
                    if (flags & SPRITE_FROM_BOTTOM)
                        y = bottom - sprite->y - height * sprite->corners[0].y;
                    else
                        y = top + sprite->y + height * sprite->corners[0].y;
                    for (s32 i = 0; i < 4; i++)
                        quad.corners[i].place = ((s32)((places[i][1] + y) * 16.0f) << 16)
                            | ((s32)((places[i][0] + x) * 16.0f) & 0xFFFF);

                    if (sprite->tile != -1) {
                        /* The part of the texture keeps its size and goes to the tile. */
                        s32 columns = sprite->textureWidth / sprite->width;
                        s32 column = sprite->tile % columns, row = sprite->tile / columns;
                        f32 tileWidth = sprite->right - sprite->left;
                        if (tileWidth < 0.0f)
                            tileWidth = -tileWidth;
                        f32 tileHeight = sprite->bottom - sprite->top;
                        if (tileHeight < 0.0f)
                            tileHeight = -tileHeight;
                        sprite->left = tileWidth * column;
                        sprite->top = tileHeight * row;
                        sprite->right = sprite->left + tileWidth;
                        sprite->bottom = sprite->top + tileHeight;
                    }
                    /* The part of the texture in 16ths of a pixel, rounded to whole ones. */
                    s32 u0 = (s32)((sprite->textureWidth << 4) * sprite->left);
                    s32 u1 = (s32)((sprite->textureWidth << 4) * sprite->right);
                    s32 v0 = (s32)((sprite->textureHeight << 4) * sprite->top);
                    s32 v1 = (s32)((sprite->textureHeight << 4) * sprite->bottom);
                    u0 = (u0 & ~15) + ((u0 & 8) << 1);
                    v0 = (v0 & ~15) + ((v0 & 8) << 1);
                    u1 = (u1 & ~15) + ((u1 & 8) << 1);
                    v1 = (v1 & ~15) + ((v1 & 8) << 1);
                    /* A texture that moves goes on at its other end; the sprite gets the new part as well. */
                    if (u0 < 0) {
                        u0 += sprite->textureWidth << 4;
                        u1 += sprite->textureWidth << 4;
                        sprite->left = (f32)(u0 >> 4) / (f32)sprite->textureWidth;
                        sprite->right = (f32)(u1 >> 4) / (f32)sprite->textureWidth;
                    }
                    if (u0 > sprite->textureWidth << 4) {
                        u0 -= sprite->textureWidth << 4;
                        u1 -= sprite->textureWidth << 4;
                        sprite->left = (f32)(u0 >> 4) / (f32)sprite->textureWidth;
                        sprite->right = (f32)(u1 >> 4) / (f32)sprite->textureWidth;
                    }
                    if (v0 < 0) {
                        v0 += sprite->textureHeight << 4;
                        v1 += sprite->textureHeight << 4;
                        sprite->top = (f32)(v0 >> 4) / (f32)sprite->textureHeight;
                        sprite->bottom = (f32)(v1 >> 4) / (f32)sprite->textureHeight;
                    }
                    if (v0 > sprite->textureHeight << 4) {
                        v0 -= sprite->textureHeight << 4;
                        v1 -= sprite->textureHeight << 4;
                        sprite->top = (f32)(v0 >> 4) / (f32)sprite->textureHeight;
                        sprite->bottom = (f32)(v1 >> 4) / (f32)sprite->textureHeight;
                    }
                    quad.texture = textures[sprite->texture];
                    quad.blend = spriteBlends[sprite->blend];
                    quad.textureMode = spriteTextureModes[sprite->textureMode];
                    quad.corners[0].texel = (v0 << 16) | u0;
                    quad.corners[0].color = sprite->colors[0];
                    quad.corners[1].texel = (v0 << 16) | u1;
                    quad.corners[1].color = sprite->colors[1];
                    quad.corners[2].texel = (v1 << 16) | u0;
                    quad.corners[2].color = sprite->colors[2];
                    quad.corners[3].texel = (v1 << 16) | u1;
                    quad.corners[3].color = sprite->colors[3];
                    drawList_addQuad(list, &quad);
                }
            }
            if (flags & SPRITE_LINKED) {
                if (flags & SPRITE_CALLS_AFTER)
                    sprite->afterDraw();
                if (flags & SPRITE_ONE_FRAME) {
                    sprite->flags &= ~SPRITE_LINKED;
                    Sprite_setPriority(sprite, SPRITE_REMOVED, true);
                }
                if (flags & SPRITE_SHOWN_ONCE)
                    sprite->flags &= ~(SPRITE_SHOWN | SPRITE_SHOWN_ONCE);
            }
        }
        link = previous;
    }
}
