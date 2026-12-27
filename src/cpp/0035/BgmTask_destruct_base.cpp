extern "C" {
extern char BgmTask_vtable[];
void BgmTaskState_destruct(void *) throw();
void _ZdlPv(void *) throw();
void CTask_destruct_base(void *) throw();
}

struct Base {
    void *table;
    ~Base() { CTask_destruct_base(this); }
};

struct Object : Base {
    char pad[0x14 - sizeof(Base)];
    char *member;
    ~Object() {
        table = BgmTask_vtable;
        char *p = member;
        if (p) {
            BgmTaskState_destruct(p);
            _ZdlPv(p);
            member = 0;
        }
    }
};

/* Frees the state of the music task; the copy of the destructor for derived classes. */
extern "C" void BgmTask_destruct_base(Object *self) {
    self->~Object();
}
