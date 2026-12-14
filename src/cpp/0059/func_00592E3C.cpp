extern "C" {
extern char D_006B2700[];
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
        table = D_006B2700;
        member[0x84] = 0;
    }
};

extern "C" void func_00592E3C(Object *self) {
    self->~Object();
}
