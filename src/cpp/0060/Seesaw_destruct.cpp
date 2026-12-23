extern "C" {
void func_00603860(void *) throw();
extern char Seesaw_vtable[];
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
        func_00603860((char *)this + 0x90);
    }
};

extern "C" void Seesaw_destruct(Seesaw *self) {
    self->~Seesaw();
}
