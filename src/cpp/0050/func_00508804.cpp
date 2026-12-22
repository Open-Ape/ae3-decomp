#include "common.h"

/* Adds one page of texture ids to a group. Names are guesses from the callees: func_0028A700 returns the buffer size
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
void func_005094A4(void *vector, const Allocator &allocator);
void func_00508FB8(void *vector, const s32 &value);           /* push_back */
void func_00509010(void *vector, const Page &value);          /* push_back */
void func_005090EC(void *vector);                             /* destructor */
TextureTable *func_0028A31C();
s32 func_0028A700(TextureTable *table, s32 id);

void func_00508804(PageGroup *group, const s32 *ids, s32 count) {
    Page page;

    func_005094A4(&page, Allocator());
    page.unkC = 0;
    page.order = 0.0f;
    page.index = -1;
    for (s32 i = 0; i < count; i++) {
        s32 id = ids[i];
        if (id < 0x800) {
            func_00508FB8(&page, s32(id));
        }
    }

    page.order = -(f32)group->size();
    func_00509010(group, page);

    if (group->measured == 0) {
        TextureTable *table = func_0028A31C();
        s32 size = 0;

        for (u32 i = 0; i < page.size(); i++) {
            size += func_0028A700(table, page[i]);
        }
        if (size > 0x80) {
            /* The game walks the ids of a page that is too large; the body of the loop is gone. */
            for (u32 i = 0; i < page.size(); i++) {
            }
        }
        group->measured++;
    }
    func_005090EC(&page);
}
}
