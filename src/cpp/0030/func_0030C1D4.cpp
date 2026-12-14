typedef float f32;
extern "C" char D_006B0B80[];
void *operator new(unsigned);

/* owner is a const member: its store is ordered against the frame restores */
struct State {
    void *table;
    void *const owner;
    char pad[0x28];
    f32 scale;
    char tail[12];
    State(void *o) : owner(o) {
        table = D_006B0B80;
        scale = -1.0f;
    }
};

extern "C" State *func_0030C1D4(void *owner) {
    return new State(owner);
}
