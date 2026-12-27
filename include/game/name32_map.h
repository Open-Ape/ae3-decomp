#ifndef GAME_NAME32_MAP_H
#define GAME_NAME32_MAP_H

#include "game/types.h"

/*
 * A map from names of up to 31 letters to pointers: 128 lists of entries, chosen by a hash of the name. It does not own what the
 * pointers point to. The class is the game's own (all maps are in a list that NameMap::checkAll goes through; the name is a
 * guess). Its methods are the functions from 0x0036D498 to 0x0036D7FC.
 */
struct NameMap {
    void *table;

    NameMap();
    ~NameMap();
    void add(const simd::Octaword &name, void *value);
    void *find(const simd::Octaword &name);     /* 0: there is no such name */
    void clear();                               /* removes all entries */
};

/* The same with a type for the values. */
template <class Value>
struct NameMapOf : NameMap {
    NameMapOf();
    ~NameMapOf() {}
    Value *find(const simd::Octaword &name) { return (Value *)NameMap::find(name); }
};

template <class Value>
NameMapOf<Value>::NameMapOf()
{
}

#endif
