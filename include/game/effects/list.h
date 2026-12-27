#ifndef GAME_EFFECTS_LIST_H
#define GAME_EFFECTS_LIST_H

/*
 * std::list of the compiler's own library (GCC 3.2, bits/stl_list.h), as far as the effects use it, with plain names. A list
 * is one pointer to a node without a value, which closes the ring: begin is the node behind it, end is that node itself.
 *
 * The many small steps are those of the library. The compiler decides by their number which of them it puts in place and which
 * it calls, so a shorter version does not give the same code.
 */

#include "game/types.h"

extern "C" {
void *malloc(u32);
void free(void *);
}

inline void *operator new(__SIZE_TYPE__, void *place) throw() { return place; }

/* malloc_alloc of the library. */
struct MallocMemory {
    static void *outOfMemory(u32 size);     /* calls the handler and tries again, or ends the program */

    static void *allocate(u32 size)
    {
        void *result = malloc(size);
        if (result == 0)
            result = outOfMemory(size);
        return result;
    }
    static void deallocate(void *block, u32) { free(block); }
};

/* Memory for a number of nodes. */
template <class Node> struct NodeMemory {
    static Node *allocate(u32 count) { return count == 0 ? 0 : (Node *)MallocMemory::allocate(count * sizeof(Node)); }
    static void deallocate(Node *node, u32 count)
    {
        if (count != 0)
            MallocMemory::deallocate(node, count * sizeof(Node));
    }
};

/* An empty object that stands for the memory which a list uses. */
struct ListAllocatorBase {
    ListAllocatorBase() {}
    ListAllocatorBase(const ListAllocatorBase &) {}
    ~ListAllocatorBase() {}
};
struct ListAllocator : ListAllocatorBase {
    ListAllocator() {}
    ListAllocator(const ListAllocator &other) : ListAllocatorBase(other) {}
    ~ListAllocator() {}
};

struct ListLinks {
    ListLinks *next;
    ListLinks *previous;
};

template <class T> struct ListNode : ListLinks {
    T value;
};

struct ForwardTag {};
struct TwoWayTag : ForwardTag {};

struct ListIteratorBase {
    typedef TwoWayTag Category;

    ListLinks *node;

    ListIteratorBase(ListLinks *n) : node(n) {}
    ListIteratorBase() {}
    void advance() { node = node->next; }
    void goBack() { node = node->previous; }
    bool operator==(const ListIteratorBase &other) const { return node == other.node; }
    bool operator!=(const ListIteratorBase &other) const { return node != other.node; }
};

template <class T, class Reference> struct ListIterator : ListIteratorBase {
    typedef ListIterator<T, T &> iterator;

    ListIterator(ListNode<T> *n) : ListIteratorBase(n) {}
    ListIterator() {}
    ListIterator(const iterator &other) : ListIteratorBase(other.node) {}

    Reference operator*() const { return ((ListNode<T> *)node)->value; }
    ListIterator &operator++() { this->advance(); return *this; }
    ListIterator operator++(int) { ListIterator before = *this; this->advance(); return before; }
    ListIterator &operator--() { this->goBack(); return *this; }
    ListIterator operator--(int) { ListIterator before = *this; this->goBack(); return before; }
};

template <class Iterator> inline typename Iterator::Category categoryOf(const Iterator &)
{
    return typename Iterator::Category();
}

template <class Iterator> inline s32 countSteps(Iterator from, Iterator to, ForwardTag)
{
    s32 count = 0;
    while (from != to) {
        ++from;
        ++count;
    }
    return count;
}

template <class Iterator> inline s32 distance(Iterator from, Iterator to)
{
    return countSteps(from, to, categoryOf(from));
}

template <class T> inline void destroyValue(T *value) { value->~T(); }

template <class T> struct ListMemory {
    typedef ListNode<T> Node;

    Node *node;

    ListMemory(const ListAllocator &) {}
    Node *getNode() { return NodeMemory<Node>::allocate(1); }
    void putNode(Node *old) { NodeMemory<Node>::deallocate(old, 1); }
};

template <class T> struct ListBase : ListMemory<T> {
    typedef ListNode<T> Node;

    ListBase(const ListAllocator &allocator) : ListMemory<T>(allocator)
    {
        node = getNode();
        node->next = node;
        node->previous = node;
    }
    ~ListBase()
    {
        clear();
        putNode(node);
    }
    void clear();
};

/* Frees all nodes. What the values point to stays. */
template <class T> void ListBase<T>::clear()
{
    Node *current = (Node *)node->next;
    while (current != node) {
        Node *old = current;
        current = (Node *)current->next;
        destroyValue(&old->value);
        putNode(old);
    }
    node->next = node;
    node->previous = node;
}

template <class T, class Value> inline void constructValue(T *place, const Value &value)
{
    new ((void *)place) T(value);
}

template <class T> struct List : ListBase<T> {
    typedef ListNode<T> Node;
    typedef ListIterator<T, T &> iterator;
    typedef ListIterator<T, const T &> const_iterator;

    List(const ListAllocator &allocator = ListAllocator()) : ListBase<T>(allocator) {}

    iterator begin() { return (Node *)node->next; }
    const_iterator begin() const { return (Node *)node->next; }
    iterator end() { return node; }
    const_iterator end() const { return node; }
    u32 size() const { return distance(begin(), end()); }

    /* A new node with the value, and the end of a node. */
    struct Nodes {
        static Node *make(List *list, const T &value)
        {
            Node *added = list->getNode();
            if (true)
                constructValue(&added->value, value);
            if (false)      /* the library's catch, in a program without exceptions */
                list->putNode(added);
            return added;
        }
        static void release(List *list, Node *old) { list->putNode(old); }
    };

    /* Puts the value before the position. The node comes from Source: Nodes, or a class that does the same with other calls. */
    template <class Source> iterator insertFrom(iterator position, const T &value)
    {
        Node *added = Source::make(this, value);
        added->next = position.node;
        added->previous = position.node->previous;
        position.node->previous->next = added;
        position.node->previous = added;
        return added;
    }
    iterator insert(iterator position, const T &value) { return this->template insertFrom<Nodes>(position, value); }
    void push_back(const T &value) { insert(end(), value); }

    /* Takes the value out; the answer is the position behind it. */
    template <class Source> iterator eraseWith(iterator position)
    {
        ListLinks *next = position.node->next;
        ListLinks *previous = position.node->previous;
        Node *old = (Node *)position.node;
        previous->next = next;
        next->previous = previous;
        destroyValue(&old->value);
        Source::release(this, old);
        return iterator((Node *)next);
    }
    iterator erase(iterator position) { return this->template eraseWith<Nodes>(position); }
};

#endif
