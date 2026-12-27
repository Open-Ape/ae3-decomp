#ifndef GAME_PLAYER_GADGET_KIND_H
#define GAME_PLAYER_GADGET_KIND_H

/* The gadgets by number. The texts are the names of their models and motions (gadget_getKindName). */
enum GadgetKind {
    GADGET_HANDS = 0,       /* "hnd": no gadget, he hits with the hands */
    GADGET_CLUB = 1,        /* "clb": Stun Club */
    GADGET_NET = 2,         /* "net": Monkey Net */
    GADGET_RADAR = 3,       /* "rad": Monkey Radar */
    GADGET_HOOP = 4,        /* "hop": Dash Hoop */
    GADGET_SLINGSHOT = 5,   /* "slg": Slingback Shooter */
    GADGET_CAR = 6,         /* "rcc": RC Car */
    GADGET_FLYER = 7,       /* "fly": Sky Flyer */
    GADGET_WATER = 11,      /* "wjt": the net under water */
    GADGET_COUNT = 12,
    GADGET_WEAPON = 13,     /* the weapon of a costume */
    GADGET_NONE = 14        /* nothing is chosen */
};

#endif
