/*
 * The Monkey Radar. The lamp in the player's hand, the search for monkeys and the view through the radar's camera:
 * include/game/gadgets/radar.h has the classes and the functions that the original had inside them. docs/game/gadgets/radar.md
 * describes what happens from pushing the stick to the picture of the monkey.
 */

#define SIMD_VECTOR_AS_FLOATS   /* simd::Vector is the plain vector type of the compiler here */
#include "game/gadgets/radar.h"
#include "random_range.h"

/* The original has the text "top level" in front of its first number: that is what __PRETTY_FUNCTION__ gives outside of
 * a function, probably in a default argument for finding lost memory. Without it the numbers have other addresses. */
struct MemoryNote {
    static void write(const char *place = __PRETTY_FUNCTION__);
};

/* A turn around the z axis, as a matrix. */
static inline Matrix rotationZ(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    s128 x = makeVec(c, s, 0.0f, 0.0f);
    s128 y = simd_Vector_make(-s, c, 0.0f, 0.0f);
    s128 z = simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f);
    s128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = w;
    return Matrix(m);
}

/* The number, but not below low and not above high. */
static inline f32 between(f32 value, f32 low, f32 high)
{
    /* matching device: the two instructions that the EE has for it, one after the other in the same register. */
    asm("max.s %0,%0,%1" : "+f"(value) : "f"(low));
    asm("min.s %0,%0,%1" : "+f"(value) : "f"(high));
    return value;
}

/* One of two numbers. */
static inline f32 pick(s32 condition, f32 a, f32 b) { return condition ? a : b; }

/*
 * Looks for a side from which the camera can see the monkey: starts near the direction in which it looks (18 degrees to a
 * random side) and goes around it in quarter turns until nothing stands within 30 units. Returns the angle for the camera
 * (CameraSettings::yaw): half a turn more than the angle between the monkey's view and that side. Straight ahead if there is
 * no free side.
 */
f32 radar_findFreeSide(WatchedTarget *target)
{
    u128 position = target->getPosition();
    Vector flat = normalize((Vector)withY(target->getDirection(), 0.0f));
    u128 direction = (u128)flat;
    f32 angle = pick(Random_int(&gameRandom, 0, 2), 0.1f * PI, -0.1f * PI);
    f32 step = PI / 2.0f;
    direction = asBits(transformByRows(rotationY(angle), (Vector)direction));
    Matrix quarter = rotationY(step);
    while (angle < 2.0f * PI) {
        LineHit hit;
        Vector place = add((Vector)position, scale((Vector)direction, 30.0f));
        LineHit_construct(&hit, (u128)place, position, 0, 1, 1);
        if (!hit.found)
            return angle + PI;
        angle += step;
        direction = asBits(transformByRows(quarter, (Vector)direction));
    }
    return PI;
}

/* The radar is taken into the hand: it has found nothing yet and points along z. */
void Radar::onSelect()
{
    PlayerBody_setHold(player, 1);
    drawsPicture = false;
    signal = SIGNAL_OFF;
    f32 zero = 0.0f;
    radar_viewDelay = zero;
    direction = (u128)makeVecHighFirst(zero, zero, 1.0f, zero);
    forgetMonkey();
}

/* Sound and light end when the radar is put away. */
void Radar::onDeselect()
{
    PlayerEffects_stopLoop(&player->effects, 0);
    EffectHandle_remove(&light);
    drawsPicture = false;
}

/* Puts the radar into the hand and turns its head to the target before it is drawn: to the side as seen from the player, and
 * 30 degrees down to 60 degrees up. Notes where the lamp is. */
void Radar::attach()
{
    GadgetModel *model = this->model;
    PlayerBody_putOnJoint(player, model, JOINT_RIGHT_HAND);
    Animator *animator = this->model->object->animator;
    f32 yaw = aim.yaw.value;
    yaw = wrapAngle(yaw - angleOfDirection((u128)player->mover.facing));
    /* -30 and 60 degrees */
    f32 pitch = between(aim.pitch.value, -0.52359867f, 1.0471973f);
    Matrix turn = rotationZ(yaw) * rotationY(pitch);
    Matrix *head = this->head;
    head->row[0] = turn.row[0];
    head->row[1] = turn.row[1];
    head->row[2] = turn.row[2];
    lampPosition = animator->toWorld((Vector)head->row[3]);
    Vector zero = subtract(vf0, vf0);
    lampDirection = animator->toWorld(subtract(zero, (Vector)turn.row[0]));
}

/* No sound and no light in states that need the right stick for something else. All the rest is done by
 * radar_createAction. */
void Radar::onUpdate()
{
    if (player->stateFlags & STATE_NO_GADGET)
        updateSignal(false, false);
}

/* Starts an effect in place of the one that runs. */
static inline void startLight(EffectHandle &light, const char *effect)
{
    EffectHandle_remove(&light);
    /* matching device: a handle that is not set to -1 before. */
    struct { s16 index, serial; } started;
    simd::Octaword name = Octaword_fromText(effect);
    effects_playAt((EffectHandle *)&started, &name, 0);
    light = *(EffectHandle *)&started;
}

/*
 * Sound and light of the radar for this frame: off (works is false), blue while it searches, red when it has found
 * something. The sound comes from 30 units ahead of the player; the nearer the target is, the faster it plays (from 1050
 * units on).
 */
void Radar::updateSignal(bool works, bool found)
{
    PlayerBody *player = this->player;
    Vector ahead = scale((Vector)direction, 30.0f);
    ahead = add((Vector)player->position(), ahead);
    u128 place = (u128)ahead;
    PlayerEffects_moveLoop(&player->effects, place, 0);
    if (found) {
        if (works && signal != SIGNAL_FOUND) {
            PlayerEffects_startLoopAt(&this->player->effects, "Mech_Saru_Radar_Hakken", place, 0);
            startLight(light, "fx_pl_com_radar_red");
            signal = SIGNAL_FOUND;
        }
        f32 far = between((distance - 50.0f) * 0.00099999993f, 0.0f, 1.0f);
        strength = lesser(strength + 0.1f, 1.0f);
        f32 speed = (1.0f - far) * 0.4f + 1.0f;
        soundSpeed = soundSpeed * 0.8f + speed * 0.2f;
        PlayerEffects_setLoopPitch(&this->player->effects, 0, soundSpeed);
    } else {
        strength = (strength - 0.1f) >? 0.0f;
        if (works && signal != SIGNAL_SEARCHING) {
            PlayerEffects_startLoopAt(&this->player->effects, "Mech_Saru_Radar_Spin", place, 0);
            startLight(light, "fx_pl_com_radar_blue");
            signal = SIGNAL_SEARCHING;
        }
    }
    if (works) {
        EffectAnchor *anchor = EffectHandle_following(&light);
        anchor->frames = -1;
        anchor->unknown_04 = 0;
        EffectHandle_following(&light)->position = (const u128 *)&lampPosition;
        EffectHandle_following(&light)->direction = (const u128 *)&lampDirection;
    } else {
        PlayerEffects_stopLoop(&this->player->effects, 0);
        EffectHandle_remove(&light);
        signal = SIGNAL_OFF;
    }
}

/* The Japanese version, half a year older, does not look at two actions of the player: there the radar works while the
 * player hides, and the picture stands still while the player lies. */
#ifdef VERSION_SCPS_15096
#define DOES(player, number) false
#else
#define DOES(player, number) ((player)->action == (number))
#endif

/* matching device: sameHalf in plain C, with the result in $15, so that its low word is read directly and the branch delay
 * slot stays open for the store before it. Used once, for the last comparison. */
static inline bool sameLast(u128 a, u128 b)
{
    u64 different = ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    register s64 wide asm("$15");
    wide = different == 0;
    register s32 result asm("$15");
    return result;
}

static inline bool isEmpty(const simd::Octaword &name) { return sameHalf(name.lo, 0) && sameHalf(name.hi, 0); }

static inline Vector unitZ()
{
    Vector v;
    /* matching device: clear x, y and w before setting z. */
    asm("vsub.xyw %0,%1,%1" : "=j"(v) : "j"(vf0));
    v = __builtin_mips5900_vmove(15, v, v);
    return __builtin_mips5900_vaddbc(4, vf0, vf0, 8, v);
}

/* A camera forgets the way it was going. A macro for the same reason as HOLD_TWEEN. */
#define CLEAR_POINT(point) \
    do { \
        HOLD_TWEEN((point).flat, withY(0, 0.0f)); \
        HOLD_TWEEN((point).height, simd_getY(0)); \
    } while (0)

/*
 * One frame with the radar in the hand: finds the best target in the direction of the right stick (20 degrees to each side),
 * points the lamp at it and, if it is a monkey, the camera, and chooses what the small picture shows.
 */
void Radar::search()
{
    static const Name16 PLAYER_CAMERA = {"player_camera"};
    /* Two monkeys that need more distance. */
    static const Name32 BIG_MONKEY = {"ape_spa_28"}, BIG_MONKEY_2 = {"ape_spa_29"};

    /* matching device: a union, whose stores keep their place among the others. For the same reason `monkey` is
     * read as a Name32 below. */
    Name32 found;
    found.name.hi = found.name.lo = 0;
    bool foundMonkey = false;
    PlayerBody *player = this->player;
    u128 position = targetPosition;
    bool foundAny = false;
    s32 picture = PICTURE_NONE;
    void *display = statusValues_get();
    /* The stick has to be pushed at least half of its way. */
    bool works = false;
    if (PlayerBody_hasInput(player, INPUT_AIM) && PlayerBody_getRightLength(player) >= 0.5f)
        works = true;
    if (!works || (player->stateFlags & STATE_NO_GADGET) || DOES(player, ACTION_HIDE) || player->swimming) {
        direction = (u128)player->mover.facing;
        updateSignal(false, false);
    } else {
        PlayerBody_closeGadgetSelect(this->player);
        direction = PlayerBody_getRightDirection(player);
        if (!PlayerBody_hasInput(player, INPUT_MOVE))
            player->unknown_914 = 0.3f;

        RadarTarget *best = 0;
        s32 lostNet = -1;       /* 1: the lost net was found, 0: the lost club */
        const simd::Octaword *stage = stage_getAreaName();
        bool training = sameName(*stage, Octaword_fromText("tg_rad"));
        /* The lowest score wins. It counts how much higher or lower the target is, how far away and how far beside the
         * direction of the stick. A monkey that can be caught gets a quarter of it, a hidden one three quarters. */
        f32 bestScore = 99999.0f;
        for (s32 i = 0; i < transmitters_count; ++i) {
            RadarTarget *target = transmitters_get(i);
            u128 place = target->position;
            Vector eye = (Vector)player->position();
            /* matching device: retain the full displacement in vf1 for the distance. */
            register Vector way asm("vf1") = __builtin_mips5900_vsub(15, (Vector)place, eye, eye);
            u128 wayCopy = (u128)way;
            Vector flat = normalize((Vector)withY(wayCopy, 0.0f));
            f32 highest = 9999.0f, lowest = -9999.0f;
            if (training) {
                highest = 40.0f;
                lowest = -40.0f;
            }
            /* matching device: spill the direction to the stack across the call of the cosine. */
            asm("" : "+j"(flat));
            f32 up = getX((Vector)m2c_ee_prot3w(wayCopy));
            if (lowest <= up && up <= highest) {
                Vector squared = __builtin_mips5900_vmul(15, way, way, way);
                f32 steep = absolute(up) / absolute(highest - lowest);
                /* matching device: the limit is set straight after the division. */
                asm("min.s %0,%0,%1" : "+f"(steep) : "f"(1.0f));
                squared = __builtin_mips5900_vaddbc(11, squared, squared, 2, squared);
                squared = __builtin_mips5900_vaddbc(15, squared, squared, 4, squared);
                f32 far = __builtin_sqrtf(getX(squared));
                if (training && far > 500.0f)
                    continue;
                f32 distance = far * 0.00033333333f;
                f32 limit = fastCos(20.0f * DEGREE);
                f32 cosine = getX(dotVec(flat, (Vector)direction));
                if (limit <= cosine) {
                    f32 beside = (1.0f - cosine) / (1.0f - limit);
                    f32 score = (steep * 3.0f + distance) + beside * 0.25f;
                    f32 weight = 0.25f;
                    if (target->kind != TARGET_MONKEY) {
                        f32 other = target->kind == TARGET_HIDDEN_MONKEY ? 0.75f : 1.0f;
                        weight = other;
                    }
                    score *= weight;
                    if (score < bestScore) {
                        bestScore = score;
                        best = target;
                        position = place;
                    }
                }
            }
        }
        /* A TARGET_BANANA, or a TARGET_AREA in the training stage, can be the best one too: then nothing is found, even with
         * a monkey behind it. */
        if (best) {
            if (best->kind == TARGET_MONKEY) {
                /* The picture moves only while the player stands or lies still. The two branches are the same in all other
                 * things. */
                if (player->action != ACTION_STAND && !DOES(player, ACTION_LIE)) {
                    foundAny = true;
                    foundMonkey = true;
                    picture = PICTURE_STILL;
                    found.name = best->name;
                } else {
                    foundAny = true;
                    foundMonkey = true;
                    picture = PICTURE_LIVE;
                    found.name = best->name;
                }
            } else if (best->kind == TARGET_HIDDEN_MONKEY) {
                foundMonkey = false;
                foundAny = true;
                picture = PICTURE_HIDDEN_MONKEY;
            } else if (best->kind == TARGET_AREA && !training) {
                foundMonkey = false;
                foundAny = true;
                picture = PICTURE_AREA;
            } else if (best->kind == TARGET_LOST_GADGET) {
                simd::Octaword club = lostGadget_getPositionKey(LOST_CLUB);
                foundAny = true;
                foundMonkey = false;
                picture = PICTURE_NONE;
                lostNet = otherName(best->name, club);
            }
        }
        if (!isEmpty(found.name)) {
            transmitters_watch(&found.name);
            WatchedTarget *subject = transmitters_getWatched();
            camera->subject = subject;
            bool equal = sameHalf(((const Name32 &)monkey).name.lo, found.name.lo)
                && sameHalf(((const Name32 &)monkey).name.hi, found.name.hi);
            bool changed = !equal;
            /* Another monkey than in the last frame: the camera jumps to it. */
            if (changed) {
                position = targetPosition = subject->getPosition();
                CameraControl *control = camera->getControl(PLAYER_CAMERA.name);
                if (control) {
                    CameraSettings settings = control->getCamera()->settings;
#ifdef VERSION_SCPS_15096
                    settings.yaw = radar_findFreeSide(subject);
                    settings.distance = 30.0f;
                    settings.distanceRate = settings.heightRate2 = settings.heightRate = settings.height =
                        settings.lookRate2 = settings.lookRate = settings.lookHeight = 0.0f;
#else
                    f32 yaw = radar_findFreeSide(subject);
                    f32 distance = 30.0f, lookHeight = 0.0f, height = 0.0f;
                    if (best
                        && (sameName(best->name, Name32(BIG_MONKEY).name)
                            || sameName(best->name, Name32(BIG_MONKEY_2).name))) {
                        distance = 300.0f;
                        lookHeight = 150.0f;
                        height = -300.0f;
                    }
                    settings.lookHeight = lookHeight;
                    settings.height = height;
                    settings.distance = distance;
                    settings.yaw = yaw;
                    settings.distanceRate = settings.heightRate2 = settings.heightRate = settings.lookRate2 =
                        settings.lookRate = 0.0f;
#endif
                    FollowCamera *follower = control->getCamera();
                    CLEAR_POINT(follower->unknown_120);
                    CLEAR_POINT(follower->unknown_060);
                    follower->normalSettings = settings;
                    follower->settings = follower->normalSettings;
                    /* Without effect, because the settings have been copied already. */
                    settings.flags &= ~CAMERA_FLAG_40;
                    control->virtual_14(0);
                    control->virtual_04(0.0f);
                    control->virtual_08(0.0f);
                }
            }
        }
        if (strength > 0.0f) {
            f32 flash = strength * 0.7f + 0.3f;
            void *flashing = statusValues_get();
            s32 mark = lostNet == 0 ? 3 : lostNet == 1 ? 4 : foundMonkey ? 1 : 2;
            StatusValues_setRadar(flashing, mark, flash, flash);
        }
        updateSignal(true, foundAny);
    }

    /* The comparison follows the copy, so nothing has ever changed here. Probably a mistake of the original: a still picture
     * can go on showing the monkey from before. */
    (simd::Octaword &)monkey = found.name;
    bool equal = sameLast(monkey.lo, found.name.lo) && sameLast(monkey.hi, found.name.hi);
    bool changed = !equal;
    if (changed)
        pictureFrames = 0;
    Heading_turnTo(&aim.direction, direction, 1500.0f * DEGREE);
    Vector way = subtract((Vector)position, lampPosition);
    Vector wayCopy = __builtin_mips5900_vmove(15, way, way);
    Vector to = foundAny ? normalize(way) : unitZ();
    distance = __builtin_sqrtf(getX(dotVec(wayCopy, wayCopy)));
    Heading_tiltTo(&aim, to, 200.0f * DEGREE);
    AngleTween_update(&aim.yaw);
    AngleTween_update(&aim.pitch);
    AngleTween_update(&aim.roll);
    AngleTween_update(&aim.turns.yaw);
    AngleTween_update(&aim.turns.pitch);
    AngleTween_update(&aim.turns.roll);
    Heading_update(&aim);

    /* The picture of the camera is shown after it has been drawn for two frames. */
    bool shown = false;
    if (ModelHolder_isShown(this)) {
        if (picture == PICTURE_LIVE) {
            if (!drawsPicture || pictureFrames < 2) {
                drawsPicture = true;
                ++pictureFrames;
                StatusValues_setRadarPicture(display, PICTURE_NONE);
            } else {
                StatusValues_setRadarPicture(display, PICTURE_LIVE);
            }
            shown = true;
        } else if (picture == PICTURE_STILL) {
            s32 frames = pictureFrames;
            if (frames < 2) {
                pictureFrames = ++frames;
                drawsPicture = true;
                StatusValues_setRadarPicture(display, PICTURE_NONE);
            } else {
                drawsPicture = false;
                StatusValues_setRadarPicture(display, PICTURE_STILL);
            }
            shown = true;
        }
    }
    if (!shown) {
        StatusValues_setRadarPicture(display, picture);
        drawsPicture = false;
        pictureFrames = 0;
    }
    CameraControl *control = camera->getControl(PLAYER_CAMERA.name);
    control->mode = isEmpty(found.name) ? CAMERA_RESTS : CAMERA_FOLLOWS;
}

/* Is the picture of the monkey drawn in this frame? */
u8 RadarScreen::isOn()
{
    return radar->drawsPicture;
}

/* Where the picture is taken from. */
u128 RadarScreen::getEye()
{
    return withW(radar->camera->eye, 1.0f);
}

/* The view of the picture: that of the radar's camera. */
s32 RadarScreen::setCamera(SceneCamera *view)
{
    Camera *camera = radar->camera;
    SceneCamera_setSize(view, 128, 128);
    Vector lookAt = add((Vector)withW(camera->lookAt, 1.0f), (Vector)withW(camera->lookAtShake, 0.0f));
    Vector eye = add((Vector)withW(camera->eye, 1.0f), (Vector)withW(camera->eyeShake, 0.0f));
    u128 to = (u128)lookAt, from = (u128)eye;
    SceneCamera_lookAt(view, from, to, camera->up, 0.0f);
    SceneCamera_setAngle(view, camera->fieldOfView);
    SceneCamera_update(view);
    return 1;
}

/* Where the picture goes to: a texture that the display of the radar shows. */
s32 RadarScreen::getPicture(ViewPicture *picture)
{
    picture->width = 128;
    picture->height = 128;
    picture->texture = radar->texture;
    return 1;
}

/* The player's clothes make their radar. */
Radar *Radar_create(PlayerBody *player)
{
    return new Radar(player);
}

/* What the player does while the radar is in the hand, every frame: lets it search, and returns the view through its camera
 * when L2 asks for it, else 0. While that view is open the radar does not search. */
PlayerState *radar_createAction(const PlayerState *state)
{
    static const Name16 MONKEY_CAMERA = {"MonkeyCamera"};
    PlayerBody *player = state->body;
    Radar *radar = theRadar;
    if (radar_viewDelay > 0.0f)
        radar_viewDelay = greater(0.0f, radar_viewDelay - game_pictureTime);
    if (EQ128(state->inner->name, MONKEY_CAMERA.name)) {
        void *display = statusValues_get();
        radar->drawsPicture = false;
        StatusValues_setRadarPicture(display, PICTURE_NONE);
        return 0;
    }
    radar->search();
    if (radar_wantsView(player))
        return new MonkeyCamera(MONKEY_CAMERA.name, player);
    return 0;
}

/* L2 was pressed and there is a monkey to look at. Without one the buzzer sounds. */
s32 radar_wantsView(PlayerBody *player)
{
    if (PlayerBody_hasInput(player, INPUT_L2) && radar_viewDelay == 0.0f) {
        if (theRadar->hasMonkey())
            return 1;
        FirstPersonHelp_show(FirstPersonHelp_get(0), 1);
    }
    return 0;
}
