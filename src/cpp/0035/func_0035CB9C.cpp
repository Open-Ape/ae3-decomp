extern "C" {
extern char D_006B3EC0[];
void func_005B62E0(void *) throw();
void _ZdlPv(void *) throw();
void func_001EF33C(void *) throw();
}

struct Base {
    void *table;
    ~Base() { func_001EF33C(this); }
};

struct Object : Base {
    char pad[0x14 - sizeof(Base)];
    char *member;
    ~Object() {
        table = D_006B3EC0;
        char *p = member;
        if (p) {
            func_005B62E0(p);
            _ZdlPv(p);
            member = 0;
        }
    }
};

extern "C" void func_0035CB9C(Object *self) {
    self->~Object();
}
