extern "C" {
void BufferedPosture_destruct(void *) throw();
extern char Seesaw_vtable[];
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

struct Seesaw : Base {
    char pad[0x180 - sizeof(Base)];
    Member *member;
    ~Seesaw() {
        table = Seesaw_vtable;
        Member *p = member;
        if (p) {
            p->~Member();
            _ZdlPv(p);
        }
        BufferedPosture_destruct((char *)this + 0x90);
    }
};

extern "C" void Seesaw_destruct(Seesaw *self) {
    self->~Seesaw();
}
