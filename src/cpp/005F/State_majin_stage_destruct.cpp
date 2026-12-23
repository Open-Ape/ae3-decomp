extern "C" {
extern char State_majin_stage_vtable[];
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
