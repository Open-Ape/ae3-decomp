extern "C" {
extern char State_majin_stage_vtable[];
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

struct State_majin_stage : Base {
    char pad[0x40 - sizeof(Base)];
    Member *member;
    ~State_majin_stage() {
        table = State_majin_stage_vtable;
        Member *p = member;
        if (p) {
            p->~Member();
            _ZdlPv(p);
        }
    }
};

extern "C" void State_majin_stage_destruct(State_majin_stage *self) {
    self->~State_majin_stage();
}
