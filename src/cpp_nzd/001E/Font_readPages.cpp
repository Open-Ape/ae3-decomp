typedef unsigned int size_t;
typedef int s32;
typedef unsigned char u8;
inline void *operator new(size_t, void *p) throw() { return p; }

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
};

struct Elem {
    u8 *p;
    s32 b;
    Elem(u8 *p_, s32 b_) : p(p_), b(b_) {}
};
struct Entry {
    s32 off;
    s32 b;
};
typedef __normal_iterator<Elem *> iterator;

struct vector;
extern "C" void FontPageVector_insert(vector *v, iterator __position, const Elem &__x);

struct vector {
    Elem *_M_start;
    Elem *_M_finish;
    Elem *_M_end_of_storage;
    iterator end() { return iterator(_M_finish); }
    void push_back(const Elem &__x) {
        if (_M_finish != _M_end_of_storage) {
            new (_M_finish) Elem(__x);
            ++_M_finish;
        } else
            FontPageVector_insert(this, end(), __x);
    }
};

struct Hdr {
    u8 pad0[0x30];
    s32 x30;
    s32 x34;
    u8 pad38[8];
    s32 x40;
    s32 x44;
    s32 x48;
};

struct Obj {
    s32 x0;
    s32 n;
    s32 w;
    s32 h;
    vector v;
#ifdef VERSION_SCPS_15096
    u8 pad1C[8];
#else
    u8 pad1C[0xC];
#endif
    Hdr *hdr;
};

extern "C" {
u8 *Font_getPageData(Obj *o);
Entry *Font_getPageTable(Obj *o);
}

/* Works out how many letters a page has and enters all pages of a font file that has just been loaded. */
extern "C" void Font_readPages(Obj *self)
{
    u8 *base = Font_getPageData(self);
    Entry *e = Font_getPageTable(self);
    Hdr *h = self->hdr;
    s32 i;
    s32 w = h->x40 / h->x30;
    s32 hh = h->x44 / h->x34;
    self->w = w;
    self->h = hh;
    self->n = w * hh;
    for (i = 0; i < self->hdr->x48; i++, e++) {
        vector *v = &self->v;
        Elem tmp(base + e->off, e->b);
        Elem *f = self->v._M_finish;
        if (f != self->v._M_end_of_storage) {
            new (f) Elem(tmp);
            self->v._M_finish = f + 1;
        } else
            FontPageVector_insert(v, iterator(f), tmp);
    }
}
