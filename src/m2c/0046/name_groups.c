typedef struct { unsigned int data[8]; } Name;
extern void Octaword_fromText(Name *, const char *);
extern void func_002767D8(void *, Name *, int);
extern const char D_006BD378[];
extern const char D_006BD388[];
extern const char D_006BD398[];
extern const char D_006BD3B0[];
extern const char D_006BD3C0[];
extern const char D_006BD3D0[];
extern const char D_006BD3E0[];
extern const char D_006BD3F8[];

void func_00462C7C(void **self, int mode)
{
    Name left[4], right[4];
    Name *next = left;
    register Name *leftLast __asm__("s6") = &left[3];
    int special = 0;
    unsigned i;

    Octaword_fromText(next++, D_006BD378);
    Octaword_fromText(next++, D_006BD388);
    Octaword_fromText(next++, D_006BD398);
    Octaword_fromText(next++, D_006BD3B0);
    Octaword_fromText(&right[0], D_006BD3C0);
    Octaword_fromText(&right[1], D_006BD3D0);
    Octaword_fromText(&right[2], D_006BD3E0);
    Octaword_fromText(&right[3], D_006BD3F8);
    if (mode == 2) {
        special = 1;
        mode = 0;
    }
    for (i = 0; i < 4; i++)
        func_002767D8(self[56], &left[i], mode == 0);
    for (i = 0; i < 4; i++)
        func_002767D8(self[56], &right[i], mode == 1);
    if (special) {
        func_002767D8(self[56], leftLast, 0);
        func_002767D8(self[56], &right[3], 1);
    }
}
