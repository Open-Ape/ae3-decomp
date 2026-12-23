extern "C" {
extern char DragPathBehavior_vtable[];
void func_00378B88(void *) throw();
void _ZdlPv(void *) throw();
void func_00378190(void *) throw();
}

struct Member {
    ~Member() { func_00378B88(this); }
};

struct Base {
    void *table;
    ~Base() { func_00378190(this); }
};

struct DragPathBehavior : Base {
    char pad[0x4C - sizeof(Base)];
    Member *member;
    ~DragPathBehavior() {
        table = DragPathBehavior_vtable;
        Member *p = member;
        if (p) {
            p->~Member();
            _ZdlPv(p);
        }
    }
};

extern "C" void DragPathBehavior_destruct(DragPathBehavior *self) {
    self->~DragPathBehavior();
}
