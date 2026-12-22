extern "C" {
extern char D_006AD570[];
void func_0046327C(char *, char *, int) throw();
void func_004632AC(char *, int) throw();
void func_001ECE70(void *) throw();
void _ZdlPv(void *) throw();
void func_001EF33C(void *) throw();
}

struct Base {
    void *table;
    ~Base() { func_001EF33C(this); }
};

struct Object : Base {
#ifdef VERSION_SCPS_15096
    char pad[0xD4 - sizeof(Base)];
#else
    char pad[0xB4 - sizeof(Base)];
#endif
    char *first, *last, *end;
    char gap[0x38];
    char *member;
    ~Object() {
        table = D_006AD570;
        char *p = member;
        if (p) {
            func_001ECE70(p);
            _ZdlPv(p);
            member = 0;
        }
        func_0046327C(first, last, 0);
        func_004632AC(first, (end - first) >> 4);
    }
};

extern "C" void func_001E3158(Object *self) {
    self->~Object();
}
