/* operator[] of a map of the C++ library, whose key has 32 bits and whose value has four words: not the map of the widths of
 * letters, which this version does not have. The names in the symbol file of the Japanese version are those of its twin. */
#ifdef VERSION_SCPS_15096
#include "common.h"

struct MapValue {
    s32 words[4];
    MapValue() { words[0] = words[1] = words[2] = words[3] = 0; }
};
struct MapPair {
    const u32 key;
    MapValue value;
    MapPair(const u32 &key, const MapValue &value) : key(key), value(value) {}
};
struct MapNode {
    s32 color;
    MapNode *parent, *left, *right;
    MapPair pair;
};
struct MapPlace {
    MapNode *node;

    MapPlace() {}
    MapPlace(MapNode *node) { this->node = node; }
    MapPlace(const MapPlace &other) { node = other.node; }
    MapPair &operator*() const { return node->pair; }
};
inline bool operator==(const MapPlace &a, const MapPlace &b) { return a.node == b.node; }
struct SmallerNumber { bool operator()(const u32 &a, const u32 &b) const { return a < b; } };

struct NumberMap;
extern "C" MapPlace LetterOffsetMap_lowerBound(NumberMap *self, const u32 &key) throw();                       /* lower_bound */
extern "C" MapPlace LetterOffsetMap_insertNear(NumberMap *self, MapPlace place, const MapPair &value) throw(); /* insert */
struct NumberMap {
    MapNode *head;
    u32 count;
    SmallerNumber compare;

    MapPlace lowerBound(const u32 &key) { return LetterOffsetMap_lowerBound(this, key); }
    MapPlace insert(MapPlace place, const MapPair &value) { return LetterOffsetMap_insertNear(this, place, value); }
    MapPlace end() { return MapPlace(head); }
    SmallerNumber comparison() const { return compare; }
};

extern "C" MapValue &LetterWidths_get(NumberMap *self, const u32 &key)
{
    MapPlace place = self->lowerBound(key);
    if (place == self->end() || self->comparison()(key, (*place).key))
        place = self->insert(place, MapPair(key, MapValue()));
    return (*place).value;
}
#endif
