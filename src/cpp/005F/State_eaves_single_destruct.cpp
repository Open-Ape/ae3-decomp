extern "C" {
extern char State_eaves_single_vtable[];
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

struct State_eaves_single : Base {
    char pad[0x48 - sizeof(Base)];
    Member *member;
    ~State_eaves_single() {
        table = State_eaves_single_vtable;
        Member *p = member;
        if (p) {
            p->~Member();
            _ZdlPv(p);
        }
    }
};

extern "C" void State_eaves_single_destruct(State_eaves_single *self) {
    self->~State_eaves_single();
}
