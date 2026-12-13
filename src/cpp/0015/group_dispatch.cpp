// Each pass calls a different virtual method on every item. The callbacks may change the end pointer.
namespace {
struct Item {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
};
struct List {
    Item **first;
    Item **last;
};
struct Iterator {
    Item **current;
    Iterator(Item **p) : current(p) {}
    void operator++() { ++current; }
    Item *operator*() const { return *current; }
    bool operator!=(const Iterator &other) const { return current != other.current; }
};
struct Group { List *items; };
}

extern "C" void func_0015A7C0(Group *group) {
    Iterator it = group->items->first;
    for (; it != group->items->last; ++it)
        (*it)->slot0();
}

extern "C" void func_0015A830(Group *group) {
    Iterator it = group->items->first;
    for (; it != group->items->last; ++it)
        (*it)->slot1();
}

extern "C" void func_0015A8A0(Group *group) {
    Iterator it = group->items->first;
    for (; it != group->items->last; ++it)
        (*it)->slot2();
}

extern "C" void func_0015A910(Group *group) {
    Iterator it = group->items->first;
    for (; it != group->items->last; ++it)
        (*it)->slot3();
}

extern "C" void func_0015A980(Group *group) {
    Iterator it = group->items->first;
    for (; it != group->items->last; ++it)
        (*it)->slot4();
}

extern "C" void func_0015A9F0(Group *group) {
    Iterator it = group->items->first;
    for (; it != group->items->last; ++it)
        (*it)->slot5();
}
