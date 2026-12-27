extern "C" {
extern char LaserState_vtable[];
void EntityState_destruct_base(void *) throw();
}

struct Base {
    void *table;
    ~Base() { EntityState_destruct_base(this); }
};

struct LaserState : Base {
    char pad[0x14 - sizeof(Base)];
    char *member;
    ~LaserState() {
        table = LaserState_vtable;
        *(int *)(member + 0x1A0) = 0;
    }
};

extern "C" void LaserState_destruct(LaserState *self) {
    self->~LaserState();
}
