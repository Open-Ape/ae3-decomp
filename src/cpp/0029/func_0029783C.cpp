extern "C" {
extern char D_006AFF08[];
void func_002A7AF8(void *) throw();
void _ZdlPv(void *) throw();
void func_0052A4E0(void *) throw();
}

struct Member {
    ~Member() { func_002A7AF8(this); }
};

struct Base {
    void *table;
    ~Base() { func_0052A4E0(this); }
};

struct Object : Base {
    char pad[0x140 - sizeof(Base)];
    Member *member;
    ~Object() {
        table = D_006AFF08;
        Member *p = member;
        if (p) {
            p->~Member();
            _ZdlPv(p);
        }
    }
};

extern "C" void func_0029783C(Object *self) {
    self->~Object();
}
