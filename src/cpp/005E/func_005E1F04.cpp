extern "C" {
extern char D_006B5420[];
void func_00378190(void *) throw();
}

struct Base {
    void *table;
    ~Base() { func_00378190(this); }
};

struct Object : Base {
    char pad[0x14 - sizeof(Base)];
    char *member;
    ~Object() {
        table = D_006B5420;
        *(int *)(member + 0x1A0) = 0;
    }
};

extern "C" void func_005E1F04(Object *self) {
    self->~Object();
}
