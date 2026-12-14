extern "C" {
extern char D_006B1B28[];
void func_00325A74(void *) throw();
}

struct Base {
    void *table;
    ~Base() { func_00325A74(this); }
};

struct Object : Base {
    char pad[0x20 - sizeof(Base)];
    char *member;
    ~Object() {
        table = D_006B1B28;
        char *p = *(char **)(member + 0x41C);
        *(int *)(p + 0xE0) = 0;
        *(int *)(p + 0xD8) = 0;
    }
};

extern "C" void func_005808E8(Object *self) {
    self->~Object();
}
