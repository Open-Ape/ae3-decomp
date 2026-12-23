extern "C" {
extern char EntityState_006B63D0_vtable[];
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

struct EntityState_006B63D0 : Base {
    char pad[0x40 - sizeof(Base)];
    Member *member;
    ~EntityState_006B63D0() {
        table = EntityState_006B63D0_vtable;
        Member *p = member;
        if (p) {
            p->~Member();
            _ZdlPv(p);
        }
    }
};

extern "C" void EntityState_006B63D0_destruct(EntityState_006B63D0 *self) {
    self->~EntityState_006B63D0();
}
