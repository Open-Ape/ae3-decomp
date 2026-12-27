#ifndef GAME_MENUS_SHOP_MENU_H
#define GAME_MENUS_SHOP_MENU_H

/*
 * The four shops of the shopping area: the variety shop (food, energy, shells, a lottery), the record shop, the book shop and the
 * hobby shop. The object of the stage in front of a counter opens a ShopScreen (ScreenLauncherEntity_create), which makes the menu of that shop
 * and deletes it when the player leaves. C++ only.
 *
 * All four look the same: the goods stand in a row, LEFT and RIGHT (or L1, L2, R1, R2) move the row, CROSS or CIRCLE
 * asks "buy?" and takes the chips, TRIANGLE or SQUARE leaves the shop. The variety shop changes the state of the player.
 * In the other three, one of the goods is a kind of thing (a film, a song, a story ...); the player gets one of that kind that
 * they do not have yet, chosen by chance (shop.h says how).
 * What there is and what the player has already comes from the stock (/etc/shop/items.bin).
 *
 * The four classes were written one by one: each has its own members behind those of ShopMenu, in another order.
 */

#include "game/menus/gadget_select.h"
#include "game/menus/modal_screen.h"
#include "game/menus/query_window.h"

/* Which shop a ShopScreen opens. In brackets the kind of the object in the stage. */
enum ShopKind {
    SHOP_VARIETY = 0,               /* "shop_super" */
    SHOP_HOBBY = 1,                 /* "shop_hobby" */
    SHOP_BOOK = 2,                  /* "shop_book" */
    SHOP_SOUND = 3                  /* "shop_record" */
};

/* Whether something can be bought. The stock says it for a kind of things (ShopStock_getStatus), and a ShopGoodsPanel shows it. */
enum ShopStatus {
    SHOP_VEILED = 0,                /* not known yet: question marks, no price */
    SHOP_NOT_YET = 1,               /* nothing at the moment, but there will be more later in the game (probably) */
    SHOP_FOR_SALE = 2,
    SHOP_SOLD_OUT = 3               /* the player has everything, or cannot carry more */
};

/* ShopMenu::step */
enum ShopStep {
    SHOP_CLOSED = 0,
    SHOP_OPENS = 1,                 /* the first frame: starts the pictures */
    SHOP_CHOOSES = 2,
    SHOP_ASKS = 3,                  /* waits a moment, then for the answer to "buy?" */
    SHOP_DRAWS_LOT = 4,             /* only the variety shop: the lottery, see LotteryStep */
    SHOP_BOUGHT = 5,                /* a text says what the player got */
    SHOP_SHOWS_ITEM = 6,            /* the book and the hobby shop: the text or the picture that was bought */
    SHOP_TOO_EXPENSIVE = 7,         /* a text says that there are not enough chips */
    SHOP_WAITS = 8,                 /* a pause of SHOP_PAUSE frames before the next choice */
    SHOP_LEAVES = 9
};

enum { SHOP_PAUSE = 30 };           /* frames; also before the question */

/* One of the goods of a shop, a row of the tables varietyShop_goods and so on. */
struct ShopGoods {
    const char *name;               /* 0x00: name of its layout in the LayoutSet; also tells what it is */
    f32 picture;                    /* 0x04: frame of "goodsPicture01" and "goodsName01": which picture and name are shown */
    f32 place;                      /* 0x08: where it stands in the row, as a frame of the animation of its layout; the next one
                                     * is SHOP_ROW_STEP further */
    const char *kind;               /* 0x0C: up to four characters: which things of the stock it stands for. In the variety shop
                                     * "BASE", empty for the lottery */
    s32 price;                      /* 0x10: chips */
};

/* sizeof is 0x14. */

/* The picture of one of the goods with its price. */
struct ShopGoodsPanel {
    AnimatedLayout *layout;         /* a copy of "ui_shop_goods" */
    s32 status;                     /* 0x04: ShopStatus */
    s32 price;                      /* 0x08 */

    ShopGoodsPanel(AnimatedLayout *layout_, s32 status_, s32 price_) : layout(layout_), status(status_), price(price_) {}
    ShopGoodsPanel(const ShopGoodsPanel &from) : layout(from.layout), status(from.status), price(from.price) {}
};

/* A std::vector of the game's library. */
struct ShopGoodsPanels {
    ShopGoodsPanel *first, *last, *limit;
};

/* A thing of the stock: a film, a song, a text, a picture. */
struct ShopItem {
    simd::Octaword name;            /* 0x00: the key of its name in "itemtext" */
    s32 number;                     /* 0x20: -1 for none; for a picture its number in the archive */
    s32 series;                     /* 0x24: the code of its series in the stock, up to four characters; not ShopGoods::kind */
};

/* The result of the lottery. Half of the lots win a thing of the stock, if one of the five kinds has any left. */
struct ShopLottery {
    s32 hasWon;                     /* 0x00 */
    s32 consolation;                /* 0x04: without a win: the row of shopLottery_consolations */
    ShopItem item;                  /* 0x10: what was won */
};

/* A consolation prize of the lottery. */
struct ShopConsolation {
    enum Kind { CHIPS = 0, FORM_ENERGY = 1, LIVES = 2, BOMBS = 3, HOMING_SHELLS = 4 };

    s8 kind;
    s8 amount;                      /* FORM_ENERGY: in hundreds */
    s8 chance;                      /* percent */
};

/* How long the displays of the stage (status_display.h) are still shown over the shop. Its functions also give the player what they
 * bought, because the displays have to follow. */
struct ShopDisplays {
    s32 energyFrames;               /* the energy */
    s32 shellFrames;                /* the shells of the slingshot */
};

struct ShopStock;                   /* the goods of /etc/shop/items.bin, original file shop */
struct ShopExplanation;             /* a text that covers the shop until the player has read it, StationCommentSlot_startIfNew */
struct ShopPictures;                /* loads the pictures of the picture lottery, ShopPictures_construct */

/* A camera that stands still: Camera_construct makes it, cameras_add puts it into the list of cameras, cameras_change moves the view
 * to it in so many seconds, cameras_remove deletes it. sizeof is 0xA0. */
struct StillCamera {
    const void *vtable;
    simd::Octaword name;            /* 0x10 */
    simd::Vector position;          /* 0x30 */
    simd::Vector target;            /* 0x40 */
    u8 pad50[0xA0 - 0x50];
};

/* The base class of the four shops. sizeof is 0x1D0. */
struct ShopMenu {
    s32 step;                       /* 0x04: ShopStep */
    s32 unknown_08;
    LayoutSet layouts;              /* 0x0C: of the archive ui_shop.pck */
    ShopStock *stock;               /* 0x14 */
    ShopGoodsPanels panels;         /* 0x18: one for each of the goods */
    ShopDisplays displays;          /* 0x24 */
    const ShopGoods *goods;         /* 0x2C */
    s32 goodsCount;                 /* 0x30 */
    ShopExplanation *explanation;   /* 0x34: while there is one, the shop waits */
    YesNoWindow *question;          /* 0x38: "buy?", or null */
    s32 unknown_3C;
    simd::Vector textPlace;         /* 0x40: of the first line of the texts, pixels: 64, 280 */
    simd::Vector lineHeight;        /* 0x50: from one line to the next: 0, 36 */
    /* names of sounds */
    simd::Octaword moveSound;       /* 0x60 */
    simd::Octaword acceptSound;     /* 0x80 */
    simd::Octaword cancelSound;     /* 0xA0 */
    simd::Octaword itemSound;       /* 0xC0: the player got a thing of the stock */
    simd::Octaword showSound;       /* 0xE0: a text or a picture opens */
    simd::Octaword refuseSound;     /* 0x100: it is not for sale */
    /* styles of texts */
    simd::Octaword textStyle;       /* 0x120: "shop" */
    simd::Octaword titleStyle;      /* 0x140: "gallery_title" */
    simd::Octaword longTextStyle;   /* 0x160: "gallery_text_long" */
    StillCamera *camera;            /* 0x180 */
    simd::Vector cameraPosition;    /* 0x190 */
    simd::Vector cameraTarget;      /* 0x1A0 */
    simd::Octaword stageCamera;     /* 0x1B0: the name of the camera before; the shop goes back to it */

    virtual ~ShopMenu();
    virtual void open() = 0;        /* 0x08: loads the shop and turns the camera to it */
    virtual void update() = 0;      /* 0x0C: every frame */
    virtual void draw() = 0;        /* 0x10 */
    virtual void close() = 0;       /* 0x14: frees what open has loaded */
    virtual bool isDone() = 0;      /* 0x18: the player has left */
};

struct VarietyShop : ShopMenu {
    enum Goods { BISCUIT, CHOCOLATE_BISCUIT, FORM_ENERGY, FORM_STOCK, JACKET, BOMB, HOMING, LOTTERY, GOODS };
    enum LotteryStep { WAITS_FOR_RESULT = 0, SHOWS_RESULT = 1, SHOWS_PRIZE = 2 };

    s32 selected;                   /* 0x1D0: Goods */
    bool hasLeft;                   /* 0x1D4 */
    s32 lotteryStep;                /* 0x1D8: what follows when the present text has ended */
    s32 texts[3];                   /* 0x1DC: handles of the texts at the bottom, 0 for none */
    ShopLottery lottery;            /* 0x1F0 */
    s32 framesLeft;                 /* 0x230: of a pause */

    virtual ~VarietyShop();
    virtual void open();
    virtual void update();
    virtual void draw();
    virtual void close();
    virtual bool isDone();
};

/* sizeof is 0x240. */

struct SoundShop : ShopMenu {
    enum Goods { VIDEO, CD, MD, GOODS };

    s32 selected;                   /* 0x1D0: Goods */
    bool hasLeft;                   /* 0x1D4 */
    s32 framesLeft;                 /* 0x1D8 */
    s32 texts[3];                   /* 0x1DC */

    virtual ~SoundShop();
    virtual void open();
    virtual void update();
    virtual void draw();
    virtual void close();
    virtual bool isDone();
};

/* sizeof is 0x1F0. */

struct BookShop : ShopMenu {
    enum Goods { HINT, DIARY, STORY, GOODS };
    enum ItemStep { OPENS_TEXT = 0, SHOWS_TEXT = 1 };

    s32 selected;                   /* 0x1D0: Goods */
    bool hasLeft;                   /* 0x1D4 */
    s32 framesLeft;                 /* 0x1D8 */
    s32 itemStep;                   /* 0x1DC: ItemStep, in SHOP_SHOWS_ITEM */
    simd::Octaword itemName;        /* 0x1E0: what was bought; with "_text" behind it, the key of the text itself */
    s32 texts[3];                   /* 0x200 */
    s32 titleText;                  /* 0x20C: the name above the text that is shown */

    virtual ~BookShop();
    virtual void open();
    virtual void update();
    virtual void draw();
    virtual void close();
    virtual bool isDone();
};

/* sizeof is 0x210. */

struct HobbyShop : ShopMenu {
    enum Goods { CAR_BODY, MGS, APTH, APFI, PICTURE_LOTTERY, GOODS };
    enum ItemStep { LOADS_PICTURE = 0, WAITS_FOR_PICTURE = 1, SHOWS_PICTURE = 2, FREES_PICTURE = 3 };

    s32 selected;                   /* 0x1D0: Goods */
    bool hasLeft;                   /* 0x1D4 */
    s32 framesLeft;                 /* 0x1D8 */
    s32 itemStep;                   /* 0x1DC: ItemStep, in SHOP_SHOWS_ITEM */
    s32 itemNumber;                 /* 0x1E0: of the picture that was bought */
    simd::Octaword itemName;        /* 0x1F0 */
    s32 texts[3];                   /* 0x210 */
    ShopPictures **pictures;        /* 0x21C */

    virtual ~HobbyShop();
    virtual void open();
    virtual void update();
    virtual void draw();
    virtual void close();
    virtual bool isDone();
};

/* sizeof is 0x220. */

/* What the object in the stage opens and closes: makes the menu of one shop. sizeof is 0x18. */
struct ShopScreen : ModalScreen {
    s32 kind;                       /* 0x08: ShopKind */
    s32 unknown_0C;
    s32 isOpen;                     /* 0x10: the menu below exists */
    ShopMenu *menu;                 /* 0x14 */

    virtual ~ShopScreen();
    virtual void draw();
    virtual void update();
};

extern "C" {
/* kind is a ShopKind. */
ShopScreen *ShopScreen_create(s32 kind);
}

#endif
