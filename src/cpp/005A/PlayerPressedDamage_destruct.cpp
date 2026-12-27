extern "C" {
extern char PlayerPressedDamage_vtable[], PlayerState_vtable[];
void PlayerBody_setUntouchable(void *, float) throw();
void PlayerState_deleteInner(void *) throw();
}
struct Base {
    void *table;
    ~Base() {
        table = PlayerState_vtable;
        PlayerState_deleteInner(this);
    }
};
struct Object : Base {
    char pad[0x1C];
    void *target;
    ~Object() {
        void *p = target;
        table = PlayerPressedDamage_vtable;
        PlayerBody_setUntouchable(p, 1.5f);
    }
};
extern "C" void PlayerPressedDamage_destruct(Object *obj) { obj->~Object(); }
