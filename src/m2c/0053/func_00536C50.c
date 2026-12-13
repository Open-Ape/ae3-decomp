struct Object {
    void *member;
    char unknown[0x18];
    int first_id;
    int second_id;
};

/* Weak linkage is a code-generation hypothesis: it preserves the retail conditional load; original linkage is unknown. */
extern void *D_006A5B08 __attribute__((weak));
extern void *_Znwj(unsigned int size);
extern void _ZdlPv(void *object);
extern void func_0038ADB4(void *manager);
extern void func_0038B048(void *manager, int id);
extern void func_0038D4FC(void *member);

static inline void release_id(int *id)
{
    if (*id == -1)
        return;
    if (D_006A5B08 == 0) {
        void *manager = _Znwj(0x1000);
        func_0038ADB4(manager);
        D_006A5B08 = manager;
    }
    func_0038B048(D_006A5B08, *id);
    *id = -1;
}

void func_00536C50(struct Object *object)
{
    void *member;
    release_id(&object->first_id);
    release_id(&object->second_id);
    func_0038D4FC(object->member);
    member = object->member;
    if (member) {
        func_0038D4FC(member);
        _ZdlPv(member);
    }
}
