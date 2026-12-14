extern "C" {
extern char D_006AD7B8[];
void func_003590A8(void *) throw();
void func_004CF5C8(void *) throw();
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
        table = D_006AD7B8;
        func_003590A8(this);
        char *p = member;
        if (p) {
            func_004CF5C8(p);
            _ZdlPv(p);
        }
    }
};

extern "C" void func_001EEAFC(Object *self) {
    self->~Object();
}
