extern "C" {
extern char DragPathBehavior_vtable[];
void EntityStateMachineHandle_destruct(void *) throw();
void _ZdlPv(void *) throw();
void EntityState_destruct_base(void *) throw();
}

struct Member {
    ~Member() { EntityStateMachineHandle_destruct(this); }
};

struct Base {
    void *table;
    ~Base() { EntityState_destruct_base(this); }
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
