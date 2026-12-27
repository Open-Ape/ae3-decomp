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

/* Frees the state of the music task; this closes the sequence only if the music came from a single .mid file. */
extern "C" void BgmTask_destruct(Object *self) {
    self->~Object();
}
