extern "C" {
extern char State_majin_jar_vtable[];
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

struct State_majin_jar : Base {
    char pad[0x40 - sizeof(Base)];
    Member *member;
    ~State_majin_jar() {
        table = State_majin_jar_vtable;
        Member *p = member;
        if (p) {
            p->~Member();
            _ZdlPv(p);
        }
    }
};

/* Destructor of the state of the jar of the genie; destroys its inner state machine too. */
extern "C" void State_majin_jar_destruct(State_majin_jar *self) {
    self->~State_majin_jar();
}
