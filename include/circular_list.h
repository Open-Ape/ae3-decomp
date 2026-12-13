#ifndef AE3_CIRCULAR_LIST_H
#define AE3_CIRCULAR_LIST_H

// The virtual accessor locates the embedded links in each node.
namespace CircularList {
struct Node;
struct Link {
    Node *previous;
    Node *next;
};

struct List {
    virtual Link *link(Node *);
    Node *head;
};
}

#endif
