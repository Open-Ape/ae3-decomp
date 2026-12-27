#include "common.h"

/* Adds one page of texture ids to a group. Names are guesses from the callees: TexDb_getPages returns the buffer size
   of a texture, so the sum is the size of the page. */

/* The parts of libstdc++'s std::vector used here; the iterator classes matter for the generated loops. */
template <typename T> struct Iterator {
    T *current;

    explicit Iterator(T *const &p) : current(p) {}
    T *const &base() const { return current; }
    T &operator*() const { return *current; }
    Iterator operator+(const s32 &n) const { return Iterator(current + n); }
};

template <typename T> inline s32 operator-(const Iterator<T> &a, const Iterator<T> &b) {
    return a.base() - b.base();
}

template <typename T> struct Vector {
    T *first;
    T *last;
    T *capacity;

    Iterator<T> begin() { return Iterator<T>(first); }
    Iterator<const T> begin() const { return Iterator<const T>(first); }
    Iterator<const T> end() const { return Iterator<const T>(last); }
    u32 size() const { return u32(end() - begin()); }
    T &operator[](u32 i) { return *(begin() + i); }
};

struct Allocator {
    u8 pad0[16];

    Allocator() {}
};

struct Page : Vector<s32> {
    s32 unkC;
    f32 order;
    s32 index;
};

struct PageGroup : Vector<Page> {
    u8 padC[0x10];
    s32 measured;
};

struct TextureTable;

extern "C" {
/* matching device: the caller passes the allocator the constructor ignores (its definition takes one argument). */
void vector_construct_DrawListTexture(void *vector, const Allocator &allocator);
void vector_pushBack_DrawListTexture(void *vector, const s32 &value);           /* push_back */
void vector_pushBack_DrawListGroup(void *vector, const Page &value);          /* push_back */
void vector_destruct_base_DrawListTexture(void *vector);                             /* destructor */
TextureTable *getTexDb();
s32 TexDb_getPages(TextureTable *table, s32 id);

/* Adds the textures as one group, which is loaded together; a later group is drawn before the earlier ones and so lies
 * under them. */
void DrawList_addTextureGroup(PageGroup *group, const s32 *ids, s32 count) {
    Page page;

    vector_construct_DrawListTexture(&page, Allocator());
    page.unkC = 0;
    page.order = 0.0f;
    page.index = -1;
    for (s32 i = 0; i < count; i++) {
        s32 id = ids[i];
        if (id < 0x800) {
            vector_pushBack_DrawListTexture(&page, s32(id));
        }
    }

    page.order = -(f32)group->size();
    vector_pushBack_DrawListGroup(group, page);

    if (group->measured == 0) {
        TextureTable *table = getTexDb();
        s32 size = 0;

        for (u32 i = 0; i < page.size(); i++) {
            size += TexDb_getPages(table, page[i]);
        }
        if (size > 0x80) {
            /* The game walks the ids of a page that is too large; the body of the loop is gone. */
            for (u32 i = 0; i < page.size(); i++) {
            }
        }
        group->measured++;
    }
    vector_destruct_base_DrawListTexture(&page);
}
}
