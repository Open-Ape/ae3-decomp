/*
 * The menus of the four shops: the variety shop, the record shop, the book shop and the hobby shop.
 * include/game/menus/shop_menu.h tells how they work together.
 *
 * The original was written once and then copied: update, buy, open and the short functions are nearly the same in all four
 * classes. What is special about a shop stands above its functions.
 */
#include "game/menus/shop_menu_internal.h"

/* Makes an object in memory that is there already. */
inline void *operator new(__SIZE_TYPE__, void *place) throw() { return place; }

extern "C" {
/* ---- The picture of one of the goods ----------------------------------------------------------------------------------- */

/* Shows the four digits of the price, without zeros in front. Without a price the sign for the chips is hidden as well. */
void ShopGoodsPanel_showPrice(ShopGoodsPanel *self)
{
    s32 digits[4];
    bool isShown = false;
    s32 price = self->price;
    digits[0] = price / 1000;
    digits[1] = price % 1000 / 100;
    digits[2] = price % 100 / 10;
    digits[3] = price % 10;
    for (s32 i = 0; i < 4; i++) {
        isShown |= digits[i] > 0;
        AnimatedLayout_showPart(self->layout, shopGoods_digitParts[i], isShown);
        AnimatedLayout_setPartFrame(self->layout, shopGoods_digitParts[i], digits[i]);
    }
    if (self->price == 0)
        AnimatedLayout_showPart(self->layout, "chipName", false);
}

void ShopGoodsPanel_setPrice(ShopGoodsPanel *self, s32 price)
{
    self->price = price;
    ShopGoodsPanel_showPrice(self);
}

/* Shows what the status means with a sign over the picture. Veiled goods lose picture, name and price. */
void ShopGoodsPanel_setStatus(ShopGoodsPanel *self, s32 status)
{
    /* frames of "goodsStatus01", and of picture and name */
    enum { SIGN_VEILED = 0, SIGN_SOLD_OUT = 1, SIGN_NOT_YET = 2, UNKNOWN_GOODS = 10 };

    switch (status) {
    case SHOP_VEILED:
        AnimatedLayout_showPart(self->layout, "goodsStatus01", true);
        AnimatedLayout_setPartFrame(self->layout, "goodsStatus01", SIGN_VEILED);
        AnimatedLayout_setPartFrame(self->layout, "goodsPicture01", UNKNOWN_GOODS);
        AnimatedLayout_setPartFrame(self->layout, "goodsName01", UNKNOWN_GOODS);
        ShopGoodsPanel_setPrice(self, 0);
        break;
    case SHOP_NOT_YET:
        AnimatedLayout_showPart(self->layout, "goodsStatus01", true);
        AnimatedLayout_setPartFrame(self->layout, "goodsStatus01", SIGN_NOT_YET);
        ShopGoodsPanel_showPrice(self);
        break;
    case SHOP_FOR_SALE:
        AnimatedLayout_showPart(self->layout, "goodsStatus01", false);
        ShopGoodsPanel_showPrice(self);
        break;
    case SHOP_SOLD_OUT:
        AnimatedLayout_showPart(self->layout, "goodsStatus01", true);
        AnimatedLayout_setPartFrame(self->layout, "goodsStatus01", SIGN_SOLD_OUT);
        ShopGoodsPanel_showPrice(self);
        break;
    }
    self->status = status;
}

/* ---- The lottery of the variety shop ----------------------------------------------------------------------------------- */

/* Gives the player the consolation prize that was drawn, when its text comes. */
void ShopLottery_giveConsolation(ShopLottery *self, ShopDisplays *displays)
{
    const ShopConsolation *prize = &shopLottery_consolations[self->consolation];
    switch (prize->kind) {
    case ShopConsolation::CHIPS:
        ShopDisplays_addChips(displays, prize->amount);
        break;
    case ShopConsolation::FORM_ENERGY:
        ShopDisplays_addFormEnergy(displays, prize->amount * 100);
        break;
    case ShopConsolation::LIVES:
        ShopDisplays_addLives(displays, prize->amount);
        break;
    case ShopConsolation::BOMBS:
        ShopDisplays_addBombs(displays, prize->amount);
        break;
    case ShopConsolation::HOMING_SHELLS:
        ShopDisplays_addHomingShells(displays, prize->amount);
        break;
    }
}

/* The counterpart for a win does nothing: the stock has marked the item as owned when it was drawn. */
void ShopLottery_onWin(ShopLottery *)
{
}

/* Whether the lottery has something of the stock left to win. Without it the shop does not sell lots. */
s32 shopStock_canWinLottery(ShopStock **stock)
{
    for (s32 i = 0; i < 5; i++) {
        if (ShopStock_getStatus(stock, shopLottery_kinds[i]) == SHOP_FOR_SALE)
            return 1;
    }
    return 0;
}

/* Draws a lot. A number from 51 to 99 wins: the search for a kind that still has something begins at a kind by chance. */
void ShopLottery_draw(ShopLottery *self, ShopStock **stock)
{
    s32 number = Random_int(&gameRandom, 0, 100);
    if (number > 50)
        self->hasWon = 1;
    else
        self->hasWon = 0;
    s32 first = number % 5;
    if (self->hasWon == 1) {
        for (s32 i = 0; i < 5; ++i) {
            const char *const &kind = shopLottery_kinds[(i + first) % 5];
            if (ShopStock_getStatus(stock, kind) == SHOP_FOR_SALE) {
                ShopStock_takeRandomItem(stock, kind, &self->item);
                return;
            }
        }
    }
    self->hasWon = 0;
    ShopLottery_drawConsolation(self);
}

/* Goes through the consolation prizes and takes each with its chance, but none that the player cannot use now. If no one is
 * taken it is the first: 3 chips. */
void ShopLottery_drawConsolation(ShopLottery *self)
{
    PlayerState *player = &playerStatus;
    for (int i = 0; i < 15; ++i) {
        const ShopConsolation *prize = &shopLottery_consolations[i];
        switch (prize->kind) {
        case ShopConsolation::FORM_ENERGY:
            if (!PlayerStatus_hasCostume(player) || player->formEnergy >= player->formEnergyLimit)
                continue;
            break;
        case ShopConsolation::LIVES:
            if (player->lives >= PlayerState::MOST_LIVES)
                continue;
            break;
        case ShopConsolation::BOMBS:
        case ShopConsolation::HOMING_SHELLS:
            if (player->slingshot != PlayerState::OWNED)
                continue;
            if (prize->kind == ShopConsolation::BOMBS
                    ? player->shells[PlayerState::SHELL_BOMB] >= player->shellLimits[PlayerState::SHELL_BOMB]
                    : player->shells[PlayerState::SHELL_HOMING] >= player->shellLimits[PlayerState::SHELL_HOMING])
                continue;
            break;
        }
        if (Random_int(&gameRandom, 0, 100) < prize->chance) {
            self->consolation = i;
            return;
        }
    }
    self->consolation = 0;
}

s32 ShopLottery_hasWon(const ShopLottery *self)
{
    return self->hasWon;
}

s32 ShopLottery_consolation(const ShopLottery *self)
{
    return self->consolation;
}

const ShopItem *ShopLottery_item(const ShopLottery *self)
{
    return &self->item;
}

/* ---- The displays of the stage in a shop, and what the player gets ------------------------------------------------------ */

static const f32 COUNTER_END = 0.03f;   /* the place of the counter of the chips, parts of the screen below its usual one */

/* Shows the energy for at least so many frames from now on, and the chips too if asked for. */
void ShopDisplays_showEnergy(ShopDisplays *self, s32 frames, bool withChips)
{
    if (self->energyFrames) {
        self->energyFrames = frames >= self->energyFrames ? frames : self->energyFrames;
    } else {
        self->energyFrames = frames;
        StatusEnergy_fadeTo(D_006A3318, 1.0f, FADE_STEP);
    }
    if (withChips) {
        StatusValues_addChips(statusValues_get(), 0);
        if (chipCounter)
            chipCounter->offsetEnd = COUNTER_END;
    }
}

void ShopDisplays_showShells(ShopDisplays *self, s32 frames)
{
    if (self->shellFrames < frames)
        self->shellFrames = frames;
}

/* Every frame: hides the energy when its time is over, and tells the display of the shells whether it is to be shown. */
void ShopDisplays_update(ShopDisplays *self)
{
    if (self->energyFrames > 0) {
        if (--self->energyFrames == 0) {
            f32 step = FADE_STEP;
            StatusEnergy_fadeTo(D_006A3318, 0.0f, step);
        }
    }
    if (self->shellFrames > 0)
        self->shellFrames--;
    ShellDisplay_force(shellDisplay, self->shellFrames > 0);
}

/* Hides the energy at once: a text of the book shop needs the whole screen. */
void ShopDisplays_hideEnergy(ShopDisplays *self)
{
    self->energyFrames = 0;
    StatusEnergy *energy = D_006A3318;
    StatusEnergy_fadeTo(energy, 0.0f, FADE_STEP);
}

/* ShopDisplays_hideButtons and ShopDisplays_restore: shop_menu/displays/shop_displays.cpp */

/* The functions from here to addChips give the player something, let the displays follow and play its sound. */

/* Cookies: 20 for each, 100 for all of them. */
void ShopDisplays_addEnergy(ShopDisplays *self, f32 energy)
{
    StatusValues *values = statusValues_get();
    StatusValues_setEnergy(values, PlayerStatus_addEnergy(&playerStatus, energy));
    ShopDisplays_showEnergy(self, 180, false);
    if (energy < 100.0f)
        sound_play(Octaword_fromText("COM3_NSYS_Biscuit_Get"));
    else
        sound_play(Octaword_fromText("COM2_SYS_1up_2"));
}

void ShopDisplays_addLives(ShopDisplays *self, s32 lives)
{
    StatusValues *values = statusValues_get();
    PlayerStatus_addLives(&playerStatus, lives);
    StatusValues_setRestPlayer(values, lives);
    ShopDisplays_showEnergy(self, 180, false);
    sound_play(Octaword_fromText("COM3_NSYS_Tshirt_Get"));
}

/* Shells for the slingshot that find their target. */
void ShopDisplays_addHomingShells(ShopDisplays *self, s32 shells)
{
    PlayerStatus_setPellets(&playerStatus, PlayerState::SHELL_HOMING, playerStatus.shells[PlayerState::SHELL_HOMING] + shells);
    sound_play(Octaword_fromText("COM2_SYS_PunchGardan_Get"));
    ShopDisplays_showShells(self, 180);
}

/* Shells for the slingshot that explode. */
void ShopDisplays_addBombs(ShopDisplays *self, s32 shells)
{
    PlayerStatus_setPellets(&playerStatus, PlayerState::SHELL_BOMB, playerStatus.shells[PlayerState::SHELL_BOMB] + shells);
    sound_play(Octaword_fromText("COM2_SYS_PunchGardan_Get"));
    ShopDisplays_showShells(self, 180);
}

/* Energy for the costumes. */
void ShopDisplays_addFormEnergy(ShopDisplays *self, f32 energy)
{
    StatusValues *values = statusValues_get();
    StatusValues_setFormEnergy(values, 0, PlayerStatus_addCostumeEnergy(&playerStatus, energy));
    ShopDisplays_showEnergy(self, 180, false);
    sound_play(Octaword_fromText("COM3_NSYS_Henshin_Energy_Get"));
}

/* One more stock: the player can have 100 more energy for the costumes. */
void ShopDisplays_addFormStock(ShopDisplays *self)
{
    StatusValues *values = statusValues_get();
    PlayerStatus_raiseCostumeEnergyMax(&playerStatus);
    StatusValues_readPlayer(values);
    ShopDisplays_showEnergy(self, 180, false);
    sound_play(Octaword_fromText("COM3_NSYS_Henshin_Energy_Get"));
}

/* Chips to win, or to pay with a negative number. The counter runs by one in each frame; from more than 100 it jumps to the
 * last 100. */
void ShopDisplays_addChips(ShopDisplays *self, s32 chips)
{
    StatusValues *values = statusValues_get();
    PlayerStatus_addChips(&playerStatus, chips);
    if (chips < -100) {
        chips = -100;
        StatusValues_setChips(values, playerStatus.chips + 100);
    }
    StatusValues_addChips(values, chips);
    ShopDisplays_showEnergy(self, 300, false);
    if (chips > 0)
        sound_play(Octaword_fromText("COM2_SYS_Chip_Get"));
    if (chipCounter)
        chipCounter->offsetEnd = COUNTER_END;
}

/* ---- What all shops share ---------------------------------------------------------------------------------------------- */

/* The key of the text that says what kind of thing the player got: "shop_buy_mes_" and the code of its series. */
void shop_makeMessageKey(char *key, s32 series)
{
    char text[16];
    for (s32 i = 0; i < 16; i++)
        text[i] = 0;
    strncpy(text, (char *)&series, 4);
    strcpy(key, "shop_buy_mes_");
    strcat(key, text);
}

/* The arrows at both sides: whether there are goods further left and right. */
void ShopMenu_showArrows(ShopMenu *self, bool left, bool right)
{
    AnimatedLayout *arrows = LayoutSet_findText(&self->layouts, "ui_shop_arrow");
    if (arrows) {
        AnimatedLayout_showPart(arrows, "arrowLeft1", left);
        AnimatedLayout_showPart(arrows, "arrowLeft2", left);
        AnimatedLayout_showPart(arrows, "arrowRight1", right);
        AnimatedLayout_showPart(arrows, "arrowRight2", right);
    }
}

/* The first frame of a shop: puts the goods into their row and starts title, arrows, window and the help for the buttons.
 * `title` is the picture of the title: 0 variety shop, 1 record shop, 2 book shop, 3 hobby shop. */
void ShopMenu_showLayouts(ShopMenu *self, s32 title)
{
    enum { JACKET_BOY = 2, JACKET_GIRL = 3 };       /* pictures */

    for (s32 i = 0; i < self->goodsCount; i++) {
        AnimatedLayout *layout = LayoutSet_findText(&self->layouts, self->goods[i].name);
        if (layout) {
            AnimatedLayout_show(layout, true);
            f32 picture = self->goods[i].picture;
            if (picture == JACKET_BOY && playerStatus.character)
                picture = JACKET_GIRL;
            AnimatedLayout_setPartFrame(layout, "goodsPicture01", picture);
            AnimatedLayout_setPartFrame(layout, "goodsName01", picture);
            layout->time.target = layout->time.value = self->goods[i].place;
            layout->time.step = 0.5f;
            AnimatedLayout_setColor(layout, DIM, DIM, DIM);
            Layout_setPriority(layout->layout, 7);
            AnimatedLayout_showPart(layout, "goodsStatus01", false);
        }
    }
    AnimatedLayout *layout = LayoutSet_findText(&self->layouts, "ui_shop_title");
    if (layout) {
        Layout_setTextureFrame(layout->layout, title);
        Layout_setPriority(layout->layout, 3);
        layout->animatesTexture = false;
        AnimatedLayout_show(layout, true);
    }
    layout = LayoutSet_play(&self->layouts, "ui_shop_arrow");
    if (layout)
        layout->time.wraps = true;
    layout = LayoutSet_play(&self->layouts, "ui_shop_window");
    if (layout)
        layout->time.wraps = true;
    layout = LayoutSet_findText(&self->layouts, "ui_shop_buttonnavi");
    if (layout)
        AnimatedLayout_show(layout, true);
}

/* Hides the shop while a text or a picture that was bought is on the screen, and shows it again. */
void ShopMenu_setShown(ShopMenu *self, bool isShown)
{
    for (s32 i = 0; i < self->goodsCount; i++)
        LayoutSet_show(&self->layouts, self->goods[i].name, isShown);
    LayoutSet_show(&self->layouts, "ui_shop_title", isShown);
    LayoutSet_show(&self->layouts, "ui_shop_window", isShown);
    LayoutSet_show(&self->layouts, "ui_shop_buttonnavi", isShown);
}

/* ShopMenu_load, the next function, stands in shop_menu/ShopMenu_load.cpp. */

/* Frees what ShopMenu_load has loaded, and the question. */
void ShopMenu_unload(ShopMenu *self)
{
    Archive archive;
    FileManager **files = fileReader();
    text_removeFile("itemtext");
    text_removeFile("shop_text");
    PackageReader_construct(&archive, FileReader_load(files, "/etc/shop/ui_shop.pck", FileReader_getDefaultAllocator(files), 0));
    PackageReader_removeResources(&archive);
    FileReader_freeDirectory(files, "/etc/shop");
    spriteLayers_delete(SHOP_LAYER);
    YesNoWindow *question = self->question;
    if (question) {
        YesNoWindow_destruct(question);
        _ZdlPv(question);
    }
    self->question = 0;
    PackageReader_destruct(&archive);
}

/* Shows a number of up to four digits in the layout "ui_shop_cost". Nobody calls it. */
void ShopMenu_showCost(ShopMenu *self, s32 cost)
{
    s32 thousands = cost / 1000;
    s32 ones = cost % 10;
    s32 tens = cost % 100 / 10;
    s32 hundreds = cost % 1000 / 100;
    AnimatedLayout *layout = LayoutSet_findText(&self->layouts, "ui_shop_cost");
    if (layout) {
        AnimatedLayout_setPartFrame(layout, "num0", thousands);
        AnimatedLayout_setPartFrame(layout, "num1", hundreds);
        AnimatedLayout_setPartFrame(layout, "num2", tens);
        AnimatedLayout_setPartFrame(layout, "num3", ones);
    }
}

/* ---- The variety shop --------------------------------------------------------------------------------------------------- */

static inline void destroyVarietyShop(VarietyShop *self)
{
    *(const void ***)self = VarietyShop_vtable;
    removeText(self->texts[0]);
    removeText(self->texts[1]);
    removeText(self->texts[2]);
    leaveShop(self);
}

void VarietyShop_destruct_base(VarietyShop *self)
{
    destroyVarietyShop(self);
    endWithCall();
}

void VarietyShop_destruct(VarietyShop *self)
{
    destroyVarietyShop(self);
    endWithCall();
}

void VarietyShop_delete(VarietyShop *self)
{
    destroyVarietyShop(self);
    _ZdlPv(self);
}

void VarietyShop_open(VarietyShop *self)
{
    ShopMenu_load(self, varietyShop_goods, VarietyShop::GOODS);
    simd::Octaword visitedName, cameraName;
    enterShop(self, visitedName, "approach_varietyshop", "shopin_variety");
    placeCamera(self, 54.7f, 28.8f, 85.5f, 6.3f, 92.1f);
    turnCamera(self, cameraName);
}

/* The variety shop does not ask the stock but the state of the player: what they are full of is sold out, and what they cannot
 * use yet (no costume, no slingshot) is veiled. */
void VarietyShop_updateGoods(VarietyShop *self)
{
    PlayerState *player = &playerStatus;
    for (int i = 0; i < VarietyShop::GOODS; ++i) {
        switch (i) {
        case VarietyShop::BISCUIT:
        case VarietyShop::CHOCOLATE_BISCUIT:
            if (player->energy < 100.0f)
                ShopGoodsPanel_setStatus(&self->panels.first[i], SHOP_FOR_SALE);
            else
                ShopGoodsPanel_setStatus(&self->panels.first[i], SHOP_SOLD_OUT);
            break;
        case VarietyShop::FORM_ENERGY:
        case VarietyShop::FORM_STOCK:
            if (!PlayerStatus_hasCostume(player)) {
veiled:
                ShopGoodsPanel_setStatus(&self->panels.first[i], SHOP_VEILED);
                break;
            }
            if (i == VarietyShop::FORM_STOCK) {
                if (player->formEnergyLimit >= 1100.0f)
                    ShopGoodsPanel_setStatus(&self->panels.first[i], SHOP_SOLD_OUT);
                else
                    ShopGoodsPanel_setStatus(&self->panels.first[i], SHOP_FOR_SALE);
            } else {
                if (player->formEnergy >= player->formEnergyLimit)
                    ShopGoodsPanel_setStatus(&self->panels.first[i], SHOP_SOLD_OUT);
                else
                    ShopGoodsPanel_setStatus(&self->panels.first[i], SHOP_FOR_SALE);
            }
            break;
        case VarietyShop::JACKET:
            ShopGoodsPanel_setStatus(&self->panels.first[i],
                player->lives < PlayerState::MOST_LIVES ? SHOP_FOR_SALE : SHOP_SOLD_OUT);
            break;
        case VarietyShop::BOMB:
        case VarietyShop::HOMING:
            if (player->slingshot != PlayerState::OWNED)
                goto veiled;
            else {
                int hasRoom = i == VarietyShop::HOMING
                    ? player->shells[PlayerState::SHELL_HOMING] < player->shellLimits[PlayerState::SHELL_HOMING]
                    : player->shells[PlayerState::SHELL_BOMB] < player->shellLimits[PlayerState::SHELL_BOMB];
                ShopGoodsPanel_setStatus(&self->panels.first[i], hasRoom ? SHOP_FOR_SALE : SHOP_SOLD_OUT);
            }
            break;
        case VarietyShop::LOTTERY:
            ShopGoodsPanel_setStatus(&self->panels.first[i], shopStock_canWinLottery(&self->stock) ? SHOP_FOR_SALE : SHOP_SOLD_OUT);
            break;
        }
    }
}

/* Every frame: one step of the shop. SHOP_DRAWS_LOT goes from one text to the next: "let's see", won or lost, the prize. */
void VarietyShop_update(VarietyShop *self)
{
    char key[64];
    simd::Octaword style, name;    /* matching device: the copies that are passed on, declared for the whole function */
    ShopExplanation **explanation = &self->explanation;
    ShopDisplays *displays = &self->displays;
    ShopDisplays_update(displays);
    if (StationCommentSlot_isRunning(explanation)) {
        StationCommentSlot_update(explanation);
        return;
    }
    LayoutSet *layouts = &self->layouts;
    if (self->question) {
        YesNoWindow_update(self->question);
        YesNoWindow_draw(self->question);
    }
    LayoutSet_update(layouts);
    if (self->selected == VarietyShop::BOMB || self->selected == VarietyShop::HOMING)
        ShopDisplays_showShells(displays, 10);
    switch (self->step) {
    case SHOP_OPENS: {
        ShopMenu_showLayouts(self, 0);
        self->step = SHOP_CHOOSES;
        VarietyShop_updateGoods(self);
        AnimatedLayout *arrows = LayoutSet_findText(layouts, "ui_shop_arrow");
        if (arrows)
            arrows->y.target = arrows->y.value = -0.08f;
        break;
    }
    case SHOP_CHOOSES: {
        LayoutSet_show(layouts, "ui_shop_buttonnavi", true);
        ShopDisplays_showEnergy(displays, 180, true);
        MenuPad *pad = menuKeys;
        s32 last = self->selected;
        s32 input = MenuKeys_get(pad, 4);
        /* matching device: the two empty statements lengthen the life of pad, which decides its register. */
        asm("" : "+r"(input));
        asm("" : "+r"(input));
        if (input == MENU_RIGHT || input == MENU_PAGE_RIGHT)
            ++self->selected;
        if (input == MENU_LEFT || input == MENU_PAGE_LEFT)
            --self->selected;
        if (self->selected < 0)
            self->selected = 0;
        if (self->selected >= VarietyShop::GOODS)
            self->selected = VarietyShop::GOODS - 1;
        if (last != self->selected || !(u8)SHandle_isAlive(self->texts[0])) {
            removeText(self->texts[0]);
            removeText(self->texts[1]);
            if (chosenStatus(self, self->selected) == SHOP_VEILED) {
                showText(self, self->texts[0], "shop_veiled", name);
            } else {
                sprintf(key, "variety_shop_item_%d", self->selected);
                showText(self, self->texts[0], key, style);
                sprintf(key, "variety_shop_exp_%d", self->selected);
                showText(self, self->texts[1], key, style);
            }
            ShopMenu_showArrows(self, self->selected != 0, self->selected != VarietyShop::GOODS - 1);
            playSound(&self->moveSound);
        }
        /* The row glides so that the chosen one is in the middle; the others are dark. */
        for (s32 i = 0; i < VarietyShop::GOODS; ++i) {
            const ShopGoods *goods = varietyShop_goods;
            s32 offset = i * sizeof(ShopGoods);
            makeName(&name, goodsAt(goods, offset)->name);
            AnimatedLayout *layout = LayoutSet_find(layouts, name);
            /* matching device: hides the address of the table, so that it is added a second time. */
            asm("" : "+r"(goods));
            f32 place = goodsAt(goods, offset)->place - self->selected * SHOP_ROW_STEP;
            f32 light = 1.0f;
            layout->time.step = 0.5f;
            layout->time.target = place;
            if (i != self->selected)
                light = DIM;
            AnimatedLayout_setColor(layout, light, light, light);
        }
        if (MenuKeys_get(pad, 0) == MENU_CANCEL) {
            removeText(self->texts[0]);
            removeText(self->texts[1]);
            playSound(&self->cancelSound);
            self->step = SHOP_LEAVES;
            LayoutSet_showAll(layouts, false);
        } else if (MenuKeys_get(pad, 0) == MENU_ACCEPT) {
            if (chosenStatus(self, self->selected) == SHOP_FOR_SALE) {
                removeText(self->texts[0]);
                removeText(self->texts[1]);
                sprintf(key, "variety_shop_item_%d", self->selected);
                showText(self, self->texts[0], key, style);
                style = self->textStyle;
                self->texts[1] = addText("shop_text", "shop_query_buy", &style);
                PLACE_LABEL(SHandle_h2p(self->texts[1]), self->textPlace);
                TextLabel_setStays(SHandle_h2p(self->texts[1]), 1);
                TextLabel_setShowsNextPage(SHandle_h2p(self->texts[1]), 0);
                self->step = SHOP_ASKS;
                self->framesLeft = SHOP_PAUSE;
                LayoutSet_show(layouts, "ui_shop_buttonnavi", false);
                playSound(&self->acceptSound);
                ShopMenu_showArrows(self, false, false);
            } else {
                playSound(&self->refuseSound);
            }
        }
        break;
    }
    case SHOP_ASKS:
        ShopDisplays_showEnergy(displays, 180, true);
        if (!self->question && self->framesLeft-- < 0) {
            YesNoWindow *question = (YesNoWindow *)_Znwj(sizeof(YesNoWindow));
            YesNoWindow_construct(question, 0, 0, WINDOW_NONE, true, true);
            self->question = question;
            YesNoWindow_move(question, 0.0f, 0.04f);
        }
        if (self->question && YesNoWindow_isClosed(self->question)) {
            switch (YesNoWindow_getAnswer(self->question)) {
            case ANSWER_YES:
                VarietyShop_buy(self, self->selected);
                break;
            case ANSWER_NO:
            case ANSWER_CANCELLED:
                removeText(self->texts[0]);
                removeText(self->texts[1]);
                self->step = SHOP_CHOOSES;
                break;
            }
            if (self->question) {
                YesNoWindow *question = self->question;
                YesNoWindow_destruct(question);
                _ZdlPv(question);
            }
            self->question = 0;
        }
        break;
    case SHOP_DRAWS_LOT: {
        if (!TextLabel_hasEnded(SHandle_h2p(self->texts[0])))
            break;
        removeText(self->texts[0]);
        removeText(self->texts[1]);
        removeText(self->texts[2]);
        switch (self->lotteryStep) {
        case VarietyShop::WAITS_FOR_RESULT: {
            ShopLottery *lottery = &self->lottery;
            const char *result = !ShopLottery_hasWon(lottery) ? "variety_shop_lot_lose" : "variety_shop_lot_win";
            style = self->textStyle;
            self->texts[0] = addText("shop_text", result, &style);
            PLACE_LABEL(SHandle_h2p(self->texts[0]), self->textPlace);
            self->lotteryStep = VarietyShop::SHOWS_RESULT;
            makeName(&name, !ShopLottery_hasWon(lottery) ? "COM2_Get_Failure1" : "COM2_SYS_1up_1");
            playSound(&name);
            break;
        }
        case VarietyShop::SHOWS_RESULT: {
            /* The prize and "you got it" stand in one or two lines, with prizeBelow in two or three. In some languages the name of
             * the prize comes last. */
#ifdef VERSION_SCPS_15096
            const bool prizeBelow = false;
#else
            u8 prizeBelow = language_isEuropean;
#endif
            ShopLottery *lottery = &self->lottery;
            if (!ShopLottery_hasWon(lottery)) {
                sprintf(key, "variety_shop_lot_lose_%d", ShopLottery_consolation(lottery) + 1);
                style = self->textStyle;
                self->texts[0] = addText("shop_text", key, &style);
                if (prizeBelow)
                    PLACE_LABEL(SHandle_h2p(self->texts[0]), lineBelow(self));
                else
                    PLACE_LABEL(SHandle_h2p(self->texts[0]), self->textPlace);
                style = self->textStyle;
                self->texts[1] = addText("shop_text", "shop_get", &style);
                PLACE_LABEL(SHandle_h2p(self->texts[1]), self->textPlace);
                TextLabel_setStays(SHandle_h2p(self->texts[1]), 1);
                self->lotteryStep = VarietyShop::SHOWS_PRIZE;
                ShopLottery_giveConsolation(lottery, displays);
            } else {
                const ShopItem *item = ShopLottery_item(lottery);
                sprintf(key, "%s", (const char *)&item->name);
                style = self->textStyle;
                self->texts[0] = addText("itemtext", key, &style);
                if (prizeBelow)
                    PLACE_LABEL(SHandle_h2p(self->texts[0]), twoLinesBelow(self));
                else
                    PLACE_LABEL(SHandle_h2p(self->texts[0]), lineBelow(self));
                style = self->textStyle;
                self->texts[1] = addText("shop_text", "shop_get", &style);
                if (prizeBelow)
                    PLACE_LABEL(SHandle_h2p(self->texts[1]), self->textPlace);
                else
                    PLACE_LABEL(SHandle_h2p(self->texts[1]), lineBelow(self));
                TextLabel_setStays(SHandle_h2p(self->texts[1]), 1);
                shop_makeMessageKey(key, item->series);
                style = self->textStyle;
                self->texts[2] = addText("shop_text", key, &style);
                if (prizeBelow)
                    PLACE_LABEL(SHandle_h2p(self->texts[2]), lineBelow(self));
                else
                    PLACE_LABEL(SHandle_h2p(self->texts[2]), self->textPlace);
                TextLabel_setStays(SHandle_h2p(self->texts[2]), 1);
                self->lotteryStep = VarietyShop::SHOWS_PRIZE;
                ShopLottery_onWin(lottery);
                playSound(&self->itemSound);
            }
            break;
        }
        case VarietyShop::SHOWS_PRIZE:
            self->step = SHOP_WAITS;
            self->framesLeft = SHOP_PAUSE;
            break;
        }
        break;
    }
    case SHOP_BOUGHT:
        if (TextLabel_hasEnded(SHandle_h2p(self->texts[1]))) {
            removeText(self->texts[0]);
            removeText(self->texts[1]);
            self->step = SHOP_WAITS;
            self->framesLeft = SHOP_PAUSE;
        }
        break;
    case SHOP_TOO_EXPENSIVE:
        if (TextLabel_hasEnded(SHandle_h2p(self->texts[0]))) {
            removeText(self->texts[0]);
            self->step = SHOP_CHOOSES;
        }
        break;
    case SHOP_WAITS:
        if (self->framesLeft-- < 0)
            self->step = SHOP_CHOOSES;
        break;
    case SHOP_LEAVES:
        self->hasLeft = true;
        break;
    }
}

/* Pays for the chosen one of the goods and gives it to the player; a lot is drawn here, SHOP_DRAWS_LOT only shows the result. The
 * parameter is not used. */
void VarietyShop_buy(VarietyShop *self, s32)
{
    simd::Octaword style, refusalStyle;
    char key[64];
    s32 chips = D_006499D4;
    s32 price = varietyShop_goods[self->selected].price;

    removeText(self->texts[0]);
    removeText(self->texts[1]);
    if (chips < price) {
        refusalStyle = self->textStyle;
        self->texts[0] = addText("shop_text", "shop_be_short", &refusalStyle);
        PLACE_LABEL(SHandle_h2p(self->texts[0]), self->textPlace);
        self->step = SHOP_TOO_EXPENSIVE;
        return;
    }

    ShopDisplays_addChips(&self->displays, -price);
    switch (self->selected) {
    case VarietyShop::BISCUIT: ShopDisplays_addEnergy(&self->displays, 20.0f); break;
    case VarietyShop::CHOCOLATE_BISCUIT: ShopDisplays_addEnergy(&self->displays, 100.0f); break;
    case VarietyShop::FORM_ENERGY: ShopDisplays_addFormEnergy(&self->displays, 100.0f); break;
    case VarietyShop::FORM_STOCK: ShopDisplays_addFormStock(&self->displays); break;
    case VarietyShop::JACKET: ShopDisplays_addLives(&self->displays, 1); break;
    case VarietyShop::BOMB: ShopDisplays_addBombs(&self->displays, 1); break;
    case VarietyShop::HOMING: ShopDisplays_addHomingShells(&self->displays, 1); break;
    case VarietyShop::LOTTERY:
        ShopLottery_draw(&self->lottery, &self->stock);
        self->step = SHOP_DRAWS_LOT;
        self->lotteryStep = VarietyShop::WAITS_FOR_RESULT;
        style = self->textStyle;
        self->texts[0] = addText("shop_text", "variety_shop_expect", &style);
        PLACE_LABEL(SHandle_h2p(self->texts[0]), self->textPlace);
        AnimatedLayout_setColor(LayoutSet_findText(&self->layouts, varietyShop_goods[self->selected].name), DIM, DIM, DIM);
        VarietyShop_updateGoods(self);
        return;
    }
    VarietyShop_updateGoods(self);
    self->step = SHOP_BOUGHT;

    /* The name of the goods and "you got it", in the order of the language. */
#ifdef VERSION_SCPS_15096
    const bool nameBelow = false;
#else
    u8 nameBelow = language_isEuropean;
#endif
    sprintf(key, "variety_shop_item_%d", self->selected);
    style = self->textStyle;
    self->texts[0] = addText("shop_text", key, &style);
    TextLabel_setStays(SHandle_h2p(self->texts[0]), 1);
    if (nameBelow)
        PLACE_LABEL(SHandle_h2p(self->texts[0]), lineBelow(self));
    else
        PLACE_LABEL(SHandle_h2p(self->texts[0]), self->textPlace);
    style = self->textStyle;
    self->texts[1] = addText("shop_text", "shop_get", &style);
    PLACE_LABEL(SHandle_h2p(self->texts[1]), self->textPlace);
    AnimatedLayout_setColor(LayoutSet_findText(&self->layouts, varietyShop_goods[self->selected].name), DIM, DIM, DIM);
}

void VarietyShop_draw(VarietyShop *self)
{
    if (self->step >= SHOP_CHOOSES)
        LayoutSet_draw(&self->layouts);
}

void VarietyShop_close(VarietyShop *self)
{
    removeText(self->texts[0]);
    LayoutSet_clear(&self->layouts);
    self->step = SHOP_CLOSED;
    ShopMenu_unload(self);
}

bool VarietyShop_isDone(VarietyShop *self)
{
    return self->hasLeft;
}

/* ---- The record shop ---------------------------------------------------------------------------------------------------- */

/* Shows for each of the goods what the stock says about its kind: when the shop opens and after a purchase. */
void SoundShop_updateGoods(SoundShop *self)
{
    for (s32 i = 0; i < SoundShop::GOODS; i++) {
        const ShopGoods *goods = soundShop_goods;
        /* matching device: keeps the address of the table as the first operand of the addition. */
        asm("" : "+r"(goods));
        goods += i;
        ShopGoodsPanel *panel = &self->panels.first[i];
        ShopGoodsPanel_setStatus(panel, ShopStock_getStatus(&self->stock, goods->kind));
    }
}

static inline void destroySoundShop(SoundShop *self)
{
    *(const void ***)self = SoundShop_vtable;
    removeText(self->texts[0]);
    removeText(self->texts[1]);
    removeText(self->texts[2]);
    leaveShop(self);
}

void SoundShop_destruct_base(SoundShop *self)
{
    destroySoundShop(self);
    endWithCall();
}

void SoundShop_destruct(SoundShop *self)
{
    destroySoundShop(self);
    endWithCall();
}

void SoundShop_delete(SoundShop *self)
{
    destroySoundShop(self);
    _ZdlPv(self);
}

void SoundShop_open(SoundShop *self)
{
    ShopMenu_load(self, soundShop_goods, SoundShop::GOODS);
    simd::Octaword visitedName, cameraName;
    enterShop(self, visitedName, "approach_cdshop", "shopin_music");
    placeCamera(self, 11.7f, 22.3f, -16.2f, -5.3f, -78.3f);
    turnCamera(self, cameraName);
}

/* Every frame: one step of the shop, see ShopStep. The other three shops do the same, each with a few steps of its own. */
void SoundShop_update(SoundShop *self)
{
    char key[64];
    simd::Octaword style, name;    /* matching device: the copies that are passed on, declared for the whole function */
    ShopExplanation **explanation = &self->explanation;
    ShopDisplays *displays = &self->displays;
    ShopDisplays_update(displays);
    if (StationCommentSlot_isRunning(explanation)) {
        StationCommentSlot_update(explanation);
        return;
    }
    LayoutSet *layouts = &self->layouts;
    if (self->question) {
        YesNoWindow_update(self->question);
        YesNoWindow_draw(self->question);
    }
    LayoutSet_update(layouts);
    switch (self->step) {
    case SHOP_OPENS:
        ShopMenu_showLayouts(self, 1);
        self->step = SHOP_CHOOSES;
        SoundShop_updateGoods(self);
        break;
    case SHOP_CHOOSES: {
        ShopDisplays_showEnergy(displays, 180, true);
        LayoutSet_show(layouts, "ui_shop_buttonnavi", true);
        MenuPad *pad = menuKeys;
        s32 last = self->selected;
        s32 input = MenuKeys_get(pad, 4);
        if (input == MENU_RIGHT || input == MENU_PAGE_RIGHT)
            ++self->selected;
        if (input == MENU_LEFT || input == MENU_PAGE_LEFT)
            --self->selected;
        if (self->selected < 0)
            self->selected = 0;
        if (self->selected >= SoundShop::GOODS)
            self->selected = SoundShop::GOODS - 1;
        if (last != self->selected || !(u8)SHandle_isAlive(self->texts[0])) {
            removeText(self->texts[0]);
            removeText(self->texts[1]);
            if (chosenStatus(self, self->selected) == SHOP_VEILED) {
                showText(self, self->texts[0], "shop_veiled", name);
            } else {
                sprintf(key, "sound_shop_item_%d", self->selected);
                showText(self, self->texts[0], key, style);
                sprintf(key, "sound_shop_exp_%d", self->selected);
                showText(self, self->texts[1], key, style);
            }
            ShopMenu_showArrows(self, self->selected != 0, self->selected != SoundShop::GOODS - 1);
            playSound(&self->moveSound);
        }
        /* The row glides so that the chosen one is in the middle; the others are dark. */
        for (s32 i = 0; i < SoundShop::GOODS; ++i) {
            const ShopGoods *goods = soundShop_goods;
            s32 offset = i * sizeof(ShopGoods);
            makeName(&name, goodsAt(goods, offset)->name);
            AnimatedLayout *layout = LayoutSet_find(layouts, name);
            /* matching device: hides the address of the table, so that it is added a second time. The two extra operands of the
               later versions keep their registers. */
#ifdef VERSION_SCPS_15096
            asm("" : "+r"(goods));
#else
            asm("" : "+r"(goods) : "r"(self), "r"(layouts));
#endif
            f32 place = goodsAt(goods, offset)->place - self->selected * SHOP_ROW_STEP;
            f32 light = 1.0f;
            layout->time.step = 0.5f;
            layout->time.target = place;
            if (i != self->selected)
                light = DIM;
            AnimatedLayout_setColor(layout, light, light, light);
        }
        if (MenuKeys_get(pad, 0) == MENU_CANCEL) {
            removeText(self->texts[0]);
            removeText(self->texts[1]);
            LayoutSet_showAll(layouts, false);
            playSound(&self->cancelSound);
            LayoutSet_showAll(layouts, false);
            self->step = SHOP_LEAVES;
        } else if (MenuKeys_get(pad, 0) == MENU_ACCEPT) {
            if (chosenStatus(self, self->selected) == SHOP_FOR_SALE) {
                removeText(self->texts[0]);
                removeText(self->texts[1]);
                sprintf(key, "sound_shop_item_%d", self->selected);
                showText(self, self->texts[0], key, style);
                style = self->textStyle;
                self->texts[1] = addText("shop_text", "shop_query_buy", &style);
                PLACE_LABEL(SHandle_h2p(self->texts[1]), self->textPlace);
                TextLabel_setStays(SHandle_h2p(self->texts[1]), 1);
                TextLabel_setShowsNextPage(SHandle_h2p(self->texts[1]), 0);
                LayoutSet_show(layouts, "ui_shop_buttonnavi", false);
                self->step = SHOP_ASKS;
                self->framesLeft = SHOP_PAUSE;
                playSound(&self->acceptSound);
                ShopMenu_showArrows(self, false, false);
            } else {
                playSound(&self->refuseSound);
            }
        }
        break;
    }
    case SHOP_ASKS:
        ShopDisplays_showEnergy(displays, 180, true);
        if (!self->question && self->framesLeft-- < 0) {
            YesNoWindow *question = (YesNoWindow *)_Znwj(sizeof(YesNoWindow));
            YesNoWindow_construct(question, 0, 0, WINDOW_NONE, true, true);
            self->question = question;
            YesNoWindow_move(question, 0.0f, 0.04f);
        }
        if (self->question && YesNoWindow_isClosed(self->question)) {
            switch (YesNoWindow_getAnswer(self->question)) {
            case ANSWER_YES:
                SoundShop_buy(self, self->selected);
                break;
            case ANSWER_NO:
            case ANSWER_CANCELLED:
                removeText(self->texts[0]);
                removeText(self->texts[1]);
                self->step = SHOP_CHOOSES;
                break;
            }
            if (self->question) {
                YesNoWindow *question = self->question;
                YesNoWindow_destruct(question);
                _ZdlPv(question);
            }
            self->question = 0;
        }
        break;
    case SHOP_BOUGHT:
        if (TextLabel_hasEnded(SHandle_h2p(self->texts[1]))) {
            removeText(self->texts[0]);
            removeText(self->texts[1]);
            removeText(self->texts[2]);
            self->step = SHOP_WAITS;
            self->framesLeft = SHOP_PAUSE;
        }
        break;
    case SHOP_TOO_EXPENSIVE:
        if (TextLabel_hasEnded(SHandle_h2p(self->texts[0]))) {
            removeText(self->texts[0]);
            self->step = SHOP_CHOOSES;
        }
        break;
    case SHOP_WAITS:
        if (self->framesLeft-- < 0)
            self->step = SHOP_CHOOSES;
        break;
    case SHOP_LEAVES:
        self->hasLeft = true;
        break;
    }
}

/* Pays, takes one thing of this kind from the stock and shows three lines: its name, "you got it" and what kind it is. */
void SoundShop_buy(SoundShop *self, s32 index)
{
    simd::Octaword style, refusalStyle;
    ShopItem item;
    char key[64];
    s32 chips = D_006499D4;
    s32 price = soundShop_goods[self->selected].price;

    removeText(self->texts[0]);
    removeText(self->texts[1]);
    if (chips < price) {
        refusalStyle = self->textStyle;
        self->texts[0] = addText("shop_text", "shop_be_short", &refusalStyle);
        PLACE_LABEL(SHandle_h2p(self->texts[0]), self->textPlace);
        self->step = SHOP_TOO_EXPENSIVE;
        return;
    }

    /* The three lines: name, "you got it" and kind stand as 2, 2, 1 or, with prizeBelow, as 3, 1, 2. */
#ifdef VERSION_SCPS_15096
    const bool prizeBelow = false;
#else
    u8 prizeBelow = language_isEuropean;
#endif
    ShopDisplays_addChips(&self->displays, -price);
    item.number = -1;
    item.series = 0;
    item.name.lo = 0;
    item.name.hi = 0;
    /* matching device: goods[index].kind, with the offset added after the address of the first kind. */
    const char *kind = *(const char *const *)((u32)&soundShop_goods[0].kind + index * sizeof(ShopGoods));
    ShopStock_takeRandomItem(&self->stock, kind, &item);
    style = self->textStyle;
    self->texts[0] = addText("itemtext", (const char *)&item.name, &style);
    TextLabel_setStays(SHandle_h2p(self->texts[0]), 1);
    if (prizeBelow)
        PLACE_LABEL(SHandle_h2p(self->texts[0]), twoLinesBelow(self));
    else
        PLACE_LABEL(SHandle_h2p(self->texts[0]), lineBelow(self));

    style = self->textStyle;
    self->texts[1] = addText("shop_text", "shop_get", &style);
    if (prizeBelow)
        PLACE_LABEL(SHandle_h2p(self->texts[1]), self->textPlace);
    else
        PLACE_LABEL(SHandle_h2p(self->texts[1]), lineBelow(self));

    sprintf(key, "sound_shop_item_%d", self->selected);
    style = self->textStyle;
    self->texts[2] = addText("shop_text", key, &style);
    TextLabel_setStays(SHandle_h2p(self->texts[2]), 1);
    if (prizeBelow)
        PLACE_LABEL(SHandle_h2p(self->texts[2]), lineBelow(self));
    else
        PLACE_LABEL(SHandle_h2p(self->texts[2]), self->textPlace);

    SoundShop_updateGoods(self);
    playSound(&self->itemSound);
    self->step = SHOP_BOUGHT;
    AnimatedLayout_setColor(LayoutSet_findText(&self->layouts, soundShop_goods[self->selected].name), DIM, DIM, DIM);
}

void SoundShop_draw(SoundShop *self)
{
    if (self->step >= SHOP_CHOOSES)
        LayoutSet_draw(&self->layouts);
}

void SoundShop_close(SoundShop *self)
{
    removeText(self->texts[0]);
    LayoutSet_clear(&self->layouts);
    self->step = SHOP_CLOSED;
    ShopMenu_unload(self);
}

bool SoundShop_isDone(SoundShop *self)
{
    return self->hasLeft;
}

/* ---- The book shop ------------------------------------------------------------------------------------------------------ */

void BookShop_open(BookShop *self)
{
    ShopMenu_load(self, bookShop_goods, BookShop::GOODS);
    simd::Octaword visitedName, cameraName;
    enterShop(self, visitedName, "approach_bookshop", "shopin_book");
    placeCamera(self, 19.2f, 26.7f, 46.5f, 84.9f, 54.9f);
    turnCamera(self, cameraName);
}

static inline void destroyBookShop(BookShop *self)
{
    *(const void ***)self = BookShop_vtable;
    removeText(self->texts[0]);
    removeText(self->texts[1]);
    removeText(self->texts[2]);
    removeText(self->titleText);
    leaveShop(self);
}

void BookShop_destruct_base(BookShop *self)
{
    destroyBookShop(self);
    endWithCall();
}

void BookShop_destruct(BookShop *self)
{
    destroyBookShop(self);
    endWithCall();
}

void BookShop_delete(BookShop *self)
{
    destroyBookShop(self);
    _ZdlPv(self);
}

/* Shows for each of the goods what the stock says about its kind: when the shop opens and after a purchase. */
void BookShop_updateGoods(BookShop *self)
{
    for (s32 i = 0; i < BookShop::GOODS; i++) {
        const ShopGoods *goods = bookShop_goods;
        /* matching device: keeps the address of the table as the first operand of the addition. */
        asm("" : "+r"(goods));
        goods += i;
        ShopGoodsPanel *panel = &self->panels.first[i];
        ShopGoodsPanel_setStatus(panel, ShopStock_getStatus(&self->stock, goods->kind));
    }
}

/* Every frame: one step of the shop. After a diary or a story was bought, SHOP_SHOWS_ITEM shows its text on the whole
 * screen until the player has read it; a hint is only added to the collection. */
void BookShop_update(BookShop *self)
{
    char key[64];
    simd::Octaword style, name;    /* matching device: the copies that are passed on, declared for the whole function */
    ShopExplanation **explanation = &self->explanation;
    ShopDisplays *displays = &self->displays;
    ShopDisplays_update(displays);
    if (StationCommentSlot_isRunning(explanation)) {
        StationCommentSlot_update(explanation);
        return;
    }
    LayoutSet *layouts = &self->layouts;
    if (self->question) {
        YesNoWindow_update(self->question);
        YesNoWindow_draw(self->question);
    }
    LayoutSet_update(layouts);
    switch (self->step) {
    case SHOP_OPENS:
        ShopMenu_showLayouts(self, 2);
        self->step = SHOP_CHOOSES;
        BookShop_updateGoods(self);
        break;
    case SHOP_CHOOSES: {
        ShopDisplays_showEnergy(displays, 180, true);
        LayoutSet_show(layouts, "ui_shop_buttonnavi", true);
        MenuPad *pad = menuKeys;
        s32 input = MenuKeys_get(pad, 4);
        s32 last = self->selected;
        if (input == MENU_RIGHT || input == MENU_PAGE_RIGHT)
            ++self->selected;
        if (input == MENU_LEFT || input == MENU_PAGE_LEFT)
            --self->selected;
        if (self->selected < 0)
            self->selected = 0;
        if (self->selected >= BookShop::GOODS)
            self->selected = BookShop::GOODS - 1;
        if (last != self->selected || !(u8)SHandle_isAlive(self->texts[0])) {
            removeText(self->texts[0]);
            removeText(self->texts[1]);
            if (chosenStatus(self, self->selected) == SHOP_VEILED) {
                showText(self, self->texts[0], "shop_veiled", name);
            } else {
                sprintf(key, "book_shop_item_%d", self->selected);
                showText(self, self->texts[0], key, style);
                sprintf(key, "book_shop_exp_%d", self->selected);
                showText(self, self->texts[1], key, style);
            }
            ShopMenu_showArrows(self, self->selected != 0, self->selected != BookShop::GOODS - 1);
            playSound(&self->moveSound);
        }
        /* The row glides so that the chosen one is in the middle; the others are dark. */
        for (s32 i = 0; i < BookShop::GOODS; ++i) {
            const ShopGoods *goods = bookShop_goods;
            s32 offset = i * sizeof(ShopGoods);
            makeName(&name, goodsAt(goods, offset)->name);
            AnimatedLayout *layout = LayoutSet_find(layouts, name);
            /* matching device: hides the address of the table, so that it is added a second time. The two extra operands of the
               later versions keep their registers. */
#ifdef VERSION_SCPS_15096
            asm("" : "+r"(goods));
#else
            asm("" : "+r"(goods) : "r"(self), "r"(layouts));
#endif
            f32 place = goodsAt(goods, offset)->place - self->selected * SHOP_ROW_STEP;
            f32 light = 1.0f;
            layout->time.step = 0.5f;
            layout->time.target = place;
            if (i != self->selected)
                light = DIM;
            AnimatedLayout_setColor(layout, light, light, light);
        }
        if (MenuKeys_get(pad, 0) == MENU_CANCEL) {
            removeText(self->texts[0]);
            removeText(self->texts[1]);
            LayoutSet_showAll(layouts, false);
            playSound(&self->cancelSound);
            self->step = SHOP_LEAVES;
        } else if (MenuKeys_get(pad, 0) == MENU_ACCEPT) {
            if (chosenStatus(self, self->selected) == SHOP_FOR_SALE) {
                removeText(self->texts[0]);
                removeText(self->texts[1]);
                sprintf(key, "book_shop_item_%d", self->selected);
                showText(self, self->texts[0], key, style);
                style = self->textStyle;
                self->texts[1] = addText("shop_text", "shop_query_buy", &style);
                PLACE_LABEL(SHandle_h2p(self->texts[1]), self->textPlace);
                TextLabel_setStays(SHandle_h2p(self->texts[1]), 1);
                TextLabel_setShowsNextPage(SHandle_h2p(self->texts[1]), 0);
                LayoutSet_show(layouts, "ui_shop_buttonnavi", false);
                self->step = SHOP_ASKS;
                self->framesLeft = SHOP_PAUSE;
                playSound(&self->acceptSound);
                ShopMenu_showArrows(self, false, false);
            } else {
                playSound(&self->refuseSound);
            }
        }
        break;
    }
    case SHOP_ASKS:
        ShopDisplays_showEnergy(displays, 180, true);
        if (!self->question && self->framesLeft-- < 0) {
            YesNoWindow *question = (YesNoWindow *)_Znwj(sizeof(YesNoWindow));
            YesNoWindow_construct(question, 0, 0, WINDOW_NONE, true, true);
            self->question = question;
            YesNoWindow_move(question, 0.0f, 0.04f);
        }
        if (self->question && YesNoWindow_isClosed(self->question)) {
            switch (YesNoWindow_getAnswer(self->question)) {
            case ANSWER_YES:
                BookShop_buy(self, self->selected);
                break;
            case ANSWER_NO:
            case ANSWER_CANCELLED:
                removeText(self->texts[0]);
                removeText(self->texts[1]);
                self->step = SHOP_CHOOSES;
                break;
            }
            if (self->question) {
                YesNoWindow *question = self->question;
                YesNoWindow_destruct(question);
                _ZdlPv(question);
            }
            self->question = 0;
        }
        break;
    case SHOP_BOUGHT:
        if (TextLabel_hasEnded(SHandle_h2p(self->texts[1]))) {
            removeText(self->texts[0]);
            removeText(self->texts[1]);
            self->itemStep = BookShop::OPENS_TEXT;
            self->step = SHOP_SHOWS_ITEM;
        }
        break;
    case SHOP_SHOWS_ITEM:
        if (((u8)SHandle_isAlive(self->texts[0]) && TextLabel_hasEnded(SHandle_h2p(self->texts[0])))
                || self->itemStep == BookShop::OPENS_TEXT) {
            removeText(self->texts[0]);
            removeText(self->texts[1]);
            removeText(self->texts[2]);
            removeText(self->titleText);
            switch (self->itemStep) {
            case BookShop::SHOWS_TEXT:
                LayoutSet_show(layouts, "ui_gallery_doc", false);
                LayoutSet_show(layouts, "ui_gallery_namewindow", false);
                ShopMenu_setShown(self, true);
                BookShop_updateGoods(self);
                self->step = SHOP_WAITS;
                self->framesLeft = SHOP_PAUSE;
                break;
            case BookShop::OPENS_TEXT:
                if (self->selected == BookShop::HINT) {
                    self->step = SHOP_WAITS;
                    self->framesLeft = SHOP_PAUSE;
                } else {
                    f32 one = 1.0f;
                    makeName(&name, "ui_gallery_doc");
                    AnimatedLayout *layout = LayoutSet_find(layouts, name);
                    AnimatedLayout_show(layout, true);
                    AnimatedLayout_showPart(layout, "ui_gallery_doc_bg", false);
                    f32 end = layout->layout->data->length - one;
                    layout->time.step = one;
                    layout->time.target = end;
                    makeName(&name, "ui_gallery_namewindow");
                    layout = LayoutSet_find(layouts, name);
                    AnimatedLayout_show(layout, true);
                    end = layout->layout->data->length - one;
                    layout->time.step = one;
                    layout->time.target = end;
                    strcpy(key, (const char *)&self->itemName);
                    style = self->titleStyle;
                    self->titleText = addText("itemtext", key, &style);
                    PLACE_LABEL(SHandle_h2p(self->titleText), m2c_ee_vec4_bits(256, 32, one, one));
                    TextLabel_setCentred(SHandle_h2p(self->titleText), 1);
                    TextLabel_setStays(SHandle_h2p(self->titleText), 1);
                    strcat(key, "_text");
                    style = self->longTextStyle;
                    self->texts[0] = addText("itemtext", key, &style);
                    PLACE_LABEL(SHandle_h2p(self->texts[0]), m2c_ee_vec4_bits(64, 100, one, one));
                    TextLabel_setShowsNextPage(SHandle_h2p(self->texts[0]), 1);
                    ShopDisplays_hideEnergy(displays);
                    ShopMenu_setShown(self, false);
                    playSound(&self->showSound);
                }
                self->itemStep = BookShop::SHOWS_TEXT;
                break;
            }
        }
        break;
    case SHOP_TOO_EXPENSIVE:
        if (TextLabel_hasEnded(SHandle_h2p(self->texts[0]))) {
            removeText(self->texts[0]);
            self->step = SHOP_CHOOSES;
        }
        break;
    case SHOP_WAITS:
        if (self->framesLeft-- < 0)
            self->step = SHOP_CHOOSES;
        break;
    case SHOP_LEAVES:
        self->hasLeft = true;
        break;
    }
    /* matching device: hides that this is the address in layouts, so that it is computed again. */
    u32 menu = (u32)self;
    asm("" : : "r"(self));
    LayoutSet_update((LayoutSet *)(menu + 0x0C));
}

/* As SoundShop_buy; the name is kept for the text that is shown next. */
void BookShop_buy(BookShop *self, s32 index)
{
    simd::Octaword style, refusalStyle;
    ShopItem item;
    char key[64];
    s32 chips = D_006499D4;
    s32 price = bookShop_goods[self->selected].price;

    removeText(self->texts[0]);
    removeText(self->texts[1]);
    if (chips < price) {
        refusalStyle = self->textStyle;
        self->texts[0] = addText("shop_text", "shop_be_short", &refusalStyle);
        PLACE_LABEL(SHandle_h2p(self->texts[0]), self->textPlace);
        self->step = SHOP_TOO_EXPENSIVE;
        return;
    }

    /* The three lines: name, "you got it" and kind stand as 2, 2, 1 or, with prizeBelow, as 3, 1, 2. */
#ifdef VERSION_SCPS_15096
    const bool prizeBelow = false;
#else
    u8 prizeBelow = language_isEuropean;
#endif
    ShopDisplays_addChips(&self->displays, -price);
    item.number = -1;
    item.series = 0;
    item.name.lo = 0;
    item.name.hi = 0;
    /* matching device: goods[index].kind, with the offset added after the address of the first kind. */
    const char *kind = *(const char *const *)((u32)&bookShop_goods[0].kind + index * sizeof(ShopGoods));
    ShopStock_takeRandomItem(&self->stock, kind, &item);
    style = self->textStyle;
    self->texts[0] = addText("itemtext", (const char *)&item.name, &style);
    TextLabel_setStays(SHandle_h2p(self->texts[0]), 1);
    if (prizeBelow)
        PLACE_LABEL(SHandle_h2p(self->texts[0]), twoLinesBelow(self));
    else
        PLACE_LABEL(SHandle_h2p(self->texts[0]), lineBelow(self));

    style = self->textStyle;
    self->texts[1] = addText("shop_text", "shop_get", &style);
    if (prizeBelow)
        PLACE_LABEL(SHandle_h2p(self->texts[1]), self->textPlace);
    else
        PLACE_LABEL(SHandle_h2p(self->texts[1]), lineBelow(self));

    sprintf(key, "book_shop_item_%d", self->selected);
    style = self->textStyle;
    self->texts[2] = addText("shop_text", key, &style);
    TextLabel_setStays(SHandle_h2p(self->texts[2]), 1);
    if (prizeBelow)
        PLACE_LABEL(SHandle_h2p(self->texts[2]), lineBelow(self));
    else
        PLACE_LABEL(SHandle_h2p(self->texts[2]), self->textPlace);

    self->itemName = item.name;
    BookShop_updateGoods(self);
    self->step = SHOP_BOUGHT;
    playSound(&self->itemSound);
    AnimatedLayout_setColor(LayoutSet_findText(&self->layouts, bookShop_goods[self->selected].name), DIM, DIM, DIM);
}

void BookShop_draw(BookShop *self)
{
    if (self->step >= SHOP_CHOOSES)
        LayoutSet_draw(&self->layouts);
}

void BookShop_close(BookShop *self)
{
    removeText(self->texts[0]);
    LayoutSet_clear(&self->layouts);
    self->step = SHOP_CLOSED;
    ShopMenu_unload(self);
}

bool BookShop_isDone(BookShop *self)
{
    return self->hasLeft;
}

/* ---- The hobby shop ----------------------------------------------------------------------------------------------------- */

void HobbyShop_open(HobbyShop *self)
{
    ShopMenu_load(self, hobbyShop_goods, HobbyShop::GOODS);
    ShopPictures **pictures = (ShopPictures **)_Znwj(sizeof(ShopPictures *));
    ShopPictures_construct(pictures);
    self->pictures = pictures;
    simd::Octaword visitedName, cameraName;
    /* As enterShop. */
    ShopExplanation **explanation = &self->explanation;
    StationCommentSlot_startIfNew(explanation, "approach_hobbyshop");
    if (!D_006499D4)
        StationCommentSlot_add(explanation, "area", "c_u10");
    self->step = SHOP_OPENS;
    NamedValues *values = getGameValues();
    makeName(&visitedName, "shopin_hobby");
    Variables_setNumber(values, &visitedName, 1);
    /* As placeCamera; here x and y of the camera are the same number.
     * matching device: the registers in which the original makes the two vectors. */
    register s32 lane asm("t7") = bitsOf(-47.2f);
    register s32 zero asm("t4") = 0;
    register s32 height asm("t5") = bitsOf(15.1f);
    s128 zw = m2c_ee_ppacw_bits(zero, lane);
    s128 xy = m2c_ee_ppacw_bits(height, height);
    lane = bitsOf(78.3f);
    s128 targetXY = m2c_ee_ppacw_bits(height, lane);
    lane = bitsOf(-45.8f);
    s128 targetZW = m2c_ee_ppacw_bits(zero, lane);
    s128 position = m2c_ee_ppacw(zw, xy);
    s128 target = m2c_ee_ppacw(targetZW, targetXY);
    self->cameraTarget = (u128)target;
    self->cameraPosition = (u128)position;
    turnCamera(self, cameraName);
}

static inline void destroyHobbyShop(HobbyShop *self)
{
    *(const void ***)self = HobbyShop_vtable;
    removeText(self->texts[0]);
    removeText(self->texts[1]);
    removeText(self->texts[2]);
    leaveShop(self);
}

void HobbyShop_destruct_base(HobbyShop *self)
{
    destroyHobbyShop(self);
    endWithCall();
}

void HobbyShop_destruct(HobbyShop *self)
{
    destroyHobbyShop(self);
    endWithCall();
}

void HobbyShop_delete(HobbyShop *self)
{
    destroyHobbyShop(self);
    _ZdlPv(self);
}

/* Shows for each of the goods what the stock says about its kind: when the shop opens and after a purchase. */
void HobbyShop_updateGoods(HobbyShop *self)
{
    for (s32 i = 0; i < HobbyShop::GOODS; i++) {
        const ShopGoods *goods = hobbyShop_goods;
        /* matching device: keeps the address of the table as the first operand of the addition. */
        asm("" : "+r"(goods));
        goods += i;
        ShopGoodsPanel *panel = &self->panels.first[i];
        ShopGoodsPanel_setStatus(panel, ShopStock_getStatus(&self->stock, goods->kind));
    }
}

/* Every frame: one step of the shop. After the picture lottery, SHOP_SHOWS_ITEM loads the picture that was won and shows it with
 * its name; the layout "ui_gallery_pic" gets it in the place of its texture "ui_galpic_secret01". */
void HobbyShop_update(HobbyShop *self)
{
    char key[64];
    simd::Octaword style, name;    /* matching device: the copies that are passed on, declared for the whole function */
    ShopExplanation **explanation = &self->explanation;
    ShopDisplays *displays = &self->displays;
    ShopDisplays_update(displays);
    ShopPictures_update(self->pictures);
    if (StationCommentSlot_isRunning(explanation)) {
        StationCommentSlot_update(explanation);
        return;
    }
    LayoutSet *layouts = &self->layouts;
    if (self->question) {
        YesNoWindow_update(self->question);
        YesNoWindow_draw(self->question);
    }
    LayoutSet_update(layouts);
    switch (self->step) {
    case SHOP_OPENS:
        ShopMenu_showLayouts(self, 3);
        HobbyShop_updateGoods(self);
        self->step = SHOP_CHOOSES;
        break;
    case SHOP_CHOOSES: {
        ShopDisplays_showEnergy(displays, 180, true);
        LayoutSet_show(layouts, "ui_shop_buttonnavi", true);
        MenuPad *pad = menuKeys;
        s32 last = self->selected;
        s32 input = MenuKeys_get(pad, 4);
        if (input == MENU_RIGHT || input == MENU_PAGE_RIGHT)
            ++self->selected;
        if (input == MENU_LEFT || input == MENU_PAGE_LEFT)
            --self->selected;
        if (self->selected < 0)
            self->selected = 0;
        if (self->selected >= HobbyShop::GOODS)
            self->selected = HobbyShop::GOODS - 1;
        if (last != self->selected || !(u8)SHandle_isAlive(self->texts[0])) {
            removeText(self->texts[0]);
            removeText(self->texts[1]);
            if (chosenStatus(self, self->selected) == SHOP_VEILED) {
                showText(self, self->texts[0], "shop_veiled", name);
            } else {
                sprintf(key, "hobby_shop_item_%d", self->selected);
                showText(self, self->texts[0], key, style);
                sprintf(key, "hobby_shop_exp_%d", self->selected);
                showText(self, self->texts[1], key, style);
            }
            ShopMenu_showArrows(self, self->selected != 0, self->selected != HobbyShop::GOODS - 1);
            playSound(&self->moveSound);
        }
        /* The row glides so that the chosen one is in the middle; the others are dark. */
        for (s32 i = 0; i < HobbyShop::GOODS; ++i) {
            const ShopGoods *goods = hobbyShop_goods;
            s32 offset = i * sizeof(ShopGoods);
            makeName(&name, goodsAt(goods, offset)->name);
            AnimatedLayout *layout = LayoutSet_find(layouts, name);
            /* matching device: hides the address of the table, so that it is added a second time. The two extra operands of the
               later versions keep their registers. */
#ifdef VERSION_SCPS_15096
            asm("" : "+r"(goods));
#else
            asm("" : "+r"(goods) : "r"(self), "r"(layouts));
#endif
            f32 place = goodsAt(goods, offset)->place - self->selected * SHOP_ROW_STEP;
            f32 light = 1.0f;
            layout->time.step = 0.5f;
            layout->time.target = place;
            if (i != self->selected)
                light = DIM;
            AnimatedLayout_setColor(layout, light, light, light);
        }
        if (MenuKeys_get(pad, 0) == MENU_CANCEL) {
            removeText(self->texts[0]);
            removeText(self->texts[1]);
            LayoutSet_showAll(layouts, false);
            playSound(&self->cancelSound);
            self->step = SHOP_LEAVES;
        } else if (MenuKeys_get(pad, 0) == MENU_ACCEPT) {
            if (chosenStatus(self, self->selected) == SHOP_FOR_SALE) {
                removeText(self->texts[0]);
                removeText(self->texts[1]);
                sprintf(key, "hobby_shop_item_%d", self->selected);
                showText(self, self->texts[0], key, style);
                style = self->textStyle;
                self->texts[1] = addText("shop_text", "shop_query_buy", &style);
                PLACE_LABEL(SHandle_h2p(self->texts[1]), self->textPlace);
                TextLabel_setStays(SHandle_h2p(self->texts[1]), 1);
                TextLabel_setShowsNextPage(SHandle_h2p(self->texts[1]), 0);
                LayoutSet_show(layouts, "ui_shop_buttonnavi", false);
                self->step = SHOP_ASKS;
                self->framesLeft = SHOP_PAUSE;
                playSound(&self->acceptSound);
                ShopMenu_showArrows(self, false, false);
            } else {
                playSound(&self->refuseSound);
            }
        }
        break;
    }
    case SHOP_ASKS:
        ShopDisplays_showEnergy(displays, 180, true);
        if (!self->question && self->framesLeft-- < 0) {
            YesNoWindow *question = (YesNoWindow *)_Znwj(sizeof(YesNoWindow));
            YesNoWindow_construct(question, 0, 0, WINDOW_NONE, true, true);
            self->question = question;
            YesNoWindow_move(question, 0.0f, 0.04f);
        }
        if (self->question && YesNoWindow_isClosed(self->question)) {
            switch (YesNoWindow_getAnswer(self->question)) {
            case ANSWER_YES:
                HobbyShop_buy(self, self->selected);
                break;
            case ANSWER_NO:
            case ANSWER_CANCELLED:
                removeText(self->texts[0]);
                self->step = SHOP_CHOOSES;
                break;
            }
            if (self->question) {
                YesNoWindow *question = self->question;
                YesNoWindow_destruct(question);
                _ZdlPv(question);
            }
            self->question = 0;
        }
        break;
    case SHOP_BOUGHT:
        if (TextLabel_hasEnded(SHandle_h2p(self->texts[1]))) {
            removeText(self->texts[0]);
            removeText(self->texts[1]);
            removeText(self->texts[2]);
            self->itemStep = HobbyShop::LOADS_PICTURE;
            self->step = SHOP_SHOWS_ITEM;
        }
        break;
    case SHOP_SHOWS_ITEM:
        switch (self->itemStep) {
        case HobbyShop::LOADS_PICTURE:
            if (self->selected == HobbyShop::PICTURE_LOTTERY) {
                ShopPictures_request(self->pictures, self->itemNumber);
                ShopMenu_setShown(self, false);
                self->itemStep = HobbyShop::WAITS_FOR_PICTURE;
            } else {
                removeText(self->texts[0]);
                removeText(self->texts[1]);
                self->step = SHOP_WAITS;
                self->framesLeft = SHOP_PAUSE;
            }
            break;
        case HobbyShop::WAITS_FOR_PICTURE:
            if (ShopPictures_isLoaded(self->pictures, self->itemNumber)) {
                UnpackedFile file(ShopPictures_getData(self->pictures, self->itemNumber));
                TextureManager *textures = getTexDb();
                TexDb_add(textures, "ui_galpic_secret01", ArchiveReader_getTextureData(&file, 0), 1);
                AnimatedLayout *layout = LayoutSet_findText(layouts, "ui_gallery_pic");
                if (layout) {
                    AnimatedLayout_show(layout, true);
                    Layout_setFlags(layout->layout, 0x80000);
                }
                layout = LayoutSet_findText(layouts, "ui_gallery_comment_window");
                if (layout) {
                    AnimatedLayout_show(layout, true);
                    layout->time.value = layout->layout->data->length - 1.0f;
                }
                removeText(self->texts[0]);
                const char *itemName = (const char *)&self->itemName;
                makeName(&name, "default");
                self->texts[0] = addText("itemtext", itemName, &name);
                PLACE_LABEL(SHandle_h2p(self->texts[0]), m2c_ee_vec4_bits(256, 350, 1, 1));
                TextLabel_setCentred(SHandle_h2p(self->texts[0]), 1);
                TextLabel_setInstant(SHandle_h2p(self->texts[0]), 1);
                self->itemStep = HobbyShop::SHOWS_PICTURE;
                playSound(&self->showSound);
            }
            break;
        case HobbyShop::SHOWS_PICTURE:
            if (TextLabel_hasEnded(SHandle_h2p(self->texts[0]))) {
                removeText(self->texts[0]);
                LayoutSet_show(layouts, "ui_gallery_pic", false);
                LayoutSet_show(layouts, "ui_gallery_comment_window", false);
                self->itemStep = HobbyShop::FREES_PICTURE;
            }
            break;
        case HobbyShop::FREES_PICTURE: {
            UnpackedFile file(ShopPictures_getData(self->pictures, self->itemNumber));
            TextureManager *textures = getTexDb();
            TexDb_remove(textures, "ui_galpic_secret01", ArchiveReader_getTextureData(&file, 0));
            ShopPictures_free(self->pictures, self->itemNumber);
            ShopMenu_setShown(self, true);
            HobbyShop_updateGoods(self);
            self->step = SHOP_WAITS;
            self->framesLeft = SHOP_PAUSE;
            break;
        }
        }
        break;
    case SHOP_TOO_EXPENSIVE:
        if (TextLabel_hasEnded(SHandle_h2p(self->texts[0]))) {
            removeText(self->texts[0]);
            self->step = SHOP_CHOOSES;
        }
        break;
    case SHOP_WAITS:
        if (self->framesLeft-- < 0)
            self->step = SHOP_CHOOSES;
        break;
    case SHOP_LEAVES:
        self->hasLeft = true;
        break;
    }
}

/* As SoundShop_buy; the number of the thing is kept too, because the picture of a lot is loaded next. */
void HobbyShop_buy(HobbyShop *self, s32 index)
{
    simd::Octaword style, refusalStyle;
    ShopItem item;
    char key[64];
    s32 chips = D_006499D4;
    s32 price = hobbyShop_goods[self->selected].price;

    removeText(self->texts[0]);
    removeText(self->texts[1]);
    if (chips < price) {
        refusalStyle = self->textStyle;
        self->texts[0] = addText("shop_text", "shop_be_short", &refusalStyle);
        PLACE_LABEL(SHandle_h2p(self->texts[0]), self->textPlace);
        self->step = SHOP_TOO_EXPENSIVE;
        return;
    }

    /* The three lines: name, "you got it" and kind stand as 2, 2, 1 or, with prizeBelow, as 3, 1, 2. */
#ifdef VERSION_SCPS_15096
    const bool prizeBelow = false;
#else
    u8 prizeBelow = language_isEuropean;
#endif
    ShopDisplays_addChips(&self->displays, -price);
    item.number = -1;
    item.series = 0;
    item.name.lo = 0;
    item.name.hi = 0;
    /* matching device: goods[index].kind, with the offset added after the address of the first kind. */
    const char *kind = *(const char *const *)((u32)&hobbyShop_goods[0].kind + index * sizeof(ShopGoods));
    ShopStock_takeRandomItem(&self->stock, kind, &item);
    style = self->textStyle;
    self->texts[0] = addText("itemtext", (const char *)&item.name, &style);
    TextLabel_setStays(SHandle_h2p(self->texts[0]), 1);
    if (prizeBelow)
        PLACE_LABEL(SHandle_h2p(self->texts[0]), twoLinesBelow(self));
    else
        PLACE_LABEL(SHandle_h2p(self->texts[0]), lineBelow(self));

    style = self->textStyle;
    self->texts[1] = addText("shop_text", "shop_get", &style);
    if (prizeBelow)
        PLACE_LABEL(SHandle_h2p(self->texts[1]), self->textPlace);
    else
        PLACE_LABEL(SHandle_h2p(self->texts[1]), lineBelow(self));

    if (self->selected == HobbyShop::PICTURE_LOTTERY)
        shop_makeMessageKey(key, item.series);
    else
        sprintf(key, "hobby_shop_item_%d", self->selected);
    style = self->textStyle;
    self->texts[2] = addText("shop_text", key, &style);
    TextLabel_setStays(SHandle_h2p(self->texts[2]), 1);
    if (prizeBelow)
        PLACE_LABEL(SHandle_h2p(self->texts[2]), lineBelow(self));
    else
        PLACE_LABEL(SHandle_h2p(self->texts[2]), self->textPlace);

    HobbyShop_updateGoods(self);
    self->step = SHOP_BOUGHT;
    self->itemNumber = item.number;
    self->itemName = item.name;
    if (self->selected >= HobbyShop::MGS && self->selected <= HobbyShop::APFI)
        makeName(&refusalStyle, "COM2_SYS_1up_1");
    else
        refusalStyle = self->itemSound;
    playSound(&refusalStyle);
    AnimatedLayout_setColor(LayoutSet_findText(&self->layouts, hobbyShop_goods[self->selected].name), DIM, DIM, DIM);
}

void HobbyShop_draw(HobbyShop *self)
{
    if (self->step >= SHOP_CHOOSES)
        LayoutSet_draw(&self->layouts);
}

void HobbyShop_close(HobbyShop *self)
{
    removeText(self->texts[0]);
    LayoutSet_clear(&self->layouts);
    self->step = SHOP_CLOSED;
    ShopMenu_unload(self);
    ShopPictures **pictures = self->pictures;
    if (pictures) {
        ShopPictures_destruct(pictures);
        _ZdlPv(pictures);
    }
}

bool HobbyShop_isDone(HobbyShop *self)
{
    return self->hasLeft;
}

/* ---- The object that opens a shop, and the constructors ------------------------------------------------------------------ */

/* ScreenLauncherEntity_create makes it for the objects "shop_super", "shop_hobby", "shop_book" and "shop_record" of the stage. */
ShopScreen *ShopScreen_create(s32 kind)
{
    ShopScreen *self = (ShopScreen *)_Znwj(sizeof(ShopScreen));
    *(const void ***)self = ShopScreen_vtable;
    self->wasActive = false;
    self->isActive = false;
    self->kind = kind;
    self->unknown_0C = 0;
    self->isOpen = 0;
    self->menu = 0;
    return self;
}

static inline void destroyMenu(ShopMenu *self)
{
    *(const void ***)self = ShopMenu_vtable;
    ShopDisplays_restore(&self->displays);
    YesNoWindow *question = self->question;
    if (question) {
        YesNoWindow_destruct(question);
        _ZdlPv(question);
    }
    self->question = 0;
    StationCommentSlot_destruct(&self->explanation);
    shopGoodsPanels_destroyRange(self->panels.first, self->panels.last, 0);
    shopGoodsPanels_free(self->panels.first, self->panels.limit - self->panels.first);
    ShopStock_destruct(&self->stock);
    LayoutSet_destruct(&self->layouts);
}

/* The copy that the destructors of the four shops call. */
void ShopMenu_destruct_base(ShopMenu *self)
{
    destroyMenu(self);
    endWithCall();
}

/* Copies panels into new memory; returns the end of the copies. */
ShopGoodsPanel *shopGoodsPanels_copyToNew(ShopGoodsPanel *first, ShopGoodsPanel *last, ShopGoodsPanel *to)
{
    for (; first != last; first++, to++) {
        if (to)
            new ((void *)to) ShopGoodsPanel(*first);
    }
    return to;
}

/* Frees the memory of the list. */
void shopGoodsPanels_free(ShopGoodsPanel *panels, s32 count)
{
    if (count)
        free(panels);
}

/* The destructor of each panel in a list: there is nothing to do. The last
 * parameter is a tag of the library, which chooses between its functions. */
void shopGoodsPanels_destroyRange(ShopGoodsPanel *first, ShopGoodsPanel *last, s32)
{
    while (first != last)
        first++;
}

void ShopScreen_destruct(ShopScreen *self)
{
    *(const void ***)self = ModalScreen_vtable;
}

void ShopScreen_delete(ShopScreen *self)
{
    *(const void ***)self = ModalScreen_vtable;
    _ZdlPv(self);
}

void ShopScreen_draw(ShopScreen *self)
{
    if (self->menu)
        self->menu->draw();
}

/* Every frame while the shop is active: makes and opens the menu in the first one, then runs it until the player has left. */
void ShopScreen_update(ShopScreen *self)
{
    if (!self->isActive)
        return;
    if (!self->isOpen) {
        self->isOpen = 1;
        switch (self->kind) {
        default: {
            VarietyShop *shop = (VarietyShop *)_Znwj(sizeof(VarietyShop));
            VarietyShop_construct(shop);
            self->menu = shop;
            break;
        }
        case SHOP_HOBBY: {
            HobbyShop *shop = (HobbyShop *)_Znwj(sizeof(HobbyShop));
            HobbyShop_construct(shop);
            self->menu = shop;
            break;
        }
        case SHOP_SOUND: {
            SoundShop *shop = (SoundShop *)_Znwj(sizeof(SoundShop));
            ShopMenu_construct_base(shop);
            shop->selected = 0;
            *(const void ***)shop = SoundShop_vtable;
            shop->hasLeft = false;
            shop->texts[0] = 0;
            Reference_set(&shop->texts[1], 0);
            Reference_set(&shop->texts[2], 0);
            self->menu = shop;
            break;
        }
        case SHOP_BOOK: {
            BookShop *shop = (BookShop *)_Znwj(sizeof(BookShop));
            BookShop_construct(shop);
            self->menu = shop;
            break;
        }
        }
        self->menu->open();
    } else {
        self->menu->update();
        if (self->menu->isDone()) {
            self->isActive = false;
            self->isOpen = 0;
            self->menu->close();
            delete self->menu;
            self->menu = 0;
        }
    }
}

void ModalScreen_destruct(ModalScreen *self)
{
    *(const void ***)self = ModalScreen_vtable;
}

void ModalScreen_delete(ModalScreen *self)
{
    *(const void ***)self = ModalScreen_vtable;
    _ZdlPv(self);
}

/* Makes an empty shop without its files; open loads them. */
void ShopMenu_construct_base(ShopMenu *self)
{
    u128 unused[1];     /* matching device: the original has this room on the stack */
    self->step = SHOP_CLOSED;
    *(const void ***)self = ShopMenu_vtable;
    LayoutSet_construct(&self->layouts);
    ShopDisplays *displays = &self->displays;
    asm("" : "+r"(displays));   /* matching device: the address is made here and not at the end */
    ShopStock_construct(&self->stock);
    self->panels.first = 0;
    self->displays.energyFrames = 1;
    self->panels.last = 0;
    self->panels.limit = 0;
    self->displays.shellFrames = 0;
    self->goods = 0;
    self->goodsCount = 0;
    StationCommentSlot_construct(&self->explanation);
    self->question = 0;
    makeName(&self->moveSound, "COM3_NSYS_Cursor");
    makeName(&self->acceptSound, "COM3_NSYS_OK");
    makeName(&self->cancelSound, "COM3_NSYS_Cansel");
    makeName(&self->itemSound, "COM2_SYS_Item_Get");
    makeName(&self->showSound, "COM2_PC_Jump_Ground");
    makeName(&self->refuseSound, "COM3_NSYS_Invalid");
    makeName(&self->textStyle, "shop");
    makeName(&self->titleStyle, "gallery_title");
    makeName(&self->longTextStyle, "gallery_text_long");
    self->textPlace = m2c_ee_vec4_bits(64.0f, 280.0f, 1.0f, 1.0f);
    self->lineHeight = m2c_ee_vec4_bits(0.0f, 36.0f, 0.0f, 0.0f);
    ShopDisplays_hideButtons(displays);
    endWithCall();
}

void ShopMenu_destruct(ShopMenu *self)
{
    destroyMenu(self);
    endWithCall();
}

void ShopMenu_delete(ShopMenu *self)
{
    destroyMenu(self);
    _ZdlPv(self);
}

void VarietyShop_construct(VarietyShop *self)
{
    ShopMenu_construct_base(self);
    self->lottery.item.series = 0;
    self->lottery.item.number = -1;
    self->selected = 0;
    self->hasLeft = false;
    self->texts[0] = 0;
    *(const void ***)self = VarietyShop_vtable;
    self->texts[1] = 0;
    self->texts[2] = 0;
    self->lottery.item.name.hi = 0;
    self->lottery.item.name.lo = 0;
}

void BookShop_construct(BookShop *self)
{
    ShopMenu_construct_base(self);
    self->selected = 0;
    *(const void ***)self = BookShop_vtable;
    self->hasLeft = false;
    self->texts[0] = 0;
    self->texts[1] = 0;
    self->texts[2] = 0;
    self->titleText = 0;
}

void HobbyShop_construct(HobbyShop *self)
{
    ShopMenu_construct_base(self);
    self->selected = 0;
    *(const void ***)self = HobbyShop_vtable;
    self->hasLeft = false;
    self->texts[0] = 0;
    self->texts[1] = 0;
    self->texts[2] = 0;
    self->pictures = 0;
}
}
