/*
 * The stock of the shops (ShopStock): reads the list of things, answers whether a category has something for sale, and takes a
 * thing by chance. At the end the pictures of the hobby shop (ShopPictures). shop.h says how all of it hangs together.
 *
 * The lists are vectors of the C++ library. Their functions, and a few that match only with other options of the compiler, are
 * in the folder shop.
 */
#include "game/menus/player_status.h"
#include "game/menus/shop.h"
#include "game/menus/travel.h"
#include "mmi.h"

struct MonkeyCounts { s32 count[7]; };      /* how many monkeys there are, and how many are caught */
struct NamedValues;                         /* parts.h */

/* A stage of the list of all stages, as far as it is used here. */
struct StageInfo {
    struct Room {
        char name[0x70];
    };

    u8 pad00[0x20];
    Room *rooms;                    /* 0x20 */
    u8 pad24[0x40 - 0x24];
};

struct ConditionStage {
    const char *name;
    s32 hasMonkeys;                 /* 0 for the stages of the bosses (probably); not used here */
};

struct LibraryTag {};                       /* an empty argument that tells functions of the library apart */
struct FileArchives;
struct TextureSet { void *data; };          /* the textures of one picture */

/* What an archive tells about itself when its table of contents has arrived. */
struct ArchiveContents {
    u8 pad00[0x14];
    s32 place;                      /* 0x14 */
    s32 size;                       /* 0x18 */
};

extern "C" {
extern PlayerStatus playerStatus;
extern u8 gameRandom[];                     /* the random numbers */
extern s32 shop_monkeysCaught;
extern const ConditionStage shop_conditionStages[];     /* by ShopCondition */
extern StageInfo *worldInfo_stages;                           /* the list of the stages */

NamedValues *getGameValues();
void Variables_getText(simd::Octaword *result, NamedValues *, const simd::Octaword &key);
s32 Variables_getNumber(NamedValues *, const simd::Octaword &key);
void Octaword_fromText(simd::Octaword *, const char *);
s32 findStageNumber(const simd::Octaword *stage);         /* its number in the list; the story goes through it in order */
char *strcpy(char *, const char *);
char *strcat(char *, const char *);


void *_Znwj(u32);
void _ZdlPv(void *);
void *memmove(void *, const void *, u32);
char *strncpy(char *, const char *, u32);
s32 Random_int(void *, s32 low, s32 high);
void MonkeyCounts_construct(MonkeyCounts *);         /* counts all monkeys of the game */
s32 MonkeyCounts_getCaught(MonkeyCounts *, s32 kinds); /* the sum of the caught ones; -1: all kinds */

/* archives of files */
FileArchives *fileReader();
s32 FileReader_getDefaultAllocator(FileArchives *);
s32 FileReader_openChunkFile(FileArchives *, const char *path, s32, s32, s32, s32);
void FileReader_closeChunkFile(FileArchives *, s32 file);                   /* closes it */
void FileReader_requestChunk(FileArchives *, s32 file, s32 number);       /* asks for a part */
void FileReader_releaseChunk(FileArchives *, s32 file, s32 number);       /* frees a part */
void *FileReader_getChunk(FileArchives *, s32 file, s32 number);      /* its address, or null while it is not there */
s32 FileReader_updateChunkFiles(FileArchives *, u8);                          /* nothing is being read (probably) */
ArchiveContents *FileReader_getChunkFileHead(FileArchives *, s32 file);       /* null while they are not there */
void FileReader_setChunkSize(FileArchives *, s32 file, s32 place, s32, s32 size);
void ArchiveReader_construct(TextureSet *, void *data);
void ArchiveReader_addResources(TextureSet *);                               /* uploads the textures */
void ArchiveReader_destruct(TextureSet *);                               /* its destructor */
void ArchiveReader_removeResources(TextureSet *);                               /* takes the textures out of the graphics memory */

/* vectors of numbers */
void std_vector_s32_push_back(ShopVector<s32> *, const s32 *);  /* adds a number at the end */
void std_vector_s32_deallocate(s32 *, u32 count);        /* frees the memory of a vector of numbers */

/* in the folder shop */
bool ShopSeries_takeRandomItem(ShopSeries *self, ShopItem *item);
void ShopStockItem_construct(ShopStockItem *self, const ShopItemRow *row, s32 number);

/* the vectors of the stock, below or in the library */
void shopItems_insert(ShopVector<ShopStockItem> *, ShopVector<ShopStockItem>::Iterator place, const ShopStockItem &);
void shopItems_destroyRange(ShopStockItem *first, ShopStockItem *last, LibraryTag);
void shopItemVector_destruct_base(ShopVector<ShopStockItem> *);
void shopSeriesList_insert(ShopVector<ShopSeries> *, ShopVector<ShopSeries>::Iterator place, const ShopSeries &);
void shopSeriesList_destroyRange(ShopSeries *first, ShopSeries *last, LibraryTag);
void shopSeriesVector_destruct_base(ShopVector<ShopSeries> *);
void ShopSeries_copy(ShopSeries *self, const ShopSeries *from);
void shopCategoryList_insert(ShopCategories *, ShopCategories::Iterator place, const ShopCategory &);
void ShopCategory_copy(ShopCategory *self, const ShopCategory *from);
void ShopCategory_visitItems(ShopCategory *self);
void shopCategoryStorage_construct(ShopCategories *, const void *allocator);
void ShopSeries_destroy(ShopSeries *);
void shopSeriesList_free(ShopSeries *, u32 count);
void ShopCategory_destroy(ShopCategory *);
void free(void *);
void *malloc(u32);
void *malloc_alloc_oom_malloc(u32);                    /* malloc again, with the handler for a full memory */
void shopCategoryAllocator_destruct(void *allocator);
void shopCategoryList_destruct(ShopCategories *);

static inline s32 isSame(const simd::Octaword &a, const simd::Octaword &b)
{
    s32 same = 0;
    u128 right = b.lo;
    if (EQ128(a.lo, right)) {
        right = b.hi;
        same = EQ128(a.hi, right) != 0;
    }
    return same;
}

static inline void *allocate(u32 size)
{
    void *memory = malloc(size);
    if (!memory)
        memory = malloc_alloc_oom_malloc(size);
    return memory;
}

/* matching device: the test of most loops here stands in front of the loop and the body behind the end of the function, as if the
 * loop were unlikely. */
#define LIKELY_DONE(more) ((s32)__builtin_expect(more, 0) != 0)

/* ---- The stock ------------------------------------------------------------------------------------------------------- */

/* Up to four characters as one number, so that codes can be compared at once. */
s32 shop_codeFromText(const char *text)
{
    s32 code = 0;
    for (s32 i = 0; i < 4; i++) {
        s32 letter = ((const s8 *)text)[i];
        if (letter == 0)
            break;
        code |= letter << (i * 8);
    }
    return code;
}

/* Whether the player has come as far as a condition of the stock demands. */
s32 shop_isConditionMet(s32 condition)
{
    simd::Octaword present, key;
    char text[0x40];
    simd::Octaword name;
    s32 isMet;

    NamedValues *values = getGameValues();
    Octaword_fromText(&key, "stage_progress");
    Variables_getText(&present, values, key);
    if (condition & 0xFF000000) {
        const char *stage = shop_conditionStages[condition >> 24].name;
        s32 room = condition & 15;
        char *flag = text;
        Octaword_fromText(&key, stage);
        s32 offset = findStageNumber(&key) * sizeof(StageInfo);
        room *= sizeof(StageInfo::Room);
        const char *name = ((StageInfo *)((u8 *)worldInfo_stages + offset))->rooms->name;
        strcpy(flag, "enter_");
        strcat(flag, name + room);
        values = getGameValues();
        Octaword_fromText(&key, flag);
        return Variables_getNumber(values, key) & 0xFF;
    }

    switch (condition) {
    case SHOP_ALWAYS:
    case 1:
        isMet = 1;
        break;
    case SHOP_STAGE_FIRST ... SHOP_STAGE_LAST:
        Octaword_fromText(&key, "round2");
        if (isSame(present, key) & 0xFF)
            return 1;
        {
            s32 reached = findStageNumber(&present);
            Octaword_fromText(&name, shop_conditionStages[condition].name);
            isMet = findStageNumber(&name) < reached;
        }
        break;
    case SHOP_SPECTER2_CLEARED:
        Octaword_fromText(&name, "specter2");
        isMet = stage_countMonkeysToCatchByName(&name) == 0;
        break;
    case SHOP_SECOND_ROUND:
        Octaword_fromText(&name, "round2");
        isMet = isSame(present, name) & 0xFF;
        break;
    default:
        isMet = 0;
        break;
    case SHOP_300_MONKEYS: isMet = shop_monkeysCaught >= 300; break;
    case SHOP_300_MONKEYS + 1: isMet = shop_monkeysCaught >= 310; break;
    case SHOP_300_MONKEYS + 2: isMet = shop_monkeysCaught >= 320; break;
    case SHOP_300_MONKEYS + 3: isMet = shop_monkeysCaught >= 330; break;
    case SHOP_300_MONKEYS + 4: isMet = shop_monkeysCaught >= 340; break;
    case SHOP_300_MONKEYS + 5: isMet = shop_monkeysCaught >= 350; break;
    case SHOP_300_MONKEYS + 6: isMet = shop_monkeysCaught >= 360; break;
    case SHOP_300_MONKEYS + 7: isMet = shop_monkeysCaught >= 370; break;
    case SHOP_300_MONKEYS + 8: isMet = shop_monkeysCaught >= 380; break;
    }
    return isMet;
}

/* Adds a thing at the end. */
void ShopSeries_add(ShopSeries *self, const ShopStockItem &item)
{
    ShopVector<ShopStockItem> *items = &self->items;
    if (self->items.last != self->items.limit) {
        new ((void *)self->items.last) ShopStockItem(item);
        ++items->last;
    } else {
        shopItems_insert(items, items->end(), item);
    }
}

/*
 * What the player finds of a series: something to buy, if there is a thing that they do not have and whose time has come.
 * Otherwise whether something will come, or whether the player has all that is known so far.
 */
s32 ShopSeries_getStatus(ShopSeries *self)
{
    PlayerStatus *player = &playerStatus;
    s32 status = STOCK_VEILED;
    for (u32 i = 0; i < self->items.size(); i++) {
        ShopStockItem *item = &self->items[i];
        if (player->collected[item->number] == 1) {
            if (status <= STOCK_VEILED)
                status = STOCK_SOLD_OUT;
        } else {
            if (shop_isConditionMet(item->saleCondition))
                return STOCK_FOR_SALE;
            if (shop_isConditionMet(item->noticeCondition))
                status = STOCK_NOT_YET;
        }
    }
    return status;
}

/* The best that its series have: for sale before not yet before sold out. Between sold out and
 * veiled the later series decides: a veiled one replaces sold out, and sold out replaces veiled. */
s32 ShopCategory_getStatus(ShopCategory *self)
{
    s32 best = STOCK_VEILED;
    for (u32 i = 0; LIKELY_DONE(i < self->series.size()); i++) {
        s32 status = ShopSeries_getStatus(&self->series[i]);
        if (status == STOCK_SOLD_OUT) {
            if (best == STOCK_VEILED)
                best = STOCK_SOLD_OUT;
        } else if (best < status || best == STOCK_SOLD_OUT) {
            best = status;
        }
    }
    return best;
}

/* A series that is copied into the list and then thrown away. */
struct NewSeries : ShopSeries {
    NewSeries(s32 code_)
    {
        code = code_;
        items.first = 0;
        items.last = 0;
        items.limit = 0;
    }
    ~NewSeries()
    {
        shopItems_destroyRange(items.first, items.last, LibraryTag());
        shopItemVector_destruct_base(&items);
    }
};

/* Adds a row of the file to the series that it names; the first thing of a series makes it. */
void ShopCategory_add(ShopCategory *self, const ShopItemRow *row, s32 number)
{
    s32 code = shop_codeFromText(row->series);
    for (u32 i = 0; LIKELY_DONE(i < self->series.size()); i++) {
        ShopSeries *series = &self->series[i];
        if (series->code == code) {
            ShopStockItem item;
            ShopStockItem_construct(&item, row, number);
            ShopSeries_add(series, item);
            return;
        }
    }
    {
        ShopVector<ShopSeries> *list = &self->series;
        NewSeries added(code);
        /* matching device: room for the temporary allocator of the vector. */
        s32 allocator[2];
        if (self->series.last != self->series.limit) {
            ShopSeries *place = self->series.last;
            if (place)
                ShopSeries_copy(place, &added);
            self->series.last++;
        } else {
            shopSeriesList_insert(list, self->series.end(), added);
        }
    }
    ShopSeries *series = self->series.last - 1;
    ShopStockItem item;
    ShopStockItem_construct(&item, row, number);
    ShopSeries_add(series, item);
}

/* Takes a thing out of one of the series that have something for sale; each of these series has the same chance. */
bool ShopCategory_takeRandomItem(ShopCategory *self, ShopItem *item)
{
    ShopVector<s32> forSale;
    /* matching device: room for the temporary allocator of the vector. */
    s32 allocator[4];
    forSale.first = 0;
    forSale.last = 0;
    forSale.limit = 0;
    for (u32 i = 0; LIKELY_DONE(i < self->series.size()); i++) {
        if (ShopSeries_getStatus(&self->series[i]) == STOCK_FOR_SALE) {
            s32 index = i;
            std_vector_s32_push_back(&forSale, &index);
        }
    }
    if (forSale.first == forSale.last) {
        std_vector_s32_deallocate(forSale.first, forSale.limit - forSale.first);
        return 0;
    }
    s32 chosen = forSale[Random_int(gameRandom, 0, forSale.last - forSale.first)];
    bool taken = ShopSeries_takeRandomItem(&self->series[chosen], item);
    std_vector_s32_deallocate(forSale.first, forSale.limit - forSale.first);
    return taken;
}

/* The same for a category. */
struct NewCategory : ShopCategory {
    NewCategory(s32 code_)
    {
        code = code_;
        series.first = 0;
        series.last = 0;
        series.limit = 0;
    }
    ~NewCategory()
    {
        shopSeriesList_destroyRange(series.first, series.last, LibraryTag());
        shopSeriesVector_destruct_base(&series);
    }
};

/* Adds a row of the file to the category and the series that it names. */
void shopCategories_add(ShopCategories *self, const ShopItemRow *row, s32 number)
{
    s32 code = shop_codeFromText(row->category);
    for (u32 i = 0; LIKELY_DONE(i < self->size()); i++) {
        ShopCategory *category = &(*self)[i];
        if (category->code == code) {
            ShopCategory_add(category, row, number);
            return;
        }
    }
    {
        NewCategory added(code);
        /* matching device: room for the temporary allocator of the vector. */
        s32 allocator[2];
        if (self->last != self->limit) {
            ShopCategory *place = self->last;
            if (place)
                ShopCategory_copy(place, &added);
            ++self->last;
        } else {
            shopCategoryList_insert(self, self->end(), added);
        }
    }
    ShopCategory_add(self->last - 1, row, number);
}

static inline void constructItem(ShopStockItem *self, const ShopItemRow *row, s32 number)
{
    self->number = number;
    strncpy(self->name, row->name, sizeof(self->name));
    self->saleCondition = row->saleCondition;
    self->noticeCondition = row->noticeCondition;
    self->unknown_10[0] = row->unknown_20[0];
    self->unknown_10[1] = row->unknown_20[1];
    self->unknown_10[2] = row->unknown_20[2];
    self->rank = row->rank;
}

void ShopStockItem_construct_base(ShopStockItem *self, const ShopItemRow *row, s32 number)
{
    constructItem(self, row, number);
}

void ShopStockItem_construct(ShopStockItem *self, const ShopItemRow *row, s32 number)
{
    constructItem(self, row, number);
}

s32 shopCategories_getStatus(ShopCategories *self, const char *category)
{
    s32 code = shop_codeFromText(category);
    for (u32 i = 0; LIKELY_DONE(i < self->size()); i++) {
        if ((*self)[i].code == code)
            return ShopCategory_getStatus(&(*self)[i]);
    }
    return STOCK_UNKNOWN_CATEGORY;
}

/* Adds all rows of the file. The number of a thing is its place in the file. */
void shopCategories_addAll(ShopCategories *self, const ShopItemRow *row)
{
    for (s32 i = 0; row->name[0] != 0; i++) {
        shopCategories_add(self, row, i);
        row++;
    }
}

bool shopCategories_takeRandomItem(ShopCategories *self, const char *category, ShopItem *item)
{
    s32 code = shop_codeFromText(category);
    for (u32 i = 0; LIKELY_DONE(i < self->size()); i++) {
        if ((*self)[i].code == code)
            return ShopCategory_takeRandomItem(&(*self)[i], item);
    }
    return 0;
}

void ShopStock_construct_base(ShopStock *self)
{
    MonkeyCounts counts;
    /* matching device: room for the temporary allocator of the vector. */
    s32 allocator[4];
    MonkeyCounts_construct(&counts);
    shop_monkeysCaught = MonkeyCounts_getCaught(&counts, -1);
    ShopCategories *categories = (ShopCategories *)_Znwj(sizeof(ShopCategories));
    self->categories = categories;
    categories->last = 0;
    categories->limit = 0;
    categories->first = 0;
}

void ShopStock_construct(ShopStock *self)
{
    MonkeyCounts counts;
    s32 allocator[4];
    MonkeyCounts_construct(&counts);
    shop_monkeysCaught = MonkeyCounts_getCaught(&counts, -1);
    ShopCategories *categories = (ShopCategories *)_Znwj(sizeof(ShopCategories));
    shopCategoryStorage_construct(categories, allocator);
    shopCategoryAllocator_destruct(allocator);
    self->categories = categories;
}

static inline void destroyStock(ShopStock *self)
{
    ShopCategories *categories = self->categories;
    if (categories) {
        shopCategoryList_destruct(categories);
        _ZdlPv(categories);
    }
}

void ShopStock_destruct_base(ShopStock *self)
{
    destroyStock(self);
}

void ShopStock_destruct(ShopStock *self)
{
    destroyStock(self);
}

s32 ShopStock_getStatus(ShopStock *self, const char *category)
{
    return shopCategories_getStatus(self->categories, category);
}

bool ShopStock_takeRandomItem(ShopStock *self, const char *category, ShopItem *item)
{
    return shopCategories_takeRandomItem(self->categories, category, item);
}

/* The walk over the finished stock does nothing: probably it wrote a list for the developers. */
void ShopStock_load(ShopStock *self, const ShopItemRow *rows)
{
    u32 i = 0;
    shopCategories_addAll(self->categories, rows);
    ShopCategories *categories = self->categories;
    for (; LIKELY_DONE(i < categories->size()); i++)
        ShopCategory_visitItems(&(*categories)[i]);
}

/* ---- The pictures of the hobby shop ---------------------------------------------------------------------------------- */

/* The textures of a picture for as long as something is done with them. */
struct PictureTextures : TextureSet {
    PictureTextures(void *data) { ArchiveReader_construct(this, data); }
    ~PictureTextures() { ArchiveReader_destruct(this); }
    void unload() { ArchiveReader_removeResources(this); }
};

/* The allocator of a vector: it has no members, but each one gets a place on the stack. */
struct NoAllocator {
    NoAllocator() {}
    NoAllocator(const NoAllocator &) {}
    ~NoAllocator() {}
};

static inline s32 *emptyStorage(const NoAllocator &) { return 0; }

/* An iterator of a vector of numbers. */
struct NumberIterator {
    s32 *at;

    explicit NumberIterator(s32 *const &place) : at(place) {}
    s32 *const &base() const { return at; }
    s32 &operator*() const { return *at; }
    NumberIterator &operator++() { ++at; return *this; }
    NumberIterator operator++(int) { NumberIterator old = *this; ++at; return old; }
};

static inline bool operator!=(const NumberIterator &a, const NumberIterator &b) { return a.base() != b.base(); }

bool ShopPictureArchive_isLoaded(ShopPictureArchive *self, s32 number);
bool ShopPictureArchive_isRequested(ShopPictureArchive *self, s32 number);
void ShopPictureArchive_removeRequest(ShopPictureArchive *self, s32 number);
void ShopPictureArchive_removeLoaded(ShopPictureArchive *self, s32 number);
s32 *intVector_erase(ShopVector<s32> *self, s32 *place);

static inline void openArchive(ShopPictureArchive *self)
{
    self->requested.first = emptyStorage(NoAllocator());
    self->requested.last = 0;
    self->requested.limit = 0;
    self->loaded.first = emptyStorage(NoAllocator());
    self->loaded.last = 0;
    self->loaded.limit = 0;
    FileArchives *archives = fileReader();
    self->file = FileReader_openChunkFile(archives, "/etc/shop/itemdata.bin", FileReader_getDefaultAllocator(archives), 0x40, -1, -1);
    self->state = ShopPictureArchive::OPENS;
}

void ShopPictureArchive_construct_base(ShopPictureArchive *self)
{
    openArchive(self);
}

void ShopPictureArchive_construct(ShopPictureArchive *self)
{
    openArchive(self);
}

/* Takes back what is on its way, frees what is loaded, and closes the archive. */
static inline __attribute__((always_inline)) void closeArchive(ShopPictureArchive *self)
{
    FileArchives *archives = fileReader();
    for (NumberIterator i(self->requested.first); i != NumberIterator(self->requested.last); ++i)
        FileReader_releaseChunk(archives, self->file, *i);
    for (NumberIterator i(self->loaded.first); i != NumberIterator(self->loaded.last); ++i) {
        PictureTextures textures(FileReader_getChunk(archives, self->file, *i));
        textures.unload();
        FileReader_releaseChunk(archives, self->file, *i);
    }
    FileReader_closeChunkFile(archives, self->file);
    std_vector_s32_deallocate(self->loaded.first, self->loaded.limit - self->loaded.first);
    s32 *requested = self->requested.first;
    std_vector_s32_deallocate(requested, self->requested.limit - requested);
}

void ShopPictureArchive_destruct_base(ShopPictureArchive *self)
{
    closeArchive(self);
}

void ShopPictureArchive_destruct(ShopPictureArchive *self)
{
    closeArchive(self);
}

/*
 * Every frame while the hobby shop is open. First it waits for the table of contents of the archive and reads it; from then on
 * it looks which pictures have arrived, uploads their textures and moves their numbers to the list of the loaded ones.
 *
 * The number is taken out of the list before it is read. If two pictures are on their way, the wrong one is entered as loaded;
 * the shop asks for one at a time.
 */
void ShopPictureArchive_update(ShopPictureArchive *self)
{
    FileArchives *archives = fileReader();
    switch (self->state) {
    case ShopPictureArchive::OPENS:
        if (FileReader_updateChunkFiles(archives, 0)) {
            ArchiveContents *contents = FileReader_getChunkFileHead(archives, self->file);
            if (contents) {
                FileReader_setChunkSize(archives, self->file, contents->place, 1, contents->size);
                self->state = ShopPictureArchive::IS_OPEN;
            }
        }
        break;
    case ShopPictureArchive::IS_OPEN: {
        FileArchives *archives = fileReader();
        NumberIterator i(self->requested.first);
        while (i != NumberIterator(self->requested.last)) {
            void *data = FileReader_getChunk(archives, self->file, *i);
            if (data) {
                s32 *next = i.at + 1;
                if (next != self->requested.last)
                    memmove(i.at, next, (u8 *)self->requested.last - (u8 *)next);
                self->requested.last--;
                std_vector_s32_push_back(&self->loaded, i.at);
                TextureSet textures;
                ArchiveReader_construct(&textures, data);
                ArchiveReader_addResources(&textures);
                ArchiveReader_destruct(&textures);
            } else {
                ++i;
            }
        }
        break;
    }
    }
}

static inline void constructPictures(ShopPictures *self)
{
    ShopPictureArchive *archive = (ShopPictureArchive *)_Znwj(sizeof(ShopPictureArchive));
    ShopPictureArchive_construct(archive);
    self->archive = archive;
}

void ShopPictures_construct_base(ShopPictures *self)
{
    constructPictures(self);
}

void ShopPictures_construct(ShopPictures *self)
{
    constructPictures(self);
}

static inline void destroyPictures(ShopPictures *self)
{
    ShopPictureArchive *archive = self->archive;
    if (archive) {
        ShopPictureArchive_destruct(archive);
        _ZdlPv(archive);
    }
}

void ShopPictures_destruct_base(ShopPictures *self)
{
    destroyPictures(self);
}

void ShopPictures_destruct(ShopPictures *self)
{
    destroyPictures(self);
}

void ShopPictures_update(ShopPictures *self)
{
    ShopPictureArchive_update(self->archive);
}

/* Does nothing if the picture is there already or on its way. */
void ShopPictures_request(ShopPictures *self, s32 number)
{
    ShopPictureArchive *archive = self->archive;
    if (ShopPictureArchive_isLoaded(archive, number))
        return;
    if (ShopPictureArchive_isRequested(archive, number))
        return;
    FileReader_requestChunk(fileReader(), archive->file, number);
    std_vector_s32_push_back(&archive->requested, &number);
}

/* Also takes back a request for a picture that has not arrived yet. */
void ShopPictures_free(ShopPictures *self, s32 number)
{
    ShopPictureArchive *archive = self->archive;
    FileArchives *archives = fileReader();
    ShopPictureArchive_removeRequest(archive, number);
    if (ShopPictureArchive_isLoaded(archive, number)) {
        ShopPictureArchive_removeLoaded(archive, number);
        TextureSet textures;
        ArchiveReader_construct(&textures, FileReader_getChunk(archives, archive->file, number));
        ArchiveReader_removeResources(&textures);
        ArchiveReader_destruct(&textures);
    }
    FileReader_releaseChunk(archives, archive->file, number);
}

void *ShopPictures_getData(ShopPictures *self, s32 number)
{
    ShopPictureArchive *archive = self->archive;
    return FileReader_getChunk(fileReader(), archive->file, number);
}

bool ShopPictures_isLoaded(ShopPictures *self, s32 number)
{
    return ShopPictureArchive_isLoaded(self->archive, number);
}

/* ---- Inline functions ------------------------------------------------------------------------------------------------ */

/*
 * The functions of the vectors, as the library of the compiler makes them for each type. The longer ones are in the folder shop
 * and, for the vectors in vectors, in src/lib/libstdcxx-3.2 (shopSeriesList_assign and others).
 */

/* A category as the library sees it: its destructor destroys the series, that of the base class frees their memory. */
struct SeriesMemory : ShopCategory {
    static void free(ShopSeries *memory, u32 count) { shopSeriesList_free(memory, count); }
    ~SeriesMemory() { free(series.first, series.limit - series.first); }
};

struct StoredCategory : SeriesMemory {
    ~StoredCategory() { shopSeriesList_destroyRange(series.first, series.last, LibraryTag()); }
};

struct CategoryMemory : ShopCategories {
    static void freeMemory(ShopCategory *memory, u32 count)
    {
        if (count != 0)
            free(memory);
    }
    ~CategoryMemory() { freeMemory(first, limit - first); }
};

struct StoredCategories : CategoryMemory {
    static void destroyEach(ShopCategory *place, ShopCategory *end, LibraryTag)
    {
        for (; place != end; ++place)
            ShopCategory_destroy(place);
    }
    static void destroy(ShopCategory *place, ShopCategory *end) { destroyEach(place, end, LibraryTag()); }
    ~StoredCategories() { destroy(first, last); }
};

/* std::fill */
void intVector_fillRange(NumberIterator first, NumberIterator last, const s32 &value)
{
    for (; first != last; ++first)
        *first = value;
}

/* std::fill_n. Returns the end. */
s32 *intVector_fillCount(s32 *place, u32 count, const s32 *value)
{
    for (; count != 0; count--)
        *place++ = *value;
    return place;
}

/* The same for memory that is not used yet. */
s32 *intVector_fillNew(s32 *place, u32 count, const s32 *value)
{
    for (; count != 0; --count, ++place)
        *place = *value;
    return place;
}

void ShopCategory_destroy(ShopCategory *self)
{
    ((StoredCategory *)self)->~StoredCategory();
}

/* Goes over all things and does nothing with them. */
void ShopCategory_visitItems(ShopCategory *self)
{
    for (u32 i = 0; LIKELY_DONE(i < self->series.size()); ++i) {
        ShopSeries &series = self->series[i];
        for (u32 j = 0; j < series.items.size(); ++j) {
        }
    }
}

void shopItemAllocator_destruct(void *)
{
}

void shopItemStorage_construct(ShopVector<ShopStockItem> *self, const void *)
{
    self->first = 0;
    self->last = 0;
    self->limit = 0;
}

void shopItemVector_destruct_base(ShopVector<ShopStockItem> *self)
{
    ShopStockItem *memory = self->first;
    if (self->limit - memory != 0)
        free(memory);
}

void shopItems_free(ShopStockItem *items, u32 count)
{
    if (count != 0)
        free(items);
}

/* The things need no destructor. */
void shopItems_destroyRange(ShopStockItem *first, ShopStockItem *last, LibraryTag)
{
    for (; first != last; ++first) {
    }
}

void shopSeriesAllocator_destruct(void *)
{
}

void shopSeriesStorage_construct(ShopVector<ShopSeries> *self, const void *)
{
    self->first = 0;
    self->last = 0;
    self->limit = 0;
}

void shopSeriesVector_destruct_base(ShopVector<ShopSeries> *self)
{
    ShopSeries *memory = self->first;
    if (self->limit - memory != 0)
        free(memory);
}

void shopSeriesList_free(ShopSeries *series, u32 count)
{
    if (count != 0)
        free(series);
}

void shopSeriesList_destroyRange(ShopSeries *first, ShopSeries *last, LibraryTag)
{
    for (; first != last; ++first)
        ShopSeries_destroy(first);
}

void shopCategoryAllocator_destruct(void *)
{
}

void shopCategoryStorage_construct(ShopCategories *self, const void *)
{
    self->first = 0;
    self->last = 0;
    self->limit = 0;
}

void shopCategoryList_destruct(ShopCategories *self)
{
    ((StoredCategories *)self)->~StoredCategories();
}

bool ShopPictureArchive_isLoaded(ShopPictureArchive *self, s32 number)
{
    for (u32 i = 0; LIKELY_DONE(i < self->loaded.size()); ++i) {
        if (self->loaded[i] == number)
            return true;
    }
    return false;
}

bool ShopPictureArchive_isRequested(ShopPictureArchive *self, s32 number)
{
    for (u32 i = 0; LIKELY_DONE(i < self->requested.size()); ++i) {
        if (self->requested[i] == number)
            return true;
    }
    return false;
}

/* Takes a number out of a list, if it is there. */
static inline __attribute__((always_inline)) void removeNumber(ShopVector<s32> *numbers, s32 number)
{
    NumberIterator end(numbers->last);
    for (NumberIterator i(numbers->first); i != end; i++) {
        if (*i == number) {
            intVector_erase(numbers, i.at);
            return;
        }
    }
    /* matching device: the end stays in its register up to here. */
    asm("" : "+r"(end));
}

void ShopPictureArchive_removeRequest(ShopPictureArchive *self, s32 number)
{
    removeNumber(&self->requested, number);
}

void ShopPictureArchive_removeLoaded(ShopPictureArchive *self, s32 number)
{
    removeNumber(&self->loaded, number);
}

/* std::vector::erase. Returns the place, where the next number is now. */
s32 *intVector_erase(ShopVector<s32> *self, s32 *place)
{
    s32 *next = place + 1;
    if (next != self->last)
        memmove(place, next, (u8 *)self->last - (u8 *)next);
    self->last--;
    return place;
}

/* Memory for so many things, none of them made yet. */
void shopItemVector_construct_base(ShopVector<ShopStockItem> *self, u32 count, const void *)
{
    self->first = 0;
    self->last = 0;
    self->limit = 0;
    ShopStockItem *memory;
    if (count != 0)
        memory = (ShopStockItem *)allocate(count * sizeof(ShopStockItem));
    else
        memory = 0;
    self->first = memory;
    self->last = memory;
    self->limit = memory + count;
}

void shopSeriesVector_construct_base(ShopVector<ShopSeries> *self, u32 count, const void *)
{
    self->first = 0;
    self->last = 0;
    self->limit = 0;
    ShopSeries *memory;
    if (count != 0)
        memory = (ShopSeries *)allocate(count * sizeof(ShopSeries));
    else
        memory = 0;
    self->first = memory;
    self->last = memory;
    self->limit = memory + count;
}

}
