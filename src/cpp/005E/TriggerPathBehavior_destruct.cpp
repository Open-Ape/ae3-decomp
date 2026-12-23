extern "C" {
extern char TriggerPathBehavior_vtable[];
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
