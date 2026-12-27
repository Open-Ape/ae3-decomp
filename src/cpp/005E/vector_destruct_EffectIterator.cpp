extern "C" void free(void *) throw();

struct Element { char data[4]; };
struct Storage {
    Element *first, *last, *limit;
    ~Storage() {
        if (limit - first)
            free(first);
    }
};
struct Buffer : Storage {
    ~Buffer() {
        for (Element *p = first; p != last; ++p)
            p->~Element();
    }
};
/* Frees the vector for the places of finished effects. */
extern "C" void vector_destruct_EffectIterator(Buffer *p) { p->~Buffer(); }
