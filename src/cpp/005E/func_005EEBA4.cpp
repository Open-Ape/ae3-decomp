extern "C" {
extern char D_006B59E0[];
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

struct Object : Base {
    char pad[0x44 - sizeof(Base)];
    Member *member;
    ~Object() {
        table = D_006B59E0;
        Member *p = member;
        if (p) {
            p->~Member();
            _ZdlPv(p);
        }
    }
};

extern "C" void func_005EEBA4(Object *self) {
    self->~Object();
}
