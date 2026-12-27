// SceneZones_addPoint: appends one quadword to the owner's vector (std::vector::push_back, GCC 3.2 libstdc++ shape).
#include "common.h"

typedef float Vector4 __attribute__((vector_size(16)));
typedef s128 Element;

inline void *operator new(unsigned int, void *p) throw() { return p; }

template <class Pointer>
class NormalIterator {
    Pointer current;

public:
    explicit NormalIterator(const Pointer &p) : current(p) {}
};
typedef NormalIterator<Element *> Iterator;

struct QuadwordVector;
extern "C" void vector_insert_ZonePoint(QuadwordVector *vector, Iterator position, const Element &value);

struct QuadwordVector {
    Element *start;
    Element *finish;
    Element *limit;

    Iterator end() { return Iterator(finish); }
    void push_back(const Element &value)
    {
        if (finish != limit) {
            new (finish) Element(value);
            /* matching device: read the end pointer again after the element is stored. */
            finish = *(Element *volatile *)&finish + 1;
        } else {
            vector_insert_ZonePoint(this, end(), value);
        }
    }
};

struct Owner {
    QuadwordVector *entries;
};

extern "C" void SceneZones_addPoint(Owner *owner, Vector4 value)
{
    /* matching device: the argument is a float vector and the element a quadword, which keeps both copies. */
    Element entry = (Element)value;
    owner->entries->push_back(entry);
}
