extern "C" {
extern char D_006AD538[];
void func_004C9964(char *, char *, int) throw();
void func_004CA9F8(void *) throw();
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
        table = D_006AD538;
        char *p = member;
        if (p) {
            char *first = ((char **)p)[0];
            char *last = ((char **)p)[1];
            func_004C9964(first, last, 0);
            func_004CA9F8(p);
            _ZdlPv(p);
        }
    }
};

extern "C" void func_001E29B4(Object *self) {
    self->~Object();
}
