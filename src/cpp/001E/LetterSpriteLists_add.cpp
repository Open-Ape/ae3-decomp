#include "common.h"

typedef unsigned int size_t;
inline void *operator new(size_t, void *p) throw() { return p; }

namespace std {
void __throw_out_of_range(const char *);
}

extern "C" char D_006DBF60[];
extern "C" void *malloc_alloc_allocate(u32);

#ifdef VERSION_SCPS_15096
/* The Japanese version keeps the payloads of each place in a vector instead of a circular list. */
struct Handles {
    void **start, **finish, **limit;
    inline void push_back(void *const &value);
};

extern "C" void vector_insert_LetterSprite(Handles *self, void **position, void *const &value) throw(); /* _M_insert_aux */

inline void Handles::push_back(void *const &value)
{
    if (finish != limit) {
        new (finish) (void *)(value);
        ++finish;
    } else {
        vector_insert_LetterSprite(this, finish, value);
    }
}

struct Lists_001EACDC {
    u8 pad[4];
    Handles **start, **finish, **limit;

    Handles *&at(u32 index) const
    {
        if (index >= (u32)(finish - start))
            std::__throw_out_of_range(D_006DBF60);
        return start[index];
    }
};

/* Adds a letter to the list of the page of the font in which its picture stands. */
extern "C" void LetterSpriteLists_add(Lists_001EACDC *self, void *value, u32 index)
{
    self->at(index)->push_back(value);
}
#else
/* A checked array lookup selects a circular list. The payload is inferred to be a handle. */
struct Handle {
    void *value;
    Handle(void *p) : value(p) {}
    Handle(const Handle &other) : value(other.value) {}
};

struct Node {
    Node *next, *prev;
    Handle data;
};

struct Iterator {
    Node *node;
    Iterator() {}
    Iterator(const Iterator &it) : node(it.node) {}
};

struct List {
    Node *end;
};

struct Lists_001EACDC {
    u8 pad[4];
    List **start, **finish, **limit;

    List *&at(u32 index) const
    {
        if (index >= (u32)(finish - start))
            std::__throw_out_of_range(D_006DBF60);
        return start[index];
    }
};

/* Adds a letter to the list of the page of the font in which its picture stands. */
extern "C" void LetterSpriteLists_add(Lists_001EACDC *self, void *value, u32 index)
{
    /* matching device: keep the returned iterator slot before the insertion position and payload. */
    Iterator result, pos;
    Handle handle(value);
    pos.node = self->at(index)->end;
    Node *node = (Node *)malloc_alloc_allocate(sizeof(Node));
    new (&node->data) Handle(handle);
    node->next = pos.node;
    node->prev = pos.node->prev;
    pos.node->prev->next = node;
    pos.node->prev = node;
    result.node = node;
}
#endif
