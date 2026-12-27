// PathSequenceReader_storeSequence: closes the recording under the owner's key. Every timed entry takes the time of the entry after it and
// the last one gets the largest float, so it never ends; the three lists are then copied into a new data block, the
// block is registered under the key and the lists are emptied.
#include "common.h"

/* The list elements are 48, 80 and 48 bytes; only the first one's time is read here. */
struct Entry { u8 pad[40]; f32 time; u32 tail; };
struct Middle { u128 row[5]; };
struct Last { u128 row[3]; };

struct Data { u32 values[6]; };

extern "C" {
extern char D_00696C90[];
void PathSequenceData_construct(Data *, Entry *, s32, Middle *, s32, Last *, s32);
void NameMap_add(void *, void *, Data *);
Entry *vector_copy_PathSequenceSpan(Entry *, Entry *, Entry *, s32);
Middle *vector_copy_PathSequenceEffect(Middle *, Middle *, Middle *, s32);
Last *vector_copy_PathSequenceSound(Last *, Last *, Last *, s32);
void vector_destroyRange_PathSequenceSpan(Entry *, Entry *, s32);
void vector_destroyRange_PathSequenceEffect(Middle *, Middle *, s32);
void vector_destroyRange_PathSequenceSound(Last *, Last *, s32);
}

static inline Entry *copy(Entry *a, Entry *b, Entry *out) { return vector_copy_PathSequenceSpan(a, b, out, 0); }
static inline Middle *copy(Middle *a, Middle *b, Middle *out) { return vector_copy_PathSequenceEffect(a, b, out, 0); }
static inline Last *copy(Last *a, Last *b, Last *out) { return vector_copy_PathSequenceSound(a, b, out, 0); }
static inline void destroy(Entry *a, Entry *b) { vector_destroyRange_PathSequenceSpan(a, b, 0); }
static inline void destroy(Middle *a, Middle *b) { vector_destroyRange_PathSequenceEffect(a, b, 0); }
static inline void destroy(Last *a, Last *b) { vector_destroyRange_PathSequenceSound(a, b, 0); }

template<class T> struct Vector { T *first, *last, *limit; };

template<class T> static inline s32 count(T *first, T *last) { return last - first; }

/* matching device: expand the full-range erase in place so its fields stay relative to the owner. */
#define CLEAR(T, v) do { \
    T *to = (v).last; \
    T *from = (v).first; \
    T *tail = copy(to, to, from); \
    destroy(tail, (v).last); \
    (v).last = (T *)((u8 *)(v).last - (((u8 *)to - (u8 *)from) >> 4) * 16); \
} while (0)

struct Object {
    u8 pad[0x10];
    u128 key[2];
    Vector<Entry> a;
    Vector<Middle> b;
    Vector<Last> c;
};

static inline void insert(void *key, Data *data) { NameMap_add(D_00696C90, key, data); }

static inline Data *create(Object *p)
{
    Data *data = (Data *)operator new(sizeof(Data));
    PathSequenceData_construct(data, p->a.first, count(p->a.first, p->a.last), p->b.first, count(p->b.first, p->b.last),
                  p->c.first, count(p->c.first, p->c.last));
    return data;
}

extern "C" void PathSequenceReader_storeSequence(Object *p)
{
    /* matching device: the iterator occupies one aligned stack slot. */
    struct { Entry *ptr; u8 pad[12]; } it;
    it.ptr = p->a.first;
    Entry *begin = it.ptr;
    Entry *end = p->a.last;
    if (end - begin > 1) {
        Entry *stop = end;
        /* matching device: keep t4 out of the loop, so its cursor and its end get t3 and t2. */
        __asm__("" : "+r"(begin) : : "t4");
        /* Each entry takes the time of the one after it; the end pointer doubles as the next entry. */
        do {
            end = begin + 1;
            begin->time = end->time;
            begin = end;
        } while (stop - end > 1);
        it.ptr = end;
    }
    it.ptr->time = 3.4028235e38f;
    insert(p->key, create(p));
    CLEAR(Entry, p->a);
    CLEAR(Middle, p->b);
    CLEAR(Last, p->c);
}
