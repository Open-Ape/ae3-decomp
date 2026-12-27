#ifndef GAME_SYSTEM_NAME_MAP_H
#define GAME_SYSTEM_NAME_MAP_H

#include "game/types.h"
#include "game/system/memory_pool.h"

/*
 * Maps from a name to an object: the way in which the game finds nearly everything (rows of its tables, models, textures,
 * sounds). A name has up to 31 characters in two 128-bit integers (simd::Octaword). HandleMap is the same for a key of 128
 * bits; only the handles use it.
 *
 * Both are hash tables with 128 lists. The list of a key is the sum of its bytes, modulo 128, so names with the same letters in
 * another order stand in the same list. A key can be entered twice; then the older entry is found.
 *
 * What the values are is up to the owner of the map: mostly addresses of objects, which the map does not delete.
 */
template <class Key> struct HashNode {
    Key key;
    void *value;
    HashNode *next;             /* the next entry of the same list, 0 at the end */

    HashNode(Key key, void *value) : key(key), value(value), next(0) {}
};

/* sizeof is 0x30 for names, 0x20 for handles. */

#define HASH_LISTS 128

template <class Key> struct HashTable {
    HashNode<Key> *lists[HASH_LISTS];   /* 0x000 */
    MemoryPool nodes;                   /* 0x200: gives the memory for the entries, 24 in each block */
};

/* sizeof is 0x210. */

struct NameMap {
    HashTable<simd::Octaword> *table;
};

struct HandleMap {
    HashTable<u128> *table;
};

/* What NameMap_forEach calls for each entry. A class below it does something with the value, and keeps results. */
struct NameMapVisitor {
    virtual void visit(const simd::Octaword &key, void *value) = 0;
    virtual ~NameMapVisitor() {}
};

/* The same for a map whose values are all addresses of one type. */
template <class Value> struct NameMapValueVisitor : NameMapVisitor {
    virtual void visit(const simd::Octaword &key, void *value) { visitValue(key, *(Value *)value); }
    virtual void visitValue(const simd::Octaword &key, Value &value) = 0;
};

struct HandleMapVisitor {
    virtual void visit(u128 key, void *value) = 0;
};

extern "C" {
void NameMap_construct(NameMap *self);
void NameMap_destruct(NameMap *self);
void NameMap_add(NameMap *self, const simd::Octaword *key, void *value);
/* 0 if there is no such name. */
void *NameMap_find(NameMap *self, const simd::Octaword *key);
/* Takes an entry out. There must be at least one entry in its list, or address 0 is read. */
void NameMap_remove(NameMap *self, const simd::Octaword *key);
void NameMap_clear(NameMap *self);
/* Calls the visitor for all entries, in no useful order. The function is there twice with the same code; one of them probably takes
 * a visitor that must not change. */
void NameMap_forEach(NameMap *self, NameMapVisitor *visitor);
void NameMap_forEachWithDestroyer(NameMap *self, NameMapVisitor *visitor);

void HandleMap_construct(HandleMap *self);
void HandleMap_destruct(HandleMap *self);
void HandleMap_add(HandleMap *self, u128 key, void *value);
void *HandleMap_find(HandleMap *self, u128 key);
/* Returns the value of the entry that it has taken out, 0 if there was none. */
void *HandleMap_remove(HandleMap *self, u128 key);
void HandleMap_clear(HandleMap *self);
void HandleMap_forEach(HandleMap *self, HandleMapVisitor *visitor);
void HandleMap_forEach_2(HandleMap *self, HandleMapVisitor *visitor);
}

#endif
