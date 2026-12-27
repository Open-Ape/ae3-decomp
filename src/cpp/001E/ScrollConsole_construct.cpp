// ScrollConsole_construct: copies a 0x50-byte block into the owner, then creates its 0x44-byte queue object (operator new =
// operator_new; deque<int> member built by _Deque_base(alloc, 0) = deque_construct_base_ConsoleLine, member at 0x34 by ConsoleHandle_construct)
// and stores it at owner+0x50. The two flags at 0x3C/0x3D are bool (char fields give other store dependencies).
typedef unsigned int size_t;
struct allocator { allocator() throw() {} };
template <class _Tp> struct deque;
struct Sub;
extern "C" {
void *operator_new(size_t n);
void deque_construct_base_ConsoleLine(deque<int> *d, const allocator &a, size_t n) throw();
void ConsoleHandle_construct(Sub *s, int n) throw();
}
template <class _Tp>
struct _Deque_iterator {
    _Tp *_M_cur;
    _Tp *_M_first;
    _Tp *_M_last;
    _Tp **_M_node;
};
template <class _Tp>
struct deque {
    _Tp **_M_map;
    size_t _M_map_size;
    _Deque_iterator<_Tp> _M_start;
    _Deque_iterator<_Tp> _M_finish;
    deque(const allocator &__a = allocator()) { deque_construct_base_ConsoleLine(this, __a, 0); }
};
struct Sub {
    int f0;
    Sub() { ConsoleHandle_construct(this, 0); }
};
struct Owner;
struct Queue {
    int f0, f4;
    deque<int> d;
    Owner *owner;
    Sub sub;
    int f38;
    bool b3C, b3D;
    int f40;
    static void *operator new(size_t n) { return operator_new(n); }
    Queue(Owner *o) { f4 = 0; f0 = 0; owner = o; f38 = 1; b3D = true; b3C = true; f40 = 0; }
};
struct Data {
    int w[20];
} __attribute__((aligned(16)));
struct Owner {
    Data data;
    Queue *q;
};

extern "C" void ScrollConsole_construct(Owner *self, const Data *src)
{
    self->data = *src;
    self->q = new Queue(self);
}
