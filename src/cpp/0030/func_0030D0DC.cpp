typedef float f32;
extern "C" char D_006B0FC0[];
void *operator new(unsigned);

/* owner is a const member: its store is ordered against the frame restores */
struct State {
    void *table;
    void *const owner;
    f32 scale;
    char tail[4];
    State(void *o) : owner(o) {
        table = D_006B0FC0;
        scale = -1.0f;
    }
};

extern "C" State *func_0030D0DC(void *owner) {
    return new State(owner);
}
