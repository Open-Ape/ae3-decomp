/* Loads the files of the shop and makes a panel for each of the goods. See shop_menu.cpp. */
#include "game/menus/shop_menu_internal.h"

/* A compressed archive of files; the loop below goes over all files in it. */
struct FileList {
    void *entries;
};

/* The files with one extension in an archive. */
struct ArchiveSearch {
    void *found;
};

struct ArchiveEntry {
    const char *name;
    s32 pad04;
    s32 data;
    s32 size;
};

extern "C" {
void FileList_construct(FileList *);                         /* constructor, destructor */
void FileList_destruct(FileList *);
s32 FileList_atEnd(FileList *);                          /* there are no more */
s32 FileList_getSize(FileList *);                          /* size of the present file */
const char *FileList_getName(FileList *);                  /* its name */
void FileList_next(FileList *);                         /* goes to the next one */
s32 FileList_getData(FileList *);                          /* its data */
/* matching device: void, although the function returns a value. */
void FileReader_free(FileManager **, const char *path);   /* frees a file */
s32 FileReader_listDirectory(FileManager **, FileList *, const char *folder, const char *extension);
void FileReader_endPreload(FileManager **);
void PackageSection_construct(ArchiveSearch *);                    /* constructor, destructor */
void PackageSection_destruct(ArchiveSearch *);
s32 PackageSection_getCount(ArchiveSearch *);                     /* how many were found */
ArchiveEntry *PackageSection_getEntry(ArchiveSearch *, s32);
void PackageReader_getSection(Archive *, const char *extension, ArchiveSearch *);
void PackageReader_addResources(Archive *);                          /* gives the textures in it to the library */
/* matching device: void, although the function returns a value. */
void spriteLayers_create(s32 layer, s32 textures, s32 sprites);
void text_addFile(s32 data, s32 size, const char *name, s32);  /* adds a file of texts */
void Layout_visitPictures(UiLayout *);                         /* starts to load its textures (probably) */
/* matching device: the data is a second argument here. */
void ShopStock_load(ShopStock **, s32 data);             /* reads items.bin */
AnimatedLayout *addLayout(LayoutSet *, const simd::Octaword *name, s32 data, s32 layer) asm("LayoutSet_add");
s32 strcmp(const char *, const char *);
void *malloc(u32);
void *malloc_alloc_oom_malloc(u32);                               /* what operator new does when there is no memory */

/* matching device: with a tag of the library as a fourth argument. */
ShopGoodsPanel *copyToNew(ShopGoodsPanel *first, ShopGoodsPanel *last, ShopGoodsPanel *to, s32 tag) asm("shopGoodsPanels_copyToNew");
/* matching device: the count without a sign. */
void freePanels(ShopGoodsPanel *panels, u32 count) asm("shopGoodsPanels_free");
void shopGoodsPanels_insert(ShopGoodsPanels *, ShopGoodsPanel *place, const ShopGoodsPanel &);
}

/* Makes an object in memory that is there already. */
inline void *operator new(__SIZE_TYPE__, void *place) throw() { return place; }

/* reserve and push_back of std::vector, written out. */
static inline void *allocate(u32 size)
{
    void *memory = malloc(size);
    if (memory == 0)
        memory = malloc_alloc_oom_malloc(size);
    return memory;
}

static inline ShopGoodsPanel *allocatePanels(u32 count)
{
    return count != 0 ? (ShopGoodsPanel *)allocate(count * sizeof(ShopGoodsPanel)) : 0;
}

static inline ShopGoodsPanel *copyPanels(u32 count, ShopGoodsPanel *first, ShopGoodsPanel *last)
{
    ShopGoodsPanel *memory = allocatePanels(count);
    copyToNew(first, last, memory, 0);
    return memory;
}

template <class T> static inline void destroy(T *first, T *last)
{
    for (; first != last; ++first)
        first->~T();
}

static inline void reserve(ShopGoodsPanels *panels, u32 count)
{
    if (u32(panels->limit - panels->first) < count) {
        const u32 size = u32(panels->last - panels->first);
        ShopGoodsPanel *memory = copyPanels(count, panels->first, panels->last);
        destroy(panels->first, panels->last);
        freePanels(panels->first, panels->limit - panels->first);
        panels->first = memory;
        panels->last = memory + size;
        panels->limit = panels->first + count;
    }
}

static inline void push_back(ShopGoodsPanels *panels, const ShopGoodsPanel &panel)
{
    if (panels->last != panels->limit) {
        new ((void *)panels->last) ShopGoodsPanel(panel);
        ++panels->last;
    } else {
        shopGoodsPanels_insert(panels, panels->last, panel);
    }
}

/* These close themselves at the end of the function. */
struct OpenFileList {
    FileList list;
    OpenFileList() { FileList_construct(&list); }
    ~OpenFileList() { FileList_destruct(&list); }
};

struct OpenArchive {
    Archive archive;
    OpenArchive(s32 data) { PackageReader_construct(&archive, data); }
    ~OpenArchive() { PackageReader_destruct(&archive); }
};

struct OpenSearch {
    ArchiveSearch search;
    OpenSearch() { PackageSection_construct(&search); }
    ~OpenSearch() { PackageSection_destruct(&search); }
};

/* Loads the stock and the texts, and makes all layouts of the shop. The layout "ui_shop_goods" is made once for each of the goods,
 * under the name of the goods. All of them are hidden until ShopMenu_showLayouts.
 * matching device: this file is compiled with -fforce-addr. */
extern "C" void ShopMenu_load(ShopMenu *self, const ShopGoods *goods, s32 count)
{
    self->goods = goods;
    self->goodsCount = count;
    spriteLayers_create(SHOP_LAYER, 24, 32);
    FileManager **files = fileReader();
    FileReader_endPreload(files);
    ShopStock_load(&self->stock, FileReader_load(files, "/etc/shop/items.bin.sz", FileReader_getDefaultAllocator(files), 0));
    FileReader_free(files, "/etc/shop/items.bin");
    FileReader_load(files, "/etc/shop/itemtext.bin.sz", FileReader_getDefaultAllocator(files), 0);
    FileReader_load(files, "/etc/shop/shop_text.bin.sz", FileReader_getDefaultAllocator(files), 0);

    /* all files of texts in the folder */
    OpenFileList texts;
    FileReader_listDirectory(files, &texts.list, "/etc/shop", "bin");
    while (!(bool)FileList_atEnd(&texts.list)) {
        s32 data = FileList_getData(&texts.list);
        s32 size = FileList_getSize(&texts.list);
        text_addFile(data, size, FileList_getName(&texts.list), 2);
        FileList_next(&texts.list);
    }

    OpenArchive pack(FileReader_load(files, "/etc/shop/ui_shop.pck.sz", FileReader_getDefaultAllocator(files), 0));
    PackageReader_addResources(&pack.archive);
    OpenSearch found;
    PackageReader_getSection(&pack.archive, "uis", &found.search);
    for (s32 i = 0; i < PackageSection_getCount(&found.search); ++i) {
        if (!strcmp(PackageSection_getEntry(&found.search, i)->name, "ui_shop_goods")) {
            s32 data = PackageSection_getEntry(&found.search, i)->data;
            reserve(&self->panels, self->goodsCount);
            for (s32 j = 0; j < self->goodsCount; ++j) {
                simd::Octaword name;
                makeName(&name, goods[j].name);
                addLayout(&self->layouts, &name, data, SHOP_LAYER);
                AnimatedLayout *layout = LayoutSet_find(&self->layouts, name);
                AnimatedLayout_show(layout, false);
                push_back(&self->panels, ShopGoodsPanel(layout, SHOP_VEILED, goods[j].price));
                if (j == 0)
                    Layout_visitPictures(layout->layout);
            }
        } else {
            simd::Octaword name;
            makeName(&name, PackageSection_getEntry(&found.search, i)->name);
            AnimatedLayout *layout = addLayout(&self->layouts, &name, PackageSection_getEntry(&found.search, i)->data, SHOP_LAYER);
            Layout_visitPictures(layout->layout);
            AnimatedLayout_show(layout, false);
        }
    }
}
