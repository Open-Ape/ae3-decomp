extern "C" {
extern char State_eaves_vtable[];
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

struct State_eaves : Base {
    char pad[0x48 - sizeof(Base)];
    Member *member;
    ~State_eaves() {
        table = State_eaves_vtable;
        Member *p = member;
        if (p) {
            p->~Member();
            _ZdlPv(p);
        }
    }
};

extern "C" void State_eaves_destruct(State_eaves *self) {
    self->~State_eaves();
}
