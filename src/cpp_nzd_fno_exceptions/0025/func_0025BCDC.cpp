// MonkeyDB constructor: reads the monkey descriptions into one array.
/* matching device: -mno-check-zero-division -fno-exceptions; the first keeps the node length from being folded, the second keeps
   the order of the stack temporaries. */
#include "common.h"

/* Description of one monkey, seven quadwords. */
struct Description { s128 words[7]; };

struct DescriptionDB { u32 count; Description *items; };

struct Allocator {
    Allocator() throw() {}
    Allocator(const Allocator &) throw() {}
    ~Allocator() throw() {}
};

struct Iterator;
extern "C" {
void func_0036C1F8(void *parser);
void func_0036C308(void *parser);
void func_0036C3B4(void *parser, const void *data, u32 size, s32 last);
void *func_0036EDAC(u32 size, const char *name, const char *function);
void func_0050CBB4(void *deque);
void func_0050CC08(void *deque, u32 count);
void func_0050D1E4(Iterator *self);
void func_0050D2AC(Iterator *self, Description **node);
void func_0050D1F8(Iterator *self, const Iterator *other);
void func_0050D21C(Iterator first, Iterator last, s32);
extern void *D_006AF430[];       /* virtual table of the reader */
extern const char D_006EBA78[];  /* MonkeyDB::MonkeyDB(const void*, unsigned int, MonkeyDB::ModeID) */
extern const char D_006EBAB8[];  /* MonkeyDescription */
}

/* Elements in one node of a deque. */
inline u32 nodeLength(u32 size) { return size < 512 ? 512 / size : 1; }

/* Deque iterator; a node holds four descriptions. */
struct Iterator {
    Description *cur, *first, *last;
    Description **node;

    Iterator() : cur(0), first(0), last(0), node(0) {}
    Iterator(s32) { func_0050D1E4(this); }
    Iterator(const Iterator &other) { func_0050D1F8(this, &other); }
    static u32 bufferSize() { return nodeLength(sizeof(Description)); }
    void setNode(Description **next) { func_0050D2AC(this, next); }
    Iterator &operator+=(s32 n)
    {
        s32 offset = n + (cur - first);
        if (offset >= 0 && offset < s32(bufferSize())) {
            cur += n;
        } else {
            s32 step = offset > 0 ? offset / s32(bufferSize()) : -s32((-offset - 1) / bufferSize()) - 1;
            setNode(node + step);
            cur = first + (offset - step * s32(bufferSize()));
        }
        return *this;
    }
    Iterator operator+(s32 n) const
    {
        Iterator moved = *this;
        Iterator &result = moved += n;
        return result;
    }
    Description &operator*() const { return *cur; }
    Description &operator[](s32 n) const { return *(*this + n); }
};

inline s32 operator-(const Iterator &x, const Iterator &y)
{
    return s32(Iterator::bufferSize()) * (x.node - y.node - 1) + (x.cur - x.first) + (y.last - y.cur);
}

inline void destroy(const Iterator &first, const Iterator &last) { func_0050D21C(first, last, 0); }

struct Deque {
    Description **map;
    u32 mapSize;
    Iterator start, finish;

    Deque(const Allocator &a = Allocator()) : map(0), mapSize(0), start(), finish(0) { func_0050CC08(this, 0); }
    ~Deque() { destroy(begin(), end()); func_0050CBB4(this); }
    const Iterator &startRef() const { return (const Iterator &)start; }
    const Iterator &finishRef() const { return (const Iterator &)finish; }
    Iterator begin() const { return startRef(); }
    Iterator end() const { return finishRef(); }
    u32 size() const { return finishRef() - startRef(); }
    Description &operator[](u32 n) { return startRef()[(s32)n]; }
};

/* Base of the reader, an XML parser. */
struct Parser {
    void **table;
    void *handle;
    Parser() { func_0036C1F8(this); }
    ~Parser() { func_0036C308(this); }
};

struct Reader : Parser {
    bool second; /* mode 2 */
    Deque list;
    Reader(bool mode) : second((table = D_006AF430, mode)) {}
    ~Reader() { table = D_006AF430; }
};

extern "C" void func_0025BCDC(DescriptionDB *self, const void *data, u32 size, s32 mode)
{
    self->items = 0;
    if (data) {
        Reader reader(mode == 2);
        func_0036C3B4(&reader, data, size, 1);
        u32 count = reader.list.size();
        if (count) {
            self->count = count;
            self->items = (Description *)func_0036EDAC(count * sizeof(Description), D_006EBAB8, D_006EBA78);
            for (u32 i = 0; i < reader.list.size(); i++)
                self->items[i] = reader.list[i];
        }
    }
}
