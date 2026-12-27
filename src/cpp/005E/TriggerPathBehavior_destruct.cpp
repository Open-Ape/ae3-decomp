extern "C" {
extern char TriggerPathBehavior_vtable[];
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

struct TriggerPathBehavior : Base {
    char pad[0x44 - sizeof(Base)];
    Member *member;
    ~TriggerPathBehavior() {
        table = TriggerPathBehavior_vtable;
        Member *p = member;
        if (p) {
            p->~Member();
            _ZdlPv(p);
        }
    }
};

extern "C" void TriggerPathBehavior_destruct(TriggerPathBehavior *self) {
    self->~TriggerPathBehavior();
}
