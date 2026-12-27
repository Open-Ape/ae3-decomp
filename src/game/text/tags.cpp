/*
 * The metrics of the letters and the handlers of tags; include/game/text/tags.h describes both. The inline functions of the
 * file stand at the end: a map with metrics for letters, and the vector of the handlers.
 */

#include "game/text/tags.h"
#include "name_compare.h"

typedef u16 LetterKey;

template <class V>
struct LetterEntry {
    const LetterKey key;
    V value;
    LetterEntry(const LetterKey &key, const V &value) : key(key), value(value) {}
};

/* A node of a tree of the library. The node without an entry is the end; its parent is the root, left the first and right
 * the last node. */
template <class V> struct LetterNode;

template <class V>
struct LetterLinks {
    s32 color;
    LetterNode<V> *parent, *left, *right;
};

template <class V>
struct LetterNode : LetterLinks<V> {
    LetterEntry<V> entry;
};

/* Says that a constructor is a call and not in place. */
struct Called {};

/* A place in a tree. */
template <class V>
struct LetterPlace {
    LetterLinks<V> *node;

    LetterPlace() {}
    LetterPlace(LetterNode<V> *node) { this->node = node; }
    LetterPlace(const LetterPlace &other) { node = other.node; }
    LetterPlace(LetterNode<V> *node, Called) { callConstruct(this, node); }
    LetterPlace(const LetterPlace &other, Called) { callCopy(this, &other); }
    LetterNode<V> *link() const { return (LetterNode<V> *)node; }
    LetterEntry<V> &operator*() const { return ((LetterNode<V> *)node)->entry; }
    LetterEntry<V> *operator->() const { return &((LetterNode<V> *)node)->entry; }
    bool operator==(const LetterPlace &other) const { return node == other.node; }
    bool operator!=(const LetterPlace &other) const { return node != other.node; }
};

struct KeyIsBefore { bool operator()(const LetterKey &a, const LetterKey &b) const { return a < b; } };

typedef LetterPlace<LetterMetrics *> MetricsPlace;
typedef LetterEntry<LetterMetrics *> MetricsEntry;
typedef LetterNode<LetterMetrics *> MetricsNode;
typedef LetterNode<f32> FactorNode;
typedef LetterPlace<f32> FactorPlace;
typedef LetterEntry<f32> FactorEntry;

/* The allocator of a tree; it has no data. */
template <class V>
struct NodeAllocator {
    NodeAllocator() throw() {}
} __attribute__((aligned(16)));

/* std::map<u16, V>, a tree. */
template <class V>
struct LetterTree {
    LetterNode<V> *head;            /* the end */
    u32 count;
    KeyIsBefore isBefore;

    LetterTree(Called) {}
    LetterTree(const KeyIsBefore &, const NodeAllocator<V> &) : head(0) {}
    KeyIsBefore keyCompare() const { return isBefore; }
    void makeEmpty()
    {
        head->color = 0;
        head->parent = 0;
        head->left = head;
        head->right = head;
    }
};
struct MetricsMap;
struct FactorMap;

/* What insert returns: where the entry is, and whether it is new. */
struct MetricsInserted {
    MetricsPlace place;
    bool isNew;
    MetricsInserted(const MetricsPlace &place, const bool &isNew) : place(place), isNew(isNew) {}
};

extern "C" {
MetricsPlace MetricsMap_find(MetricsMap *, const LetterKey &) throw();
MetricsPlace MetricsMap_lowerBound(MetricsMap *, const LetterKey &) throw();
MetricsPlace MetricsMap_insertNear(MetricsMap *, MetricsPlace, const MetricsEntry &) throw();
MetricsPlace MetricsMap_insertNode(MetricsMap *, MetricsNode *, MetricsNode *parent, const MetricsEntry &) throw();
MetricsInserted MetricsMap_insert(MetricsMap *, const MetricsEntry &) throw();
LetterMetrics *&MetricsMap_get(MetricsMap *, const LetterKey &) throw();
void MetricsMap_construct(MetricsMap *) throw();
void MetricsMap_makeEmpty(MetricsMap *) throw();
void MetricsMap_clear(MetricsMap *) throw();
void MetricsMap_freeHeader(MetricsMap *) throw();
MetricsNode *MetricsMap_createNode(MetricsMap *, const MetricsEntry &) throw();
void MetricsMap_eraseSubtree(MetricsMap *, MetricsNode *) throw();
void MetricsMap_freeNode(void *, s32 count) throw();
void MetricsIterator_construct(MetricsPlace *, MetricsNode *) throw();
void MetricsIterator_copy(MetricsPlace *, const MetricsPlace *) throw();
void FactorIterator_construct(FactorPlace *, FactorNode *) throw();

/* the map of factors; the same functions serve another map, in the file of the labels */
FactorPlace LetterWidths_find(FactorMap *, const LetterKey &) throw();                          /* find */
FactorPlace LetterWidths_lowerBound(FactorMap *, const LetterKey &) throw();                          /* lower_bound */
FactorPlace LetterWidths_insertNear(FactorMap *, FactorPlace, const FactorEntry &) throw();           /* insert_unique */
f32 &LetterWidths_get(FactorMap *, const LetterKey &) throw();                                 /* operator [] */
void LetterWidths_copyIterator(FactorPlace *, const FactorPlace *) throw();                             /* copies an iterator */
void LetterWidths_clear(FactorMap *) throw();                                                    /* clear */
void LetterWidths_freeHeader(FactorMap *) throw();                                                    /* frees the end */

/* the library: going through a tree, and putting it in balance */
void tree_incrementIterator(void *place) throw();                /* the next node */
void _ZNSt22_Rb_tree_base_iterator12_M_decrementEv(void *place) throw();                /* the one before */
void tree_rebalance(MetricsNode *, MetricsNode *&root) throw();
}

inline void callConstruct(MetricsPlace *self, MetricsNode *node) { MetricsIterator_construct(self, node); }
inline void callCopy(MetricsPlace *self, const MetricsPlace *other) { MetricsIterator_copy(self, other); }
inline void callConstruct(FactorPlace *self, FactorNode *node) { FactorIterator_construct(self, node); }
inline void callCopy(FactorPlace *self, const FactorPlace *other) { LetterWidths_copyIterator(self, other); }

/* An entry without the const, so that one can be assigned to another. */
struct PlainEntry {
    LetterKey key;
    LetterMetrics *value;
};

/* The library checks the place, although it is never 0. */
static inline void copyEntry(MetricsNode *node, const MetricsEntry &entry)
{
    PlainEntry *place = (PlainEntry *)&node->entry;
    if (place)
        *(PlainEntry *)&node->entry = (const PlainEntry &)entry;
}

struct MetricsMap : LetterTree<LetterMetrics *> {
    MetricsMap() : LetterTree<LetterMetrics *>(KeyIsBefore(), NodeAllocator<LetterMetrics *>())
    {
        head = (MetricsNode *)malloc_alloc_allocate(sizeof(MetricsNode));
        count = 0;
        makeEmpty();
    }
    MetricsMap(Called) : LetterTree<LetterMetrics *>(Called()) { MetricsMap_construct(this); }

    MetricsPlace find(const LetterKey &key) { return MetricsMap_find(this, key); }
    MetricsPlace begin() { return head->left; }
    MetricsPlace end() { return head; }
    MetricsNode *createNode(const MetricsEntry &entry)
    {
        MetricsNode *node = (MetricsNode *)malloc_alloc_allocate(sizeof(MetricsNode));
        copyEntry(node, entry);
        return node;
    }
    LetterMetrics *&operator[](const LetterKey &key) { return MetricsMap_get(this, key); }

    MetricsPlace insert(MetricsPlace near, const MetricsEntry &entry) { return MetricsMap_insertNear(this, near, entry); }
    MetricsPlace insertCalled(MetricsPlace near, const MetricsEntry &entry)
    {
        return MetricsMap_insertNear(this, MetricsPlace(near, Called()), entry);
    }

    /* operator [] in place. */
    LetterMetrics *&at(const LetterKey &key)
    {
        MetricsPlace place = MetricsMap_lowerBound(this, key);
        if (place == MetricsPlace(head, Called()) || keyCompare()(key, (*place).key))
            place = insertCalled(place, MetricsEntry(key, (LetterMetrics *)0));
        return (*place).value;
    }
};

struct FactorMap : LetterTree<f32> {
    FactorMap() : LetterTree<f32>(KeyIsBefore(), NodeAllocator<f32>())
    {
        FactorNode *node = (FactorNode *)malloc(sizeof(FactorNode));
        if (node == 0)
            node = (FactorNode *)malloc_alloc_oom_malloc(sizeof(FactorNode));
        head = node;
        count = 0;
        makeEmpty();
    }

    FactorPlace find(const LetterKey &key) { return LetterWidths_find(this, key); }
    FactorPlace end() { return head; }
    FactorPlace insert(FactorPlace near, const FactorEntry &entry)
    {
        return LetterWidths_insertNear(this, FactorPlace(near, Called()), entry);
    }
    f32 &operator[](const LetterKey &key)
    {
        FactorPlace place = LetterWidths_lowerBound(this, key);
        if (place == FactorPlace(head, Called()) || keyCompare()(key, (*place).key))
            place = insert(place, FactorEntry(key, f32()));
        return (*place).value;
    }
};

struct LetterMetricsTables {
    FactorMap factors;              /* 0x00: by what the width in the font is multiplied */
    MetricsMap defaults;            /* 0x0C: for letters that have no metrics otherwise */
    MetricsMap exceptions;          /* 0x18: these are taken instead of those in the font */

    LetterMetricsTables() : exceptions(Called()) {}
    static void *operator new(u32 size) { return _Znwj(size); }
};                                  /* 0x24 */

/* A place in the vector of handlers. */
struct HandlerPlace {
    TagHandler **place;

    HandlerPlace() : place(0) {}
    HandlerPlace(TagHandler **const &place) : place(place) {}
    TagHandler *&operator*() const { return *place; }
    HandlerPlace &operator++() { ++place; return *this; }
    HandlerPlace operator+(const s32 &count) const { return HandlerPlace(place + count); }
    TagHandler **const &base() const { return place; }
};
inline bool operator!=(const HandlerPlace &a, const HandlerPlace &b) { return a.base() != b.base(); }
inline s32 operator-(const HandlerPlace &a, const HandlerPlace &b) { return a.base() - b.base(); }

/* Moves pointers to a place in front of them; returns the end of the copy. */
static inline TagHandler **moveHandlers(TagHandler **first, TagHandler **last, TagHandler **to)
{
    memmove(to, first, sizeof(TagHandler *) * (last - first));
    return to + (last - first);
}

/* A local string whose destructor has the library's _M_dispose in place. */
struct LocalWord {
    char *letters;

    LocalWord(const char *text, const Allocator &a = Allocator()) { string_constructWithCString((String *)this, text, &a); }
    ~LocalWord()
    {
        Allocator a;
        ((StringMemory *)letters - 1)->release(&a);
        allocator_destruct_Char(&a);
        allocator_destruct_base_Char(this);
    }
} __attribute__((aligned(16)));

static inline bool operator==(const simd::Octaword &a, const simd::Octaword &b)
{
    return sameNameAsm3(a.lo, b.lo) && sameNameAsm3(a.hi, b.hi);
}

struct DeleteHandler {
    void operator()(TagHandler *handler) const { if (handler) delete handler; }
};

struct HandlerVector;
extern "C" {
void TagHandlerVector_insert(HandlerVector *, HandlerPlace, TagHandler *const &) throw();
DeleteHandler TagHandlerVector_deleteAll(HandlerPlace first, HandlerPlace last, DeleteHandler) throw();
void TagHandlerVector_free(TagHandler **, s32 count) throw();
}

static inline HandlerPlace moveHandlers(HandlerPlace first, HandlerPlace last, HandlerPlace to)
{
    return HandlerPlace(moveHandlers(first.base(), last.base(), to.base()));
}

/* The same for a place behind them; returns the begin of the copy. */
static inline HandlerPlace moveHandlersUp(HandlerPlace first, HandlerPlace last, HandlerPlace toEnd)
{
    s32 count = last - first;
    memmove(toEnd.base() - count, first.base(), sizeof(TagHandler *) * count);
    return HandlerPlace(toEnd.base() - count);
}

static inline void *getMemory(u32 size)
{
    void *memory = malloc(size);
    if (memory == 0)
        memory = malloc_alloc_oom_malloc(size);
    return memory;
}
static inline TagHandler **allocateHandlers(u32 count)
{
    return count == 0 ? 0 : (TagHandler **)getMemory(count * sizeof(TagHandler *));
}
static inline void freeHandlers(TagHandler **handlers, u32 count) { if (count != 0) free(handlers); }

/* std::vector<TagHandler *>. */
struct HandlerVector {
    TagHandler **first, **last, **limit;

    void add(TagHandler *const &handler)
    {
        if (last != limit) {
            makeCopy(last, handler);
            ++last;
        } else {
            TagHandlerVector_insert(this, end(), handler);
        }
    }
    void clear()
    {
        HandlerPlace from = begin(), to = end();
        moveHandlers(to, end(), from);
        last = last - (to - from);
    }
    static void *operator new(u32, void *place) { return place; }
    HandlerVector(const Allocator & = Allocator()) : first(0), last(0), limit(0) {}
    ~HandlerVector() { TagHandlerVector_free(first, limit - first); }
    HandlerPlace begin() { return HandlerPlace(first); }
    HandlerPlace end() { return HandlerPlace(last); }
    u32 size() const { return last - first; }
    HandlerPlace erase(HandlerPlace at)
    {
        if (at + 1 != end())
            moveHandlers((at + 1).base(), end().base(), at.base());
        --last;
        return at;
    }
};

extern "C" {
extern LetterMetricsTables *letterMetrics_tables;
extern LetterMetrics letterMetrics_current;
extern HandlerVector tags_handlers;
extern simd::Octaword tags_result;
extern const void *TagHandler_vtable[], *StopTagHandler_vtable[];
extern s32 language_current;                                  /* the language */

void _ZSt20__throw_out_of_rangePKc(const char *) throw();
void TagHandler_destruct_base(TagHandler *) throw();
s32 string_compareCString(const String *, const char *) throw();                /* compare */
simd::Octaword Octaword_fromText(const char *) throw();
void LetterMetricsTables_destruct(LetterMetricsTables *) throw();
u16 letterMetrics_getKey(u16 index);
void letterMetrics_scaleWidth(s32 index);
LetterMetrics *letterMetrics_findException(s32 code);
}

/* Small helpers for the last call of a function. Their parameter is a reference: it keeps the call from becoming a jump. */
static inline void freeFactors(FactorMap *const &map) { LetterWidths_freeHeader(map); }
static inline void destructBase(StopTagHandler *const &self) { TagHandler_destruct_base(self); }

extern "C" {

/* Metrics of the letters */

void letterMetrics_reset(LetterMetrics *self)
{
    self->width = 1000;
    self->unknown_04[0] = 0;
    self->right = 0;
    self->unknown_04[2] = 0;
    self->unknown_04[1] = 0;
    self->left = 0;
}

void letterMetrics_create() { letterMetrics_tables = new LetterMetricsTables; }

void letterMetrics_delete()
{
    LetterMetricsTables *tables = letterMetrics_tables;
    if (tables) {
        LetterMetricsTables_destruct(tables);
        _ZdlPv(tables);
    }
}

/* The key of a letter in the maps of defaults and factors. It is the index, which is the code less 0x1D, except for the
 * letters with an accent: the codes from 0xC0 to 0xD6 and from 0xD8 to 0xFF get other numbers. */
u16 letterMetrics_getKey(u16 index)
{
    u16 code = index + 0x1D;
    if (code < 0x80)
        return index;
    switch (code) {
    case 0xC0 ... 0xD6:
        return code - 0x20;
    case 0xD8 ... 0xFF:
        return code - 0x6E;
    }
    return index;
}

LetterMetrics *letterMetrics_findDefault(LetterKey key)
{
    key = letterMetrics_getKey(key);
    if (!(letterMetrics_tables->defaults.find(key) == letterMetrics_tables->defaults.end()))
        return letterMetrics_tables->defaults.at(key);
    /* A loop without an effect: it only goes through the whole map. */
    MetricsNode *head = letterMetrics_tables->defaults.head;
    for (MetricsPlace place(head->left); !(place == letterMetrics_tables->defaults.end()); )
        tree_incrementIterator(&place);
    return 0;
}

void letterMetrics_setDefault(LetterKey key, const LetterMetrics *metrics)
{
    key = letterMetrics_getKey(key);
    LetterMetrics *copy = new LetterMetrics(*metrics);
    letterMetrics_tables->defaults[key] = copy;
}

/* The factor stays if the letter has one already. */
void letterMetrics_setWidthFactor(LetterKey key, f32 factor)
{
    key = letterMetrics_getKey(key);
    if (letterMetrics_tables->factors.find(key) == letterMetrics_tables->factors.end())
        letterMetrics_tables->factors[key] = factor;
}

/* Changes the width in letterMetrics_current by the factor of the letter. Without one, two letters get a width of their
 * own. It looks for the index itself, not for the key of letterMetrics_getKey under which letterMetrics_setWidthFactor
 * stores a factor: for the letters with an accent the two differ. */
void letterMetrics_scaleWidth(s32 index)
{
    LetterKey key = index;
    if (!(letterMetrics_tables->factors.find(key) == letterMetrics_tables->factors.end())) {
        letterMetrics_current.width = s32(letterMetrics_current.width * LetterWidths_get(&letterMetrics_tables->factors, key));
        return;
    }
    switch (key) {
    case 0x61:                      /* the tilde */
        if (language_current == 14)
            letterMetrics_current.width = 1000;
        else
            letterMetrics_current.width = 450;
        break;
    case 0xBA:                      /* the multiplication sign */
        letterMetrics_current.width = 1000;
        letterMetrics_current.left = 172;
    }
}

LetterMetrics *letterMetrics_get(u16 index, FontMetrics *font)
{
    LetterMetrics *metrics = letterMetrics_findException((u16)(index + 0x1D));
    u32 magic = 0x12345678;
    if (metrics == 0) {
        if (font->magic == magic && index < font->count) {
            FontLetter *letter = font->letters;
            letter += index;
            metrics = &letterMetrics_current;
            *metrics = letter->metrics;
            letterMetrics_scaleWidth(index);
        } else {
            metrics = 0;
        }
    }
    return metrics;
}

/* Does nothing and is not called; what it was for is not known. */
/* no callers */
void letterMetrics_unusedEmpty() {}

/* The exception stays if the letter has one already. The key is the code itself here. */
void letterMetrics_addException(s32 code, const LetterMetrics &metrics)
{
    LetterKey key = code;
    if (letterMetrics_tables->exceptions.find(key) == letterMetrics_tables->exceptions.end()) {
        LetterMetrics *copy = new LetterMetrics(metrics);
        letterMetrics_tables->exceptions[key] = copy;
    }
}

LetterMetrics *letterMetrics_findException(s32 code)
{
    LetterKey key = code;
    if (letterMetrics_tables->exceptions.find(key) == letterMetrics_tables->exceptions.end())
        return 0;
    return letterMetrics_tables->exceptions[key];
}

/* The two values that an exception has. */
static inline void setWidth(LetterMetrics *metrics, s32 width, s32 left)
{
    metrics->width = width;
    metrics->left = left;
}

/* Enters the exceptions for one of three fonts: for most letters with an accent, for the ligatures and for some marks. The
 * keys are the codes of Unicode, but 0x135 and 0x136 are the indices (code less 0x1D) of the ligatures OE and look like a
 * slip. The European version has one letter more. */
void letterMetrics_setForFont(const char *fileName)
{
    LocalString name(fileName);
    if (string_compareCString(&(String &)name, "vagrounded_18x18.apefnt") == 0) {
        letterMetrics_setWidthFactor(0xA7, 2.0f);
    } else if (string_compareCString(&(String &)name, "seurat_20x20_1ff.apefnt") == 0
               || string_compareCString(&(String &)name, "seurat_20x20.apefnt") == 0) {
        LetterMetrics metrics;
        letterMetrics_setWidthFactor(0xA7, 2.0f);
        letterMetrics_reset(&metrics);
        setWidth(&metrics, 823, 7);
        letterMetrics_addException(0xC4, metrics);
        letterMetrics_addException(0xC0, metrics);
        letterMetrics_addException(0xC1, metrics);
        letterMetrics_addException(0xC2, metrics);
        setWidth(&metrics, 643, 47);
        letterMetrics_addException(0xE4, metrics);
        letterMetrics_addException(0xE0, metrics);
        letterMetrics_addException(0xE1, metrics);
        letterMetrics_addException(0xE2, metrics);
        setWidth(&metrics, 709, 81);
        letterMetrics_addException(0xCB, metrics);
        letterMetrics_addException(0xC8, metrics);
        letterMetrics_addException(0xC9, metrics);
        letterMetrics_addException(0xCA, metrics);
        setWidth(&metrics, 673, 46);
        letterMetrics_addException(0xEB, metrics);
        letterMetrics_addException(0xE8, metrics);
        letterMetrics_addException(0xE9, metrics);
        letterMetrics_addException(0xEA, metrics);
        setWidth(&metrics, 281, 0);
        letterMetrics_addException(0xCF, metrics);
        letterMetrics_addException(0xCC, metrics);
        letterMetrics_addException(0xCD, metrics);
        letterMetrics_addException(0xCE, metrics);
        setWidth(&metrics, 249, 0);
        letterMetrics_addException(0xEF, metrics);
        letterMetrics_addException(0xEC, metrics);
        letterMetrics_addException(0xED, metrics);
        letterMetrics_addException(0xEE, metrics);
        setWidth(&metrics, 886, 50);
        letterMetrics_addException(0xD6, metrics);
        letterMetrics_addException(0xD2, metrics);
        letterMetrics_addException(0xD3, metrics);
        letterMetrics_addException(0xD4, metrics);
        setWidth(&metrics, 693, 46);
        letterMetrics_addException(0xF6, metrics);
        letterMetrics_addException(0xF2, metrics);
        letterMetrics_addException(0xF3, metrics);
        letterMetrics_addException(0xF4, metrics);
        setWidth(&metrics, 775, 81);
        letterMetrics_addException(0xDC, metrics);
        letterMetrics_addException(0xD9, metrics);
        letterMetrics_addException(0xDA, metrics);
        letterMetrics_addException(0xDB, metrics);
        setWidth(&metrics, 646, 68);
        letterMetrics_addException(0xFC, metrics);
        letterMetrics_addException(0xF9, metrics);
        letterMetrics_addException(0xFA, metrics);
        letterMetrics_addException(0xFB, metrics);
        setWidth(&metrics, 640, 10);
        letterMetrics_addException(0xDF, metrics);
        setWidth(&metrics, 941, 46);
        letterMetrics_addException(0x136, metrics);
        setWidth(&metrics, 938, 50);
        letterMetrics_addException(0x135, metrics);
        setWidth(&metrics, 953, 7);
        letterMetrics_addException(0xC6, metrics);
        setWidth(&metrics, 926, 47);
        letterMetrics_addException(0xE6, metrics);
        setWidth(&metrics, 640, 48);
        letterMetrics_addException(0xAB, metrics);
        setWidth(&metrics, 640, 55);
        letterMetrics_addException(0xBB, metrics);
        setWidth(&metrics, 690, 77);
        letterMetrics_addException(0x3F, metrics);
        setWidth(&metrics, 690, 89);
        letterMetrics_addException(0xBF, metrics);
        setWidth(&metrics, 400, 123);
        letterMetrics_addException(0xA1, metrics);
        letterMetrics_addException(0x21, metrics);
        setWidth(&metrics, 789, 91);
        letterMetrics_addException(0xF1, metrics);
#ifdef VERSION_SCES_53642
        setWidth(&metrics, 336, 26);
        letterMetrics_addException(0xAA, metrics);
#endif
    }
}

/* The tag "stop" */

s32 StopTagHandler_run(StopTagHandler *, const char *)
{
    tags_setResult(Octaword_fromText("tagstop"));
    return 1;
}

static inline void constructStopTagHandler(StopTagHandler *self)
{
    TagHandler_construct_base(self);
    *(const void ***)self = StopTagHandler_vtable;
    self->name = Octaword_fromText("StopTagHandler");
    TagHandler_setTag(self, "stop");
}

void StopTagHandler_construct_base(StopTagHandler *self) { constructStopTagHandler(self); }
void StopTagHandler_construct(StopTagHandler *self) { constructStopTagHandler(self); }

/* One handler */

void TagHandler_clearBusy(TagHandler *self) { self->tag->isBusy = false; }
void TagHandler_setBusy(TagHandler *self, s32 isBusy) { *(u8 *)&self->tag->isBusy = isBusy; }

u8 TagHandler_isBusy(TagHandler *self)
{
    self->updateBusy();
    return self->tag->isBusy;
}

void TagHandler_setTag(TagHandler *self, const char *word) { self->tag->word.assign(word); }

static inline void freeWords(String *words, u32 count) { if (count) free(words); }

/* The words of a text, between the letters "%". */
struct Words {
    String *first, *last, *limit;

    Words(const Words &);
    /* matching device: always_inline, the destructor is expanded at its only caller. */
    __attribute__((always_inline)) ~Words()
    {
        String *end = last;
        for (String *word = first; word != end; ++word)
            string_destruct(word);
        freeWords(first, limit - first);
    }
    String &at(u32 number)
    {
        if (number >= (u32)(last - first))
            _ZSt20__throw_out_of_rangePKc("vector");
        return first[number];
    }
};
Words text_split(const LocalWord &text, u8 separator) throw();         /* splits a text */

/* Runs the tag if it is the one of this handler. Returns 0 if the text must not go on. */
s32 TagHandler_handle(TagHandler *self, const char *text)
{
    if (text_split(LocalWord(text), '%').at(0) == self->tag->word)
        return self->run(text);
    return 1;
}

void TagHandler_prepare(TagHandler *self, simd::Octaword listener) { self->prepare(listener); }
void TagHandler_onTextEnd(TagHandler *self, simd::Octaword message) { self->onTextEnd(message); }

static inline void constructTagHandler(TagHandler *self)
{
    *(const void ***)self = TagHandler_vtable;
    self->name = Octaword_fromText("noname");
    self->tag = new TagWord;
}

void TagHandler_construct_base(TagHandler *self) { constructTagHandler(self); }
void TagHandler_construct(TagHandler *self) { constructTagHandler(self); }

static inline void destructTagHandler(TagHandler *self)
{
    *(const void ***)self = TagHandler_vtable;
    TagWord *tag = self->tag;
    if (tag) {
        endString(&tag->word);
        _ZdlPv(tag);
    }
}

void TagHandler_destruct_base(TagHandler *self) { destructTagHandler(self); }
void TagHandler_destruct(TagHandler *self) { destructTagHandler(self); }

void TagHandler_delete(TagHandler *self)
{
    destructTagHandler(self);
    _ZdlPv(self);
}

/* All handlers */

void tags_addHandler(TagHandler *handler) { tags_handlers.add(handler); }

void tags_removeHandler(TagHandler *handler)
{
    HandlerPlace place;
    for (place = tags_handlers.begin(); place != tags_handlers.end(); ++place) {
        if (*place == handler) {
            tags_handlers.erase(place);
            break;
        }
    }
}

void tags_deleteHandlers()
{
    TagHandlerVector_deleteAll(tags_handlers.begin(), tags_handlers.end(), DeleteHandler());
    tags_handlers.clear();
}

void tags_clearBusy()
{
    for (HandlerPlace place = tags_handlers.begin(); place != tags_handlers.end(); ++place)
        TagHandler_clearBusy(*place);
}

s32 tags_onTextEnd(simd::Octaword message)
{
    s32 count = 0;
    for (HandlerPlace place = tags_handlers.begin(); place != tags_handlers.end(); ++place) {
        TagHandler_onTextEnd(*place, message);
        ++count;
    }
    return count;
}

static inline simd::Octaword getName(TagHandler *handler) { return handler->name; }

TagHandler *tags_findHandler(simd::Octaword name)
{
    for (HandlerPlace place = tags_handlers.begin(); place != tags_handlers.end(); ++place) {
        TagHandler *handler = *place;
        if (getName(handler) == name)
            return handler;
    }
    return 0;
}

void tags_prepare(simd::Octaword listener)
{
    for (HandlerPlace place = tags_handlers.begin(); place != tags_handlers.end(); ++place)
        TagHandler_prepare(*place, listener);
}

void tags_setResult(simd::Octaword result) { tags_result = result; }
simd::Octaword tags_getResult() { return tags_result; }

/* All handlers get the tag, even if one has said already that the text must not go on. */
s32 tags_handle(const char *text)
{
    simd::Octaword empty;
    empty.hi = empty.lo = 0;
    tags_result = empty;
    s32 goesOn = 1;
    for (HandlerPlace place = tags_handlers.begin(); place != tags_handlers.end(); ++place) {
        if (!TagHandler_handle(*place, text))
            goesOn = 0;
    }
    return goesOn;
}

/* The global object of this file. In the original the compiler makes this function, and the two after it, which the program
 * calls at its begin and at its end. */
void tags_initStatics(s32 isBegin, s32 priority)
{
    if (((priority ^ 0xFFFF) | (isBegin ^ 1)) == 0)
        new (&tags_handlers) HandlerVector();
    if (((priority ^ 0xFFFF) | isBegin) == 0)
        tags_handlers.~HandlerVector();
}

void tags_runInitStatics() { tags_initStatics(1, 0xFFFF); }
void tags_destroyStatics() { tags_initStatics(0, 0xFFFF); }

/* The map with metrics, as the library has it */

MetricsPlace MetricsMap_find(MetricsMap *self, const LetterKey &key)
{
    MetricsNode *best = self->head;
    MetricsNode *node = self->head->parent;
    while (node != 0) {
        if (!self->isBefore(node->entry.key, key)) {
            best = node;
            node = node->left;
        } else {
            node = node->right;
        }
    }
    MetricsPlace place = MetricsPlace(best);
    return (place == self->end() || self->isBefore(key, place->key)) ? self->end() : place;
}

MetricsPlace MetricsMap_lowerBound(MetricsMap *self, const LetterKey &key)
{
    MetricsNode *best = self->head;
    MetricsNode *node = self->head->parent;
    while (node != 0) {
        if (!self->isBefore(node->entry.key, key)) {
            best = node;
            node = node->left;
        } else {
            node = node->right;
        }
    }
    return MetricsPlace(best);
}

/* Puts an entry in front of a place if that is where it belongs; otherwise looks for the right place. */
MetricsPlace MetricsMap_insertNear(MetricsMap *self, MetricsPlace place, const MetricsEntry &entry)
{
    if (place.node == self->head->left) {
        if (self->count > 0 && self->isBefore(entry.key, place->key))
            return MetricsMap_insertNode(self, place.link(), place.link(), entry);
        else
            return MetricsMap_insert(self, entry).place;
    } else if (place.node == self->head) {
        if (self->isBefore(self->head->right->entry.key, entry.key))
            return MetricsMap_insertNode(self, 0, self->head->right, entry);
        else
            return MetricsMap_insert(self, entry).place;
    } else {
        MetricsPlace before = place;
        _ZNSt22_Rb_tree_base_iterator12_M_decrementEv(&before);
        bool isBetween;
        if ((isBetween = (self->isBefore(before->key, entry.key) && self->isBefore(entry.key, place->key)))) {
            if (before.node->right == 0)
                return MetricsMap_insertNode(self, 0, before.link(), entry);
            else
                return MetricsMap_insertNode(self, place.link(), place.link(), entry);
        } else {
            return MetricsMap_insert(self, entry).place;
        }
    }
}

/* Hangs a new node below "parent": on the left side if "left" is given or the key is smaller. */
MetricsPlace MetricsMap_insertNode(MetricsMap *self, MetricsNode *left, MetricsNode *parent, const MetricsEntry &entry)
{
    MetricsNode *node;
    if (parent == self->head || left != 0 || self->isBefore(entry.key, parent->entry.key)) {
        node = self->createNode(entry);
        parent->left = node;
        if (parent == self->head) {
            self->head->parent = node;
            self->head->right = node;
        } else if (parent == self->head->left) {
            self->head->left = node;
        }
    } else {
        node = MetricsMap_createNode(self, entry);
        parent->right = node;
        if (parent == self->head->right)
            self->head->right = node;
    }
    node->parent = parent;
    node->left = 0;
    node->right = 0;
    tree_rebalance(node, self->head->parent);
    ++self->count;
    return MetricsPlace(node);
}

MetricsInserted MetricsMap_insert(MetricsMap *self, const MetricsEntry &entry)
{
    MetricsNode *parent = self->head;
    MetricsNode *node = self->head->parent;
    bool isBefore = true;
    while (node != 0) {
        parent = node;
        isBefore = self->isBefore(entry.key, node->entry.key);
        node = isBefore ? node->left : node->right;
    }
    MetricsPlace place = MetricsPlace(parent);
    if (isBefore) {
        if (place == self->begin())
            return MetricsInserted(MetricsMap_insertNode(self, node, parent, entry), true);
        else
            _ZNSt22_Rb_tree_base_iterator12_M_decrementEv(&place);
    }
    if (self->isBefore(place->key, entry.key))
        return MetricsInserted(MetricsMap_insertNode(self, node, parent, entry), true);
    return MetricsInserted(place, false);
}

/* The records belong to the maps and are deleted with them. */
void LetterMetricsTables_destruct(LetterMetricsTables *self)
{
    MetricsPlace place;
    for (place = self->defaults.begin(); place != self->defaults.end(); tree_incrementIterator(&place))
        _ZdlPv(place->value);
    for (place = self->exceptions.begin(); place != self->exceptions.end(); tree_incrementIterator(&place))
        _ZdlPv(place->value);
    MetricsMap_clear(&self->exceptions);
    MetricsMap_freeHeader(&self->exceptions);
    MetricsMap_clear(&self->defaults);
    MetricsMap_freeHeader(&self->defaults);
    LetterWidths_clear(&self->factors);
    freeFactors(&self->factors);
}

void MetricsMap_construct(MetricsMap *self)
{
    Allocator allocator;            /* matching device: only its place on the stack is needed */
    self->head = 0;
    self->head = (MetricsNode *)malloc_alloc_allocate(sizeof(MetricsNode));
    self->count = 0;
    MetricsMap_makeEmpty(self);
}

void MetricsMap_freeHeader(MetricsMap *self) { free(self->head); }
void MetricsMap_makeEmpty(MetricsMap *self) { self->makeEmpty(); }

void MetricsMap_clear(MetricsMap *self)
{
    if (self->count != 0) {
        MetricsMap_eraseSubtree(self, self->head->parent);
        self->count = 0;
        self->head->left = self->head;
        self->head->parent = 0;
        self->head->right = self->head;
    }
}

void MetricsIterator_construct(MetricsPlace *self, MetricsNode *node) { self->node = node; }

/* Makes an entry without metrics if there is none with this key. */
LetterMetrics *&MetricsMap_get(MetricsMap *self, const LetterKey &key)
{
    MetricsPlace place = MetricsMap_lowerBound(self, key);
    if (place == self->end() || self->keyCompare()(key, (*place).key))
        place = self->insert(place, MetricsEntry(key, (LetterMetrics *)0));
    return (*place).value;
}

void MetricsIterator_copy(MetricsPlace *self, const MetricsPlace *other) { self->node = other->node; }
void FactorIterator_construct(FactorPlace *self, FactorNode *node) { self->node = node; }

void MetricsMap_eraseSubtree(MetricsMap *self, MetricsNode *node)
{
    while (node != 0) {
        MetricsMap_eraseSubtree(self, node->right);
        MetricsNode *left = node->left;
        MetricsMap_freeNode(node, 1);
        node = left;
    }
}

MetricsNode *MetricsMap_createNode(MetricsMap *, const MetricsEntry &entry)
{
    MetricsNode *node = (MetricsNode *)malloc(sizeof(MetricsNode));
    if (node == 0)
        node = (MetricsNode *)malloc_alloc_oom_malloc(sizeof(MetricsNode));
    copyEntry(node, entry);
    return node;
}

void MetricsMap_freeNode(void *node, s32 count)
{
    if (count)
        free(node);
}

void StopTagHandler_destruct(StopTagHandler *self)
{
    *(const void ***)self = StopTagHandler_vtable;
    destructBase(self);
}

void StopTagHandler_delete(StopTagHandler *self)
{
    *(const void ***)self = StopTagHandler_vtable;
    TagHandler_destruct_base(self);
    _ZdlPv(self);
}

/* The vector of the handlers */

void TagHandlerVector_insert(HandlerVector *self, HandlerPlace place, TagHandler *const &handler)
{
    if (self->last != self->limit) {
        makeCopy(self->last, *(self->last - 1));
        ++self->last;
        TagHandler *copy = handler;
        moveHandlersUp(place, HandlerPlace(self->last - 2), HandlerPlace(self->last - 1));
        *place.base() = copy;
    } else {
        const u32 oldSize = self->size();
        const u32 size = oldSize != 0 ? 2 * oldSize : 1;
        HandlerPlace first(allocateHandlers(size));
        HandlerPlace last(first);
        last = moveHandlers(HandlerPlace(self->first), place, first);
        makeCopy(last.base(), handler);
        ++last;
        last = moveHandlers(place, HandlerPlace(self->last), last);
        freeHandlers(self->first, self->limit - self->first);
        self->first = first.base();
        self->last = last.base();
        self->limit = first.base() + size;
    }
}

DeleteHandler TagHandlerVector_deleteAll(HandlerPlace first, HandlerPlace last, DeleteHandler deleteHandler)
{
    for (; first != last; ++first)
        deleteHandler(*first);
    return deleteHandler;
}

void TagHandlerVector_free(TagHandler **handlers, s32 count)
{
    if (count)
        free(handlers);
}

}
