extern "C" {
extern char D_006B25D8[];
void func_00325A74(void *) throw();
}

struct Base {
    void *table;
    ~Base() { func_00325A74(this); }
};

struct Object : Base {
    char pad[0x168 - sizeof(Base)];
    char *member;
    ~Object() {
        table = D_006B25D8;
        member[0x84] = 0;
    }
};

extern "C" void func_00592174(Object *self) {
    self->~Object();
}
