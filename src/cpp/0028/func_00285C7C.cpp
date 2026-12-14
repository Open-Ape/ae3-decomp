// Each pass calls a different virtual method on every item. The callbacks may change the end pointer.
namespace {
struct Item {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2(int, int) = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
};
struct List {
    Item **first;
    Item **last;
    int pad, value;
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

extern "C" void func_00285C7C(Group *group, int arg) {
    List *items = group->items;
    Iterator it = items->first;
    for (; it != items->last; ++it)
        (*it)->slot2(items->value, arg);
}
