typedef struct { unsigned int low __attribute__((mode(TI))), high __attribute__((mode(TI))); } Name;
extern int Octaword_fromText(Name *, const char *);
extern Name D_007416C0[];
extern const char D_006FE8C8[], D_006FE8E0[], D_006FE8F0[], D_006FE908[];

/* Fills the table with the four idle motions of the player when the program starts. */
void mgsPlayerActions_initStatics(int init, int priority)
{
    if (((priority ^ 65535) | (init ^ 1)) == 0) {
        Octaword_fromText(&D_007416C0[0], D_006FE8C8);
        Octaword_fromText(&D_007416C0[1], D_006FE8E0);
        Octaword_fromText(&D_007416C0[2], D_006FE8F0);
        register Name *last __asm__("a0") = &D_007416C0[3];
        Octaword_fromText(last, D_006FE908);
        __asm__ volatile ("" ::: "memory");
    }
}

extern const char D_006BDFA0[], D_006BDFB8[], D_006BDFD0[], D_006BDFE8[], D_006BE000[], D_006BE018[];

