// Walks a callback list (obj+0xC) calling each node's function with (arg, obj, node->arg); an exception thrown by a
// callback is caught and dropped (catch (...) landing pad: __cxa_begin_catch __cxa_begin_catch, __cxa_end_catch
// __cxa_end_catch), and the function has an empty exception specification (_Unwind_Resume /
// __cxa_call_unexpected pad).
typedef int s32;

struct Node {
    Node *next;
    void (*func)(s32, void *, s32);
    s32 arg;
};

struct Obj {
    char pad[0xC];
    Node *head;
};

extern "C" void std_ios_base_M_call_callbacks(Obj *obj, s32 a1) throw() {
    for (Node *n = obj->head; n != 0; n = n->next) {
        try {
            n->func(a1, obj, n->arg);
        } catch (...) {
        }
    }
}
