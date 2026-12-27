extern "C" {
extern char Camera_vtable[];
void CameraRequestList_destruct(void *) throw();
void _ZdlPv(void *) throw();
}
struct Base {
    void *table;
    ~Base() {}

};
struct Object : Base {
    char pad[144 - sizeof(Base)];
    void *member;
    ~Object() {
        table = Camera_vtable;
        void *p = member;
        if (p) {
            CameraRequestList_destruct(p);
            _ZdlPv(p);
        }
    }
};
/* Deletes the list of requests of a camera; destructor for an object that is not freed. */
extern "C" void Camera_destruct(Object *p) { p->~Object(); }
