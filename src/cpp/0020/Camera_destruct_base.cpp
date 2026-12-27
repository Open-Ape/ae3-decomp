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
/* Frees the list of requests, the common part of every camera, when a camera is destroyed. */
extern "C" void Camera_destruct_base(Object *p) { p->~Object(); }
