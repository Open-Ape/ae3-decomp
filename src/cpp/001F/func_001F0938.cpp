// Insert an element at the front of the object's list member.
struct T {
    void *p;
    T(void *q) : p(q) {}
    T(const T &o) : p(o.p) {}
};
extern "C" void *func_0044E420(unsigned int n);
inline void *operator new(unsigned int, void *p) throw() { return p; }

struct Node {
    Node *next;
    Node *prev;
    T data;
};

struct Iter {
    Node *node;
    Iter(Node *n) : node(n) {}
    Iter(const Iter &o) : node(o.node) {}
};

struct List {
    Node *node;
    Node *create_node(const T &x) {
        Node *p = (Node *)func_0044E420(sizeof(Node));
        new (&p->data) T(x);
        return p;
    }
    Iter begin() { return Iter(node->next); }
    Iter insert(Iter pos, const T &x) {
        Node *tmp = create_node(x);
        tmp->next = pos.node;
        tmp->prev = pos.node->prev;
        pos.node->prev->next = tmp;
        pos.node->prev = tmp;
        return tmp;
    }
    void push_front(const T &x) { insert(begin(), x); }
};

struct Obj {
    char pad[4];
    List list;
};



extern "C" void func_001F0938(Obj *o, void *x)
{
    o->list.insert(o->list.begin(), x);
}
