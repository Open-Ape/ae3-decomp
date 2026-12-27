/*
 * The display of the robot that the player can control: the mark and the number at the enemy, the aim, the boost and warnings. The
 * robot (RobotHud_showTarget, RobotHud_show) asks in every frame for the parts it wants to see. In the original file the class stands
 * between SwimGauge and RadarPicture. Most of its functions match only with the option -fforce-addr.
 */
#include "game/menus/status_display_internal.h"

static inline void construct(RobotDisplay *self)
{
    for (s32 i = 0; i < ROBOT_PARTS; i++) {
        self->isShown[i] = false;
        self->layouts[i] = 0;
        self->levels[i] = 0;
        self->times[i] = 0;
    }
}

void RobotDisplay_construct_base(RobotDisplay *self)
{
    construct(self);
}

void RobotDisplay_construct(RobotDisplay *self)
{
    construct(self);
}

void RobotDisplay_destruct_base(RobotDisplay *self)
{
    RobotDisplay_unload(self);
}

void RobotDisplay_destruct(RobotDisplay *self)
{
    RobotDisplay_unload(self);
}

/* The player gets into the robot: makes the layouts in a layer of their own. */
void RobotDisplay_load(RobotDisplay *self, void *enemyData, void *boost, void *aim, void *overheat, void *target,
                       void *warning, void *arrowRight, void *arrowLeft)
{
    spriteLayers_create(RobotDisplay::LAYER, 16, 0);
    void *data[ROBOT_PARTS] = {enemyData, boost, aim, overheat, target, warning, arrowRight, arrowLeft};
    for (int i = 0; i < ROBOT_PARTS; i++) {
        if (data[i]) {
            UiLayout *made = (UiLayout *)_Znwj(sizeof(UiLayout));
            /* matching device: a second register for the same address. */
            UiLayout *layout = made;
            asm("" : "+r"(layout));
            clearLayout(made);
            self->layouts[i] = made;
            Layout_setFile(made, data[i]);
            Layout_createSprites(layout, RobotDisplay::LAYER);
            Layout_clearFlags(self->layouts[i], SPRITE_DRAWN_ALWAYS);
        }
        self->levels[i] = 0;
        self->isShown[i] = false;
        self->times[i] = 0;
    }
    self->targetX = 0;
    self->targetY = 0;
    self->aimX = 0;
    self->aimY = 0;
    self->numbers[0] = Layout_findPictureOrFirst(self->layouts[ROBOT_ENEMY_DATA], "s_enemyNum1");
    self->numbers[1] = Layout_findPictureOrFirst(self->layouts[ROBOT_ENEMY_DATA], "s_enemyNum2");
    self->numbers[2] = Layout_findPictureOrFirst(self->layouts[ROBOT_ENEMY_DATA], "s_enemyNum3");
    self->numbers[3] = Layout_findPictureOrFirst(self->layouts[ROBOT_ENEMY_DATA], "s_enemyNum4");
    self->numbers[4] = Layout_findPictureOrFirst(self->layouts[ROBOT_ENEMY_DATA], "s_enemyNum5");
    self->red = self->green = self->blue = 1;
}

/* Frees everything that RobotDisplay_load made. Called when the player leaves the robot and when the stage ends. */
void RobotDisplay_unload(RobotDisplay *self)
{
    for (s32 i = 0; i < ROBOT_PARTS; i++) {
        UiLayout *layout = self->layouts[i];
        if (layout) {
            Layout_clear(layout);
            deleteLayout(self->layouts[i]);
            self->layouts[i] = 0;
        }
    }
    spriteLayers_delete(RobotDisplay::LAYER);
}

/* Shows the mark of the enemy at a place, counted from the middle of the screen. The robot hands over the level 0. */
void RobotDisplay_showTarget(RobotDisplay *self, f32 level, f32 x, f32 y)
{
    self->levels[ROBOT_TARGET] = level;
    self->isShown[ROBOT_TARGET] = true;
    self->targetX = x;
    self->targetY = y;
}

/* Color of aim and target: yellow, or red when an enemy is in reach (probably). */
void RobotDisplay_setColor(RobotDisplay *self, f32 red, f32 green, f32 blue)
{
    self->red = red;
    self->green = green;
    self->blue = blue;
}

/* The robot has less than 30 % of its energy. */
void RobotDisplay_showWarning(RobotDisplay *self)
{
    self->isShown[ROBOT_WARNING] = true;
}

/* The enemy is to the right of the picture. */
void RobotDisplay_showRightArrow(RobotDisplay *self)
{
    self->isShown[ROBOT_ARROW_RIGHT] = true;
}

/* The enemy is to the left of the picture. */
void RobotDisplay_showLeftArrow(RobotDisplay *self)
{
    self->isShown[ROBOT_ARROW_LEFT] = true;
}

void RobotDisplay_showAim(RobotDisplay *self, f32 x, f32 y)
{
    self->aimX = x;
    self->isShown[ROBOT_AIM] = true;
    self->aimY = y;
}

/* Shows a number beside the enemy, probably its distance. Its last three places are shown as hundreds, a 0 and the tens. */
void RobotDisplay_showDistance(RobotDisplay *self, f32 distance)
{
    s32 number = (s32)distance;
    self->digits[3] = 0;
    self->isShown[ROBOT_ENEMY_DATA] = true;
    self->digits[0] = (s32)(distance * 0.0001f);
    self->digits[1] = (number % 10000) / 1000;
    self->digits[2] = (number % 1000) / 100;
    self->digits[4] = (number % 100) / 10;
}

/* The robot hands over half of its boost: 0 to 0.5 (probably). */
void RobotDisplay_showBoost(RobotDisplay *self, f32 level)
{
    self->levels[ROBOT_BOOST] = level;
    self->isShown[ROBOT_BOOST] = true;
}

void RobotDisplay_showOverheat(RobotDisplay *self)
{
    self->isShown[ROBOT_OVERHEAT] = true;
}

/* Every frame: moves the animations of the parts that are shown. The one of the aim stops at its end, the others repeat; the
 * number and the boost have none. */
void RobotDisplay_update(RobotDisplay *self)
{
    for (s32 i = 0; i < ROBOT_PARTS; i++) {
        if (!self->isShown[i] || !self->layouts[i])
            continue;
        switch (i) {
        case ROBOT_AIM: {
            if (self->times[i] >= self->layouts[i]->data->length - 1.0f)
                self->times[i] = self->layouts[i]->data->length - 1.0f;
            else
                self->times[i] += 1.0f;
            break;
        }
        case ROBOT_OVERHEAT:
        case ROBOT_TARGET:
        case ROBOT_WARNING:
        case ROBOT_ARROW_RIGHT:
        case ROBOT_ARROW_LEFT: {
            if (self->times[i] >= self->layouts[i]->data->length - 1.0f)
                self->times[i] = 0.0f;
            else
                self->times[i] += 1.0f;
            break;
        }
        case ROBOT_ENEMY_DATA:
        case ROBOT_BOOST:
        default:
            break;
        }
    }
}

/* Every frame, except in the pause menu: draws the parts that were asked for and forgets them. */
void RobotDisplay_draw(RobotDisplay *self)
{
    if (pauseMenu_isOpen())
        return;
    for (s32 i = 0; i < ROBOT_PARTS; i++) {
        if (self->isShown[i] && self->layouts[i]) {
            Layout_setFlags(self->layouts[i], SPRITE_DRAWN);
            switch (i) {
            case ROBOT_ENEMY_DATA:
                Layout_setPictureTextureFrame(self->layouts[i], self->numbers[0], (f32)self->digits[0]);
                Layout_setPictureTextureFrame(self->layouts[i], self->numbers[1], (f32)self->digits[1]);
                Layout_setPictureTextureFrame(self->layouts[i], self->numbers[2], (f32)self->digits[2]);
                Layout_setPictureTextureFrame(self->layouts[i], self->numbers[3], (f32)self->digits[3]);
                Layout_setPictureTextureFrame(self->layouts[i], self->numbers[4], (f32)self->digits[4]);
                Layout_setOffset(self->layouts[i], self->targetX, self->targetY);
                break;
            case ROBOT_BOOST:
                Layout_setTextureFrame(self->layouts[i], (self->layouts[i]->data->length - 1.0f) * self->levels[i]);
                Layout_setPlaceFrame(self->layouts[i], (self->layouts[i]->data->length - 1.0f) * self->levels[i]);
                Layout_setScaleFrame(self->layouts[i], (self->layouts[i]->data->length - 1.0f) * self->levels[i], 1.0f, 1.0f);
                Layout_setOpacityFrame(self->layouts[i], (self->layouts[i]->data->length - 1.0f) * self->levels[i]);
                break;
            case ROBOT_AIM:
                Layout_setTextureFrame(self->layouts[i], self->times[i]);
                Layout_setPlaceFrame(self->layouts[i], self->times[i]);
                Layout_setScaleFrame(self->layouts[i], self->times[i], 1.0f, 1.0f);
                Layout_setOpacityFrame(self->layouts[i], self->times[i]);
                Layout_setColor(self->layouts[i], self->red, self->green, self->blue);
                Layout_setOffset(self->layouts[i], self->aimX, self->aimY);
                break;
            case ROBOT_TARGET:
                Layout_setPlaceFrame(self->layouts[i], (self->layouts[i]->data->length - 1.0f) * self->levels[i]);
                Layout_setOffset(self->layouts[i], self->targetX, self->targetY);
                Layout_setColor(self->layouts[i], self->red, self->green, self->blue);
                break;
            case ROBOT_OVERHEAT:
            case ROBOT_WARNING:
            case ROBOT_ARROW_RIGHT:
            case ROBOT_ARROW_LEFT:
                Layout_setPlaceFrame(self->layouts[i], self->times[i]);
                Layout_setScaleFrame(self->layouts[i], self->times[i], 1.0f, 1.0f);
                Layout_setOpacityFrame(self->layouts[i], self->times[i]);
                break;
            }
            Layout_setOpacity(self->layouts[i], StatusEnergy_opacity(D_006A3318), 0);
        }
        self->isShown[i] = false;
    }
}
