/* matching device: -fforce-addr keeps the deque address in the loop header. */
struct Iterator {
    void **current;
    void **first;
    void **last;
    void ***node;

    Iterator() : current(0), first(0), last(0), node(0) {}
    Iterator(void **c, void **f, void **l, void ***n)
        : current(c), first(f), last(l), node(n) {}
    Iterator(const Iterator &it)
        : current(it.current), first(it.first), last(it.last), node(it.node) {}
};

struct Queue {
    void ***map;
    int size;
    Iterator start, finish;

    Iterator begin() { return Iterator(start.current, start.first, start.last, start.node); }
    Iterator end() { return Iterator(finish.current, finish.first, finish.last, finish.node); }
};

extern "C" {
extern Queue D_007450B0;
Iterator *deque_incrementIterator_SeEntityHolder(Iterator *) throw();
void SeEntityHolder_update(void *);
}

/* Updates the sound holders of all objects, once per picture. */
extern "C" void seEntityHolders_update()
{
    Iterator it;
    for (it = D_007450B0.begin(); it.current != D_007450B0.end().current; deque_incrementIterator_SeEntityHolder(&it))
        SeEntityHolder_update(*it.current);
}
