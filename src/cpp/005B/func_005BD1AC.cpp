// func_005BD1AC: finds "player" (D_00715B70) through the stage (virtual +8) and returns whether its kind (virtual +0)
// is one of 7, 8, 10, 14, 17, 21, 22 or 34.
typedef unsigned int u128 __attribute__((mode(TI)));
struct Actor {
    virtual int Kind();
};
struct Stage {
    virtual void v00();
    virtual void v04();
    virtual Actor *Find(u128 name);
};
extern "C" Stage *func_00221644(void);
extern const u128 D_00715B70;
extern "C" int func_005BD1AC(void)
{
    Stage *stage = func_00221644();
    if (stage) {
        Actor *a = stage->Find(D_00715B70);
        if (a) {
            switch (a->Kind()) {
            case 7: case 8: case 10: case 14: case 17: case 21: case 22: case 34:
                return 1;
            }
        }
    }
    return 0;
}
