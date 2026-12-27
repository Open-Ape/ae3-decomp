extern "C" {
extern char DemoChunkHandler_vtable[], DemoChunkHandlerRing_vtable[];
extern signed char D_0072D3A0;
struct List { void *vtable; int size; };
extern List D_0072D448;
void DemoChunkHandlerRing_remove(List *, void *) throw();
void DemoChunkHandlerLink_destruct(void *) throw();
}
struct Link {
    int value;
    ~Link() { DemoChunkHandlerLink_destruct(this); }
};
struct Object {
    void *vtable;
    Link link;
    ~Object() {
        vtable = DemoChunkHandler_vtable;
        if (!D_0072D3A0) {
            D_0072D448.vtable = DemoChunkHandlerRing_vtable;
            D_0072D448.size = 0;
            D_0072D3A0 = 1;
        }
        DemoChunkHandlerRing_remove(&D_0072D448, this);
    }
};
/* Takes a handler out of the ring of all handlers, for derived classes. */
extern "C" void DemoChunkHandler_destruct_base(Object *obj) { obj->~Object(); }
