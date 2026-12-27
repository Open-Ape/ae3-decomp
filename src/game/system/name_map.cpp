/*
 * Maps from names, and from handles, to objects (see the header). All maps with names are also in one list, nameMaps, for a
 * test of all of them that is empty now.
 */
#include "game/system/name_map.h"
#include "game/system/dlmalloc_heap.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef char Bytes __attribute__((vector_size(16)));
typedef short Halfwords __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Doublewords __attribute__((vector_size(16)));

typedef HashTable<simd::Octaword> NameTable;
typedef HashNode<simd::Octaword> NameNode;
typedef HashTable<u128> HandleTable;
typedef HashNode<u128> HandleNode;

inline void *operator new(unsigned int, void *place) throw()
{
    return place;
}

/* matching device: an object with a destructor keeps the last call of a function a call. */
struct Frame {
    ~Frame() {}
};

/* A std::vector<NameTable *>. */
struct NameTableList {
    struct iterator {
        NameTable **current;

        explicit iterator(NameTable **current) : current(current) {}
        NameTable *&operator*() const { return *current; }
        iterator &operator++() { ++current; return *this; }
        NameTable **const &base() const { return current; }
    };

    NameTable **start, **finish, **endOfStorage;

    iterator begin() { return iterator(start); }
    iterator end() { return iterator(finish); }
};

static inline bool operator!=(const NameTableList::iterator &a, const NameTableList::iterator &b)
{
    return a.base() != b.base();
}

extern "C" {
extern NameTableList nameMaps;

void *_Znwj(u32 bytes);
void _ZdlPv(void *memory);
void *memmove(void *to, const void *from, u32 bytes);

u8 sumOfBytes(u128 value);

/* Inline functions of the standard library, in small sources beside this one. */
void nameTable_fill(NameNode **first, NameNode **last, NameNode *const &value);
void handleTable_fill(HandleNode **first, HandleNode **last, HandleNode *const &value);
void nameTable_destructPool(MemoryPool *nodes);
void handleTable_destructPool(MemoryPool *nodes);
void nameMaps_pushBack(NameTableList *self, NameTable *const &table);
void nameMaps_insert(NameTableList *self, NameTable **place, NameTable *const &table);
NameTable **nameMaps_find(NameTable **first, NameTable **last, NameTable *const &table, s32 kind);
NameTable **nameMaps_erase(NameTableList *self, NameTable **place);
void nameMaps_deallocate(NameTable **memory, u32 count);
s32 nameMaps_forEach(NameTableList::iterator first, NameTableList::iterator last, s32 function);

void *HandleTable_remove(HandleTable *self, u128 key);
void *NameTable_remove(NameTable *self, simd::Octaword key);
}

extern "C" {
/* The sum of the 16 bytes of a value, modulo 256. */
u8 sumOfBytes(u128 value)
{
    /* The registers begin with any value: only the halves that come from `value` are used. */
    s128 low, high;

    low = (s128)__builtin_mips5900_pextlb((Bytes)low, (Bytes)value);
    high = (s128)__builtin_mips5900_pextub((Bytes)high, (Bytes)value);
    high = (s128)__builtin_mips5900_paddb((Bytes)low, (Bytes)high);
    low = (s128)__builtin_mips5900_pextlh((Halfwords)low, (Halfwords)high);
    high = (s128)__builtin_mips5900_pextuh((Halfwords)high, (Halfwords)high);
    high = (s128)__builtin_mips5900_paddh((Halfwords)low, (Halfwords)high);
    low = (s128)__builtin_mips5900_pextlw((Words)low, (Words)high);
    high = (s128)__builtin_mips5900_pextuw((Words)high, (Words)high);
    low = (s128)__builtin_mips5900_paddw((Words)low, (Words)high);
    high = (s128)__builtin_mips5900_pcpyud((Doublewords)low, (Doublewords)(s128)0);
    Words sum = __builtin_mips5900_paddw((Words)high, (Words)low);
    s32 result;
    asm("sll %0,%1,0" : "=&r"(result) : "r"(sum));  /* the lowest word */
    return result;
}
}

static inline u32 listOf(u128 key)
{
    return sumOfBytes(key) & (HASH_LISTS - 1);
}

static inline u32 bothSums(simd::Octaword key)
{
    return sumOfBytes(key.lo) + sumOfBytes(key.hi);
}

static inline u32 listOf(simd::Octaword key)
{
    return bothSums(key) & (HASH_LISTS - 1);
}

/*
 * Two names are the same if both halves are. sameName of name_compare.h does not match here:
 * matching device: the store in the first half that nobody reads keeps the compiler from joining its test with the branch before
 * the last moment, and the answer of the second half has a fixed register.
 */
static inline s64 sameFirstHalf(u128 a, u128 b)
{
    s128 equal = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    u64 mask = equal;
    u64 difference;
    asm("nor %0,$0,%1" : "=r"(difference) : "r"(mask));
    s64 same = 0;
    if (difference == 0) {
        same = 1;
        mask = 0;
    }
    return same;
}

static inline s32 sameSecondHalf(u128 a, u128 b)
{
    u64 difference;
    register s32 same asm("$15");
    asm("nor %0,$0,%1" : "=r"(difference) : "r"(equalWords(a, b)));
    asm("sltiu %0,%1,1" : "=r"(same) : "r"(difference));
    return same;
}

static inline s32 operator==(simd::Octaword a, simd::Octaword b)
{
    return sameFirstHalf(a.lo, b.lo) && sameSecondHalf(a.hi, b.hi);
}

/* Enters a key at the end of its list. */
template <class Key> static inline void insert(HashTable<Key> *table, Key key, void *value)
{
    HashNode<Key> *node = new (MemoryPool_allocate(&table->nodes)) HashNode<Key>(key, value);
    HashNode<Key> **lists = table->lists;
    /* matching device: the offset stands in front of the address of the lists. */
    HashNode<Key> **list = (HashNode<Key> **)((u8 *)(listOf(key) * 4) + (u32)lists);

    if (*list != 0) {
        HashNode<Key> *last = *list;
        while (last->next != 0)
            last = last->next;
        last->next = node;
    } else {
        *list = node;
    }
}

extern "C" {
static inline HandleTable *newHandleTable()
{
    HandleTable *table = (HandleTable *)_Znwj(sizeof(HandleTable));
    MemoryPool *nodes = &table->nodes;
    MemoryPool_construct(nodes, sizeof(HandleNode), 24, MemoryPool::HEAP_NEW);
    MemoryPool_deleteBlocks(nodes);
    handleTable_fill(table->lists, (HandleNode **)nodes, 0);
    return table;
}

void HandleMap_construct_base(HandleMap *self)
{
    self->table = newHandleTable();
}

void HandleMap_construct(HandleMap *self)
{
    self->table = newHandleTable();
}

void HandleMap_destruct_base(HandleMap *self)
{
    HandleTable *table = self->table;
    if (table != 0) {
        handleTable_destructPool(&table->nodes);
        _ZdlPv(table);
    }
}

void HandleMap_destruct(HandleMap *self)
{
    HandleTable *table = self->table;
    if (table != 0) {
        handleTable_destructPool(&table->nodes);
        _ZdlPv(table);
    }
}

void HandleMap_add(HandleMap *self, u128 key, void *value)
{
    insert(self->table, key, value);
}

void *HandleMap_find(HandleMap *self, u128 key)
{
    HandleTable *table = self->table;
    HandleNode *node = table->lists[listOf(key)];
    while (node != 0) {
        if (sameNameAsm3(node->key, key))
            return node->value;
        node = node->next;
    }
    return 0;
}

void *HandleMap_remove(HandleMap *self, u128 key)
{
    return HandleTable_remove(self->table, key);
}

void HandleMap_clear(HandleMap *self)
{
    HandleTable *table = self->table;
    MemoryPool *nodes = &table->nodes;
    MemoryPool_deleteBlocks(nodes);
    handleTable_fill(table->lists, (HandleNode **)nodes, 0);
}

void HandleMap_forEach(HandleMap *self, HandleMapVisitor *visitor)
{
    HandleNode **list = self->table->lists;
    for (s32 i = HASH_LISTS - 1; i >= 0; i--, list++) {
        for (HandleNode *node = *list; node != 0; node = node->next)
            visitor->visit(node->key, node->value);
    }
}

void HandleMap_forEach_2(HandleMap *self, HandleMapVisitor *visitor)
{
    HandleNode **list = self->table->lists;
    for (s32 i = HASH_LISTS - 1; i >= 0; i--, list++) {
        for (HandleNode *node = *list; node != 0; node = node->next)
            visitor->visit(node->key, node->value);
    }
}

static inline NameTable *newNameTable()
{
    NameTable *table = (NameTable *)_Znwj(sizeof(NameTable));
    MemoryPool *nodes = &table->nodes;
    MemoryPool_construct(nodes, sizeof(NameNode), 24, MemoryPool::HEAP_NEW);
    MemoryPool_deleteBlocks(nodes);
    nameTable_fill(table->lists, (NameNode **)nodes, 0);
    return table;
}

static inline void addToAll(NameTable *const &table)
{
    nameMaps_pushBack(&nameMaps, table);
}

void NameMap_construct_base(NameMap *self)
{
    NameTable *table = newNameTable();
    NameTable *entry = table;
    if (nameMaps.finish != nameMaps.endOfStorage) {
        if (nameMaps.finish)
            *nameMaps.finish = entry;
        nameMaps.finish++;
    } else {
        nameMaps_insert(&nameMaps, nameMaps.finish, entry);
    }
    self->table = table;
}

void NameMap_construct(NameMap *self)
{
    NameTable *table = newNameTable();
    NameTable *entry = table;
    addToAll(entry);
    self->table = table;
}

void NameMap_destruct_base(NameMap *self)
{
    NameTable *table = self->table;
    if (table) {
        NameTable *entry = table;
        NameTable **place = nameMaps_find(nameMaps.start, nameMaps.finish, entry, 0);
        NameTable **next = place + 1;
        if (next != nameMaps.finish)
            memmove(place, next, (u8 *)nameMaps.finish - (u8 *)next);
        --nameMaps.finish;
        nameTable_destructPool(&table->nodes);
        _ZdlPv(table);
    }
}

void NameMap_destruct(NameMap *self)
{
    NameTable *table = self->table;
    if (table) {
        NameTable *entry = table;
        nameMaps_erase(&nameMaps, nameMaps_find(nameMaps.start, nameMaps.finish, entry, 0));
        nameTable_destructPool(&table->nodes);
        _ZdlPv(table);
    }
}

void NameMap_add(NameMap *self, const simd::Octaword *key, void *value)
{
    insert(self->table, *key, value);
}

static inline void *find(NameTable *table, simd::Octaword key)
{
    for (NameNode *node = table->lists[listOf(key)]; node != 0; node = node->next) {
        if (node->key == key)
            return node->value;
    }
    return 0;
}

void *NameMap_find(NameMap *self, const simd::Octaword *key)
{
    return find(self->table, *key);
}

void NameMap_remove(NameMap *self, const simd::Octaword *key)
{
    NameTable_remove(self->table, *key);
}

void NameMap_clear(NameMap *self)
{
    NameTable *table = self->table;
    MemoryPool *nodes = &table->nodes;
    MemoryPool_deleteBlocks(nodes);
    nameTable_fill(table->lists, (NameNode **)nodes, 0);
}

void NameMap_forEach(NameMap *self, NameMapVisitor *visitor)
{
    NameNode **list = self->table->lists;
    for (s32 i = HASH_LISTS - 1; i >= 0; i--, list++) {
        for (NameNode *node = *list; node != 0; node = node->next)
            visitor->visit(node->key, node->value);
    }
}

void NameMap_forEachWithDestroyer(NameMap *self, NameMapVisitor *visitor)
{
    NameNode **list = self->table->lists;
    for (s32 i = HASH_LISTS - 1; i >= 0; i--, list++) {
        for (NameNode *node = *list; node != 0; node = node->next)
            visitor->visit(node->key, node->value);
    }
}
/* Was a test of all maps: nameMaps_forEach goes through their entries, but does nothing with them any more. Nothing calls it. */
void NameMap_walkAll()
{
    Frame frame;
    nameMaps_forEach(nameMaps.begin(), nameMaps.end(), 0);
}

/* The constructor and the destructor of nameMaps. */
void nameMaps_initGlobals(s32 construct, s32 priority)
{
    if (((priority ^ 0xFFFF) | (construct ^ 1)) == 0) {
        nameMaps.start = 0;
        nameMaps.finish = 0;
        nameMaps.endOfStorage = 0;
    }
    if (((priority ^ 0xFFFF) | construct) == 0) {
        /* matching device: the allocator that std::vector makes for this call is an empty object on the stack. */
        char allocator;
        nameMaps_deallocate(nameMaps.start, nameMaps.endOfStorage - nameMaps.start);
        asm volatile("" : "=m"(allocator));
    }
}

void nameMaps_construct()
{
    nameMaps_initGlobals(1, 0xFFFF);
}

void nameMaps_destruct()
{
    nameMaps_initGlobals(0, 0xFFFF);
}

/* The inline functions of this file. */

/* Takes the first entry with this key out of its list; returns its value. */
void *HandleTable_remove(HandleTable *self, u128 key)
{
    u32 list = listOf(key);
    HandleNode *node = self->lists[list];

    if (sameNameAsm3(node->key, key)) {
        self->lists[list] = node->next;
    } else {
        HandleNode *previous = self->lists[listOf(key)];
        for (;;) {
            node = previous->next;
            if (node == 0)
                return 0;
            if (sameNameAsm3(node->key, key))
                break;
            previous = node;
        }
        previous->next = node->next;
    }
    void *value = node->value;
    MemoryPool_free(&self->nodes, node);
    return value;
}

/* std::fill */
void handleTable_fill(HandleNode **first, HandleNode **last, HandleNode *const &value)
{
    for (; first != last; ++first)
        *first = value;
}

void nameTable_fill(NameNode **first, NameNode **last, NameNode *const &value)
{
    for (; first != last; ++first)
        *first = value;
}

void handleTable_destructPool(MemoryPool *nodes)
{
    Frame frame;
    MemoryPool_destruct(nodes);
}

void nameTable_destructPool(MemoryPool *nodes)
{
    Frame frame;
    MemoryPool_destruct(nodes);
}

/* std::for_each with a function object that is empty now. */
s32 nameMaps_forEach(NameTableList::iterator first, NameTableList::iterator last, s32 function)
{
    for (; first != last; ++first) {
        NameNode **list = (*first)->lists;
        for (s32 i = HASH_LISTS - 1; i >= 0; i--, list++) {
            for (NameNode *node = *list; node != 0; node = node->next) {
            }
        }
    }
    return function;
}

/* std::vector::push_back */
void nameMaps_pushBack(NameTableList *self, NameTable *const &table)
{
    Frame frame;
    if (self->finish != self->endOfStorage) {
        new (self->finish) NameTable *(table);
        ++self->finish;
    } else {
        nameMaps_insert(self, self->finish, table);
    }
}

/* std::vector::erase */
NameTable **nameMaps_erase(NameTableList *self, NameTable **place)
{
    NameTable **next = place + 1;
    if (next != self->finish)
        memmove(place, next, (u8 *)self->finish - (u8 *)next);
    --self->finish;
    return place;
}

/* std::allocator::deallocate */
void nameMaps_deallocate(NameTable **memory, u32 count)
{
    if (count != 0)
        free(memory);
}
}
