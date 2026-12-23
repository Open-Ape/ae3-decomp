extern "C" void free(void *) throw();

struct Element { char data[48]; };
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
extern "C" void func_00514D88(Buffer *p) { p->~Buffer(); }
