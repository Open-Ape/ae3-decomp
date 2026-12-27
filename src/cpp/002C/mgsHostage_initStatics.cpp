#include "common.h"

struct Name {
    s128 a, b;
};

/* A name seen as characters or as two quadwords. */
union NameData {
    char text[32];
    s128 q[2];
};

/* A gun model, its motion and the parts it hides. Names are inferred from the strings. */
struct Entry {
    Name model, motion;
    union {
        struct {
            const Name *parts;
            s32 count;
        };
        s128 tail;
    };
};

extern "C" {
extern const char D_006FA300[], D_006FA310[], D_006FA320[], D_006FA330[], D_006FA340[], D_006FA358[];
extern const char D_006FA368[], D_006FA378[], D_006FA388[], D_006FA398[], D_006FA3B0[], D_006FA3C0[];
extern const char D_006FA3D0[], D_006FA3E0[], D_006FA3F0[], D_006FA400[], D_006FA410[], D_006FA418[];
extern const char D_006FA428[], D_006FA438[], D_006FA448[], D_006FA458[], D_006FA468[], D_006FA470[];
extern const char D_006FA480[], D_006FA488[], D_006FA498[], D_006FA4A8[], D_006FA4B8[], D_006FA4C0[];
extern Name D_00740710[3], D_00740770[3], D_007407D0[3], D_00740830[4], D_007408B0[3];
extern Name D_00740910[4], D_00740990[3], D_007409F0[4], D_00740A70[3];
extern Entry D_00740AD0[9];
void Octaword_fromText(Name *, const char *);
}

/* Fills the table of the nine types of hostages with their model and part names when the program starts. */
extern "C" void mgsHostage_initStatics(s32 initialize, s32 priority)
{
    if (((priority ^ 0xFFFF) | (initialize ^ 1)) == 0) {
        Entry *entries = D_00740AD0;
        /* matching device: one set of quadwords is shared by entries 0 to 7 */
        s128 q0, q1, q2, q3, q4;
        Octaword_fromText(&D_00740710[0], D_006FA300);
        Octaword_fromText(&D_00740710[1], D_006FA310);
        Octaword_fromText(&D_00740710[2], D_006FA320);
        Octaword_fromText(&D_00740770[0], D_006FA330);
        Octaword_fromText(&D_00740770[1], D_006FA310);
        Octaword_fromText(&D_00740770[2], D_006FA320);
        Octaword_fromText(&D_007407D0[0], D_006FA300);
        Octaword_fromText(&D_007407D0[1], D_006FA310);
        Octaword_fromText(&D_007407D0[2], D_006FA320);
        Octaword_fromText(&D_00740830[0], D_006FA358);
        Octaword_fromText(&D_00740830[1], D_006FA310);
        Octaword_fromText(&D_00740830[2], D_006FA368);
        Octaword_fromText(&D_00740830[3], D_006FA340);
        Octaword_fromText(&D_007408B0[0], D_006FA378);
        Octaword_fromText(&D_007408B0[1], D_006FA310);
        Octaword_fromText(&D_007408B0[2], D_006FA320);
        Octaword_fromText(&D_00740910[0], D_006FA388);
        Octaword_fromText(&D_00740910[1], D_006FA310);
        Octaword_fromText(&D_00740910[2], D_006FA320);
        Octaword_fromText(&D_00740910[3], D_006FA398);
        Octaword_fromText(&D_00740990[0], D_006FA330);
        Octaword_fromText(&D_00740990[1], D_006FA310);
        Octaword_fromText(&D_00740990[2], D_006FA320);
        Octaword_fromText(&D_007409F0[0], D_006FA3B0);
        Octaword_fromText(&D_007409F0[1], D_006FA310);
        Octaword_fromText(&D_007409F0[2], D_006FA320);
        Octaword_fromText(&D_007409F0[3], D_006FA340);
        Octaword_fromText(&D_00740A70[0], D_006FA3C0);
        Octaword_fromText(&D_00740A70[1], D_006FA310);
        Octaword_fromText(&D_00740A70[2], D_006FA320);

        Entry e0, e1, e2, e3, e4, e5, e6, e7, e8;
        Octaword_fromText(&e0.model, D_006FA3D0);
        Octaword_fromText(&e0.motion, D_006FA3E0);
        e0.count = 3;
        e0.parts = D_00740710;
        /* matching device: entries 0 and 7 load the quadwords out of order, which sets the register of each one */
        q1 = e0.model.b;
        q2 = e0.motion.a;
        q3 = e0.motion.b;
        q0 = e0.model.a;
        /* matching device: the character view makes the later loads wait for this store, as in retail */
        ((NameData *)&D_00740AD0[0].model)->q[0] = q0;
        q4 = e0.tail;
        entries[0].model.b = q1;
        entries[0].motion.a = q2;
        entries[0].motion.b = q3;
        entries[0].tail = q4;
        Octaword_fromText(&e1.model, D_006FA3F0);
        Octaword_fromText(&e1.motion, D_006FA400);
        e1.parts = D_00740770;
        e1.count = 3;
        q0 = e1.model.a;
        q1 = e1.model.b;
        q2 = e1.motion.a;
        q3 = e1.motion.b;
        q4 = e1.tail;
        entries[1].model.a = q0;
        entries[1].model.b = q1;
        entries[1].motion.a = q2;
        entries[1].motion.b = q3;
        entries[1].tail = q4;
        Octaword_fromText(&e2.model, D_006FA410);
        Octaword_fromText(&e2.motion, D_006FA418);
        e2.parts = D_007407D0;
        e2.count = 3;
        q0 = e2.model.a;
        q1 = e2.model.b;
        q2 = e2.motion.a;
        q3 = e2.motion.b;
        q4 = e2.tail;
        entries[2].model.a = q0;
        entries[2].model.b = q1;
        entries[2].motion.a = q2;
        entries[2].motion.b = q3;
        entries[2].tail = q4;
        Octaword_fromText(&e3.model, D_006FA428);
        Octaword_fromText(&e3.motion, D_006FA438);
        e3.parts = D_00740830;
        e3.count = 4;
        q0 = e3.model.a;
        q1 = e3.model.b;
        q2 = e3.motion.a;
        q3 = e3.motion.b;
        q4 = e3.tail;
        entries[3].model.a = q0;
        entries[3].model.b = q1;
        entries[3].motion.a = q2;
        entries[3].motion.b = q3;
        entries[3].tail = q4;
        Octaword_fromText(&e4.model, D_006FA448);
        Octaword_fromText(&e4.motion, D_006FA458);
        e4.parts = D_007408B0;
        e4.count = 3;
        q0 = e4.model.a;
        q1 = e4.model.b;
        q2 = e4.motion.a;
        q3 = e4.motion.b;
        q4 = e4.tail;
        entries[4].model.a = q0;
        entries[4].model.b = q1;
        entries[4].motion.a = q2;
        entries[4].motion.b = q3;
        entries[4].tail = q4;
        Octaword_fromText(&e5.model, D_006FA468);
        Octaword_fromText(&e5.motion, D_006FA470);
        e5.parts = D_00740910;
        e5.count = 4;
        q0 = e5.model.a;
        q1 = e5.model.b;
        q2 = e5.motion.a;
        q3 = e5.motion.b;
        q4 = e5.tail;
        entries[5].model.a = q0;
        entries[5].model.b = q1;
        entries[5].motion.a = q2;
        entries[5].motion.b = q3;
        entries[5].tail = q4;
        Octaword_fromText(&e6.model, D_006FA480);
        Octaword_fromText(&e6.motion, D_006FA488);
        e6.parts = D_00740990;
        e6.count = 3;
        q0 = e6.model.a;
        q1 = e6.model.b;
        q2 = e6.motion.a;
        q3 = e6.motion.b;
        q4 = e6.tail;
        entries[6].model.a = q0;
        entries[6].model.b = q1;
        entries[6].motion.a = q2;
        entries[6].motion.b = q3;
        entries[6].tail = q4;
        Octaword_fromText(&e7.model, D_006FA498);
        Octaword_fromText(&e7.motion, D_006FA4A8);
        e7.parts = D_007409F0;
        e7.count = 4;
        q0 = e7.model.a;
        q1 = e7.model.b;
        q2 = e7.motion.a;
        q4 = e7.tail;
        q3 = e7.motion.b;
        entries[7].model.a = q0;
        entries[7].model.b = q1;
        entries[7].motion.a = q2;
        entries[7].motion.b = q3;
        entries[7].tail = q4;
        Octaword_fromText(&e8.model, D_006FA4B8);
        Octaword_fromText(&e8.motion, D_006FA4C0);
        e8.parts = D_00740A70;
        e8.count = 3;
        entries[8] = e8;
    }
}
