/*
 * The scene after a stage, in which Aki reports how many monkeys are caught or how good the time was. stage_clear.h has the
 * order of the steps and what the objects are.
 *
 * ClearTimePanel_draw is in the folder stage_clear, as it needs one more option of the compiler.
 */
#include "game/menus/stage_clear_camera.h"

/* The monkeys of a stage; the list belongs to it. */
struct StageMonkey {
    s32 number;                     /* place in the flags of the player */
    s32 unknown_04;
};

struct StageMonkeyList {
    StageMonkey *monkeys;
    s32 count;

    StageMonkeyList(const simd::Octaword &stage) { StageMonkeyList_construct(this, &stage); }
    ~StageMonkeyList() { delete[] monkeys; }
};

/* matching device: constructors, for the order in which `new` does its work. */
struct NewClearArchive {
    u8 pad[0x40];
    NewClearArchive(const char *path) { PackDirectory_construct(this, path); }
};

struct NewClearBackground {
    u8 pad[0x80];
    NewClearBackground(ClearName stage) { StageClearBackground_construct((StageClearBackground *)this, stage); }
};

simd::Octaword getNamedValue(void *, const simd::Octaword &name) throw() __asm__("Variables_getText");

extern "C" {

/* The angle, seen from above, from one place to another, for a model that shall look there. Radians. */
f32 stageClear_angleBetween(f32 x1, f32 z1, f32 x2, f32 z2)
{
    return atan2f(x1 - x2, z1 - z2);
}

/* ---- Helpers of the steps --------------------------------------------------------------------------------------------- */

/* matching device: always_inline, as the compiler would make functions of these. */
static inline __attribute__((always_inline)) void loadLayout(UiLayout *&slot, const char *name, bool usesFunction, bool isInFront,
                                                             LayoutLoader **loaderSlot)
{
    UiLayout *layout = newLayout();
    slot = layout;
    LayoutLoader *loader;
    if (usesFunction) {
        loader = getLayoutFinder();
    } else {
        if (!*loaderSlot)
            *loaderSlot = (LayoutLoader *)::operator new(sizeof(LayoutLoader));
        loader = *loaderSlot;
    }
    Layout_setFile(layout, LayoutFinder_find(loader, name, "/etc/stageclear", "ui_stageclear"));
    Layout_createSprites(layout, CLEAR_LAYER);
    Layout_clearFlags(slot, SPRITE_SHOWN);
    Layout_setTextureMode(slot, 5);
    if (isInFront)
        Layout_setPriority(slot, 2);
    Layout_visitPictures(slot);
}

static inline __attribute__((always_inline)) ClearAnimation *loadAnimation(LayoutLoader **loaderSlot, const char *name,
                                                                           bool isInFront = false)
{
    ClearAnimation *animation = new ClearAnimation;
    loadLayout(animation->layout, name, false, isInFront, loaderSlot);
    animation->end = animation->layout->data->length - 1.0f;
    animation->time = 0.0f;
    return animation;
}

static inline __attribute__((always_inline)) ClearMonkeyPicture *loadMonkeyPicture(LayoutLoader **loaderSlot)
{
    ClearMonkeyPicture *animation = new ClearMonkeyPicture;
    loadLayout(animation->layout, "ui_clear_saru", false, false, loaderSlot);
    animation->end = animation->layout->data->length - 1.0f;
    animation->time = 0.0f;
    animation->picture = 0;
    return animation;
}

/* Puts the camera at `eye`. SceneCamera_lookAt takes (0, -1, 0) as the direction for "up", although y grows upwards in the world. */
#define SET_CAMERA(camera, handle, eye, target)                                                                     \
    do {                                                                                                            \
        /* matching device: the direction (0, -1, 0) is formed from the constant register of the vector unit. */    \
        register simd::Floats zero asm("vf0");                                                                      \
        register simd::Floats down asm("vf1");                                                                      \
        simd::Floats up;                                                                                            \
        down = __builtin_mips5900_vsub(13, zero, zero, down);                                                       \
        up = __builtin_mips5900_vsub(15, zero, zero, up);                                                           \
        down = __builtin_mips5900_vaddbc(2, zero, zero, 8, down);                                                   \
        up = __builtin_mips5900_vsub(15, up, down, up);                                                             \
        SceneCamera_lookAt(handle, (eye).quad, (target).quad, (u128)up, 0.0f);                                           \
        SceneCamera_setAngle(camera, 60.0f);                                                                               \
    } while (0)

/* Aki begins a motion. */
static inline void beginMotion(ClearModel *&aki, simd::Octaword &name, const simd::Octaword &motion)
{
    __builtin_memcpy(&name, &motion, sizeof(name));
    ClearModel *model = aki;
    if (Puppet_setMotion(model, &name, 0, 0, 0.0f))
        Puppet_applyMotions(model);
    stageClear_motionLength = Puppet_getMotionLength(model, 0, 0);
}

static inline void endVoice()
{
    SoundStream_stop(stageClear_voice, 1);
    SoundStream_close(stageClear_voice);
}

/* The comment on the time, and one frame further. */
static inline void showComment()
{
    drawComment(stageClear_comment);
    if (stageClear_comment->end <= stageClear_comment->time)
        stageClear_comment->time = stageClear_comment->end;
    else
        stageClear_comment->time += 1.0f;
}

/* ---- Steps ----------------------------------------------------------------------------------------------------------- */

/* The last step: only the last picture of the stage is still drawn. After six frames it deletes all pictures and ends the scene. */
void stageClear_closePictures()
{
    UiStep *step = &stageClear_step;
    if (!step->isStarted) {
        screenFade_fromLast(0.1f);
        step->isStarted = true;
        stageClear_closingFrames = 0;
    }
    stageClear_lastPicture->back->flags |= SPRITE_SHOWN;
    stageClear_lastPicture->front->flags |= SPRITE_SHOWN;
    ShrinkingPicture_update(stageClear_lastPicture);
    if (stageClear_closingFrames++ < 6)
        return;

    stageClear_isDone = true;
    deleteAnimation(stageClear_title);
    deleteAnimation(stageClear_monkeyPicture);
    if (stageClear_caughtPanel) {
        CaughtPanel *panel = stageClear_caughtPanel;
        freeLayout(panel->layout);
        freeLayout(panel->mark);
        _ZdlPv(panel);
    }
    deleteAnimation(stageClear_noise);
    deleteAnimation(stageClear_liveSign);
    if (stageClear_lastPicture)
        _ZdlPv(stageClear_lastPicture);
    deleteAnimation(stageClear_timeTitle);
    deleteAnimation(stageClear_prize);
    deleteAnimation(stageClear_timePanel);
    deleteAnimation(stageClear_comment);
}

/* The end of the time attack: the pictures go on moving while the music fades within a second. */
void stageClear_fadeTimeMusic()
{
    if (!stageClear_step.isStarted) {
        stageClear_step.isStarted = true;
        stageClear_timeFadeFrames = 0;
    }
    stageClear_background->sprite->flags |= SPRITE_ONCE;
    draw(stageClear_timeTitle);
    loop(stageClear_timeTitle);
    ClearTimePanel_draw(stageClear_timePanel);
    loop(stageClear_timePanel);
    Layout_setFlags(stageClear_prize->layout, SPRITE_ONCE);
    drawComment(stageClear_comment);
    playOnce(stageClear_comment);
    draw(stageClear_liveSign);
    loop(stageClear_liveSign);
    ShrinkingPicture *picture = stageClear_lastPicture;
    picture->back->flags |= SPRITE_SHOWN;
    picture->front->flags |= SPRITE_SHOWN;
    ShrinkingPicture_update(picture);
    if (stageClear_timeFadeFrames++ >= 60)
        StepRunner_change(&stageClear_step, stageClear_closePictures);
    else
        bgm_setVolume(stageClear_music, maximum(0.0f, 1.0f - stageClear_timeFadeFrames * (1.0f / 59.0f)));
}

/*
 * The report after a time attack. Aki comes, and the camera comes down to her. In frames:
 *     0  her motion, by the medal          80  she speaks
 *    48  the title                         96  the digits begin to run
 *   144  the medal, or without one the comment
 *   192  with a medal: the comment, but only for a new record
 *   432  the end
 */
void stageClear_showTime()
{
    using namespace clear_time;
    simd::Octaword model, name;
    /* two places of the camera that nothing uses */
    if (!stageClear_unusedTargetMade) {
        stageClear_unusedTarget = packPlace(-6.717f, 20.703f, -62.938f, 0);
        stageClear_unusedTargetMade = 1;
    }
    if (!stageClear_unusedEyeMade) {
        stageClear_unusedEye = packPlace(-7.516f, 21, -52.97f, 0);
        stageClear_unusedEyeMade = 1;
    }
    if (!stageClear_timeTargetMade)
        stageClear_timeTargetMade = 1;
    if (!stageClear_timeEyeMade)
        stageClear_timeEyeMade = 1;
    if (!stageClear_step.isStarted) {
        ClearModel *aki = new ClearModel;
        Words place = packPlace(-11.5f, 0, -70, 1);
        Words direction = (Words)axisX();
        model = NAME("npc_aki");
        Octaword_fromText(&name, "");
        Puppet_construct(aki, 0, place, direction, model, name);
        stageClear_timeAki = aki;
        Puppet_setDirection(aki, packPlace(0, 0, 1, 0));
        stageClear_timeAki->unknown_AC = false;
        stageClear_timeAki->unknown_F0 = true;
        stageClear_timeRise = 1.0f;
        stageClear_timeFrames = 0;
        screenFade_fromLast(0.2f);
        stageClear_step.isStarted = true;
    }

    if (stageClear_timeFrames == 0) {
        if (stageClear_medal == MEDAL_GOLD) {
            beginMotion(stageClear_timeAki, name, NAME("npc_aki_cdemo_result04"));
            stageClear_voice = SoundStream_open("result_04");
        } else if (stageClear_medal == MEDAL_SILVER) {
            beginMotion(stageClear_timeAki, name, NAME("npc_aki_cdemo_result01"));
            stageClear_voice = SoundStream_open("result_01");
        } else if (stageClear_medal == MEDAL_BRONZE) {
            beginMotion(stageClear_timeAki, name, NAME("npc_aki_cdemo_result03"));
            stageClear_voice = SoundStream_open("result_03");
        } else {
            beginMotion(stageClear_timeAki, name, NAME("npc_aki_cdemo_result08"));
            stageClear_voice = SoundStream_open("result_08");
        }
        SoundStream_setVolume(stageClear_voice, (s32)(SoundConfig_scaleDemoStreamC(D_006981A8, 1.0f) * 100.0f));
        stageClear_timeAki->unknown_F0 = false;
    }
    if (stageClear_timeFrames == 80)
        SoundStream_play(stageClear_voice);

    stageClear_timeEye = stageClear_cameraEye;
    setLane(stageClear_timeEye[1], stageClear_cameraEye[1] + stageClear_timeRise * 2.0f);
    stageClear_timeTarget = stageClear_cameraTarget;
    s32 camera = D_0064943C;
    FORM_CAMERA_UP(up);
    SceneCamera_lookAt(camera, stageClear_timeEye.quad, stageClear_timeTarget.quad, (u128)up, 0.0f);
    SceneCamera_setAngle(camera, 60.0f);
    f32 rise = stageClear_timeRise * 0.98f;
    /* matching device: zero is the first operand of the maximum. */
    asm("max.s %0,%1,%0" : "+f"(rise) : "f"(0.0f));
    stageClear_timeRise = rise;

    ClearMatrix matrix;
    Matrix_construct(&matrix);
    /* She turns to the camera, about the y axis. w of the angles is never set, nor used. */
    ClearPlace angles, place;
    place = stageClear_timeAki->position;
    ClearLane x = angles[0];
    ClearLane z = angles[2];
    z = 0.0f;
    x = simd_Vector_get(z.place->quad, z.index);
    angles[1] = stageClear_angleBetween(stageClear_timeEye[0], stageClear_timeEye[2], place[0], place[2]);
    Puppet_preDraw(stageClear_timeAki);

    (ClearMatrixRows &)matrix = matrixOfPlace((Words)place.quad);
    matrix = matrix * turn(quaternionOfAngles((Words)angles.quad));
    Puppet_setMatrix(stageClear_timeAki, &matrix);
    Puppet_draw(stageClear_timeAki);
    Puppet_update(stageClear_timeAki);
    npcFace_setForMotion(0, stageClear_timeAki, 3);

    draw(stageClear_liveSign);
    loop(stageClear_liveSign);
    if (stageClear_timeFrames >= 48) {
        draw(stageClear_timeTitle);
        loop(stageClear_timeTitle);
    }
    if (stageClear_timeFrames >= 96) {
        ClearTimePanel_draw(stageClear_timePanel);
        loop(stageClear_timePanel);
    }
    if (stageClear_timeFrames >= 144) {
        if (stageClear_medal < MEDAL_NONE)
            Layout_setFlags(stageClear_prize->layout, SPRITE_ONCE);
        else
            showComment();
    }
    if (stageClear_timeFrames >= 192 && stageClear_medal < MEDAL_NONE)
        showComment();
    if (stageClear_timeFrames >= 432) {
        endVoice();
        StepRunner_change(&stageClear_step, stageClear_fadeTimeMusic);
    }
    ++stageClear_timeFrames;
}

/* After a time attack: loads the title, the medal, the digits, the comment and the sign "live", and sets the camera. */
void stageClear_loadTime()
{
    if (!stageClear_step.isStarted) {
        stageClear_timeTitle = loadAnimation(&boss_cutinLoader, "ui_clear_tatck_title");

        ClearPrize *prize = new ClearPrize;
        s32 medal = stageClear_time.medal;
        loadLayout(prize->layout, "ui_clear_tatck_prize", true, false, &boss_cutinLoader);
        if (medal < MEDAL_NONE)
            Layout_setFrame(prize->layout, (f32)medal);
        stageClear_prize = prize;

        ClearTimePanel *panel = (ClearTimePanel *)::operator new(sizeof(ClearTimePanel));
        ClearTimePanel_construct(panel);
        stageClear_timePanel = panel;
        ClearCommentPanel *comment = (ClearCommentPanel *)::operator new(sizeof(ClearCommentPanel));
        ClearCommentPanel_construct(comment, stageClear_time.medal);
        stageClear_comment = comment;

        stageClear_liveSign = loadAnimation(&boss_cutinLoader, "ui_clear_live");
        D_0073B740 = 0;
        stageClear_step.isStarted = true;
    }
    if (!stageClear_loadTargetMade)
        stageClear_loadTargetMade = 1;
    if (!stageClear_loadEyeMade)
        stageClear_loadEyeMade = 1;
    stageClear_loadEye = stageClear_cameraEye;
    stageClear_loadTarget = stageClear_cameraTarget;
    stageClear_loadEye[1] = stageClear_cameraEye[1] + 2.0f;
    s32 camera = D_0064943C;
    SET_CAMERA(camera, camera, stageClear_loadEye, stageClear_loadTarget);

    StepRunner_change(&stageClear_step, stageClear_showTime);
}

/* The end of the report about the monkeys: the music fades within a second, then Aki goes. */
void stageClear_fadeMusic()
{
    UiStep *step = &stageClear_step;
    if (!step->isStarted) {
        stageClear_fadeFrames = 0;
        step->isStarted = true;
    }
    ShrinkingPicture *picture = stageClear_lastPicture;
    picture->back->flags |= SPRITE_SHOWN;
    picture->front->flags |= SPRITE_SHOWN;
    ShrinkingPicture_update(picture);
    if (stageClear_fadeFrames++ >= 60) {
        ClearModel *aki = stageClear_aki;
        if (aki) {
            Puppet_destruct(aki);
            _ZdlPv(aki);
        }
        StepRunner_change(step, stageClear_closePictures);
    } else {
        /* matching device: keep the lower bound in the register of the first argument. */
        register f32 zero asm("$f12") = 0;
        bgm_setVolume(stageClear_music, zero >? (1.0f - stageClear_fadeFrames * (1.0f / 59.0f)));
    }
}

static inline void endReport()
{
    endVoice();
    StepRunner_change(&stageClear_step, stageClear_fadeMusic);
}

/*
 * The report in the story. Aki comes, and the camera comes down to her. In frames:
 *     0  her motion, by the occasion; for some she has two       80  she speaks
 *    46  the title, the picture of who was caught, and in the second round the mark for a complete stage
 *    96  the number of the monkeys, with a sound
 *   360  the end, or earlier with START
 */
void stageClear_showMonkeys()
{
    using namespace clear_monkeys;
    simd::Octaword first, second;
    if (!stageClear_monkeysTargetMade)
        stageClear_monkeysTargetMade = 1;
    if (!stageClear_monkeysEyeMade)
        stageClear_monkeysEyeMade = 1;
    if (!stageClear_prologueAkiPlaceMade) {
        stageClear_prologueAkiPlace = packPlace(-47, 0, 22.629f, 1);
        stageClear_prologueAkiPlaceMade = 1;
    }
    if (!stageClear_akiPlaceMade) {
        stageClear_akiPlace = packPlace(-10, 0, -70, 1);
        stageClear_akiPlaceMade = 1;
    }
    if (!stageClear_step.isStarted) {
        if (stageClear_occasion == CLEAR_PROLOGUE) {
            ClearModel *aki = new ClearModel;
            Words direction = (Words)axisX();
            first = NAME("npc_aki");
            Octaword_fromText(&second, "");
            Puppet_construct(aki, 0, stageClear_prologueAkiPlace, direction, first, second);
            stageClear_aki = aki;
        } else {
            ClearModel *aki = new ClearModel;
            Words direction = (Words)axisX();
            second = NAME("npc_aki");
            Octaword_fromText(&first, "");
            Puppet_construct(aki, 0, stageClear_akiPlace, direction, second, first);
            stageClear_aki = aki;
        }
        Puppet_setDirection(stageClear_aki, packPlace(0, 0, 1, 0));
        stageClear_aki->unknown_AC = false;
        stageClear_monkeysRise = 1.0f;
        stageClear_monkeysFrames = 0;
        stageClear_numberSoundWaits = true;
        if (stageClear_occasion >= CLEAR_SECOND_ROUND && stageClear_occasion <= CLEAR_AGAIN)
            screenFade_fromLast(0.2f);
        stageClear_step.isStarted = true;
    }

    if (stageClear_monkeysFrames == 0) {
        if (stageClear_boss) {
            beginMotion(stageClear_aki, second, NAME("npc_aki_cdemo_result04"));
            stageClear_voice = SoundStream_open("result_04");
        } else if (stageClear_occasion == CLEAR_SECOND_ROUND) {
            if (!Random_int(gameRandom, 0, 2)) {
                beginMotion(stageClear_aki, second, NAME("npc_aki_cdemo_result04"));
                stageClear_voice = SoundStream_open("result_04");
            } else {
                beginMotion(stageClear_aki, second, NAME("npc_aki_cdemo_result03"));
                stageClear_voice = SoundStream_open("result_03");
            }
        } else if (stageClear_occasion == CLEAR_COMPLETE) {
            beginMotion(stageClear_aki, second, NAME("npc_aki_cdemo_result05"));
            stageClear_voice = SoundStream_open("result_05");
        } else if (!Random_int(gameRandom, 0, 2)) {
            beginMotion(stageClear_aki, second, NAME("npc_aki_cdemo_result02"));
            stageClear_voice = SoundStream_open("result_02");
        } else {
            beginMotion(stageClear_aki, second, NAME("npc_aki_cdemo_result07"));
            stageClear_voice = SoundStream_open("result_07");
        }
        SoundStream_setVolume(stageClear_voice, (s32)(SoundConfig_scaleDemoStreamC(D_006981A8, 1.0f) * 100.0f));
        stageClear_aki->unknown_F0 = false;
    }
    if (stageClear_monkeysFrames == 80)
        SoundStream_play(stageClear_voice);

    if (stageClear_occasion == CLEAR_PROLOGUE) {
        stageClear_monkeysEye = stageClear_prologueEye;
        stageClear_monkeysTarget = stageClear_prologueTarget;
        stageClear_monkeysEye[1] = stageClear_prologueEye[1] + stageClear_monkeysRise * 2.0f;
    } else {
        stageClear_monkeysEye = stageClear_cameraEye;
        stageClear_monkeysTarget = stageClear_cameraTarget;
        stageClear_monkeysEye[1] = stageClear_cameraEye[1] + stageClear_monkeysRise * 2.0f;
    }
    s32 camera = D_0064943C;
    FORM_CAMERA_UP(up);
    SceneCamera_lookAt(camera, stageClear_monkeysEye.quad, stageClear_monkeysTarget.quad, (u128)up, 0.0f);
    SceneCamera_setAngle(camera, 60.0f);
    f32 rise = stageClear_monkeysRise * 0.98f;
    /* matching device: zero is the first operand of the maximum. */
    asm("max.s %0,%1,%0" : "+f"(rise) : "f"(0.0f));
    stageClear_monkeysRise = rise;

    ClearMatrix matrix;
    Matrix_construct(&matrix);
    /* She turns to the camera, about the y axis. w of the angles is never set, nor used. */
    ClearPlace angles, place;
    place = stageClear_aki->position;
    ClearLane x = angles[0];
    ClearLane z = angles[2];
    z = 0.0f;
    x = simd_Vector_get(z.place->quad, z.index);
    angles[1] = stageClear_angleBetween(stageClear_monkeysEye[0], stageClear_monkeysEye[2], place[0], place[2]);
    Puppet_preDraw(stageClear_aki);

    (ClearMatrixRows &)matrix = matrixOfPlace((Words)place.quad);
    matrix = matrix * turn(quaternionOfAngles((Words)angles.quad));
    Puppet_setMatrix(stageClear_aki, &matrix);
    Puppet_draw(stageClear_aki);
    Puppet_update(stageClear_aki);
    npcFace_setForMotion(0, stageClear_aki, 3);

    draw(stageClear_liveSign);
    loop(stageClear_liveSign);
    if (stageClear_monkeysFrames >= 46) {
        draw(stageClear_title);
        if (stageClear_title->end <= stageClear_title->time)
            stageClear_title->time = stageClear_title->end;
        else
            stageClear_title->time += 1.0f;
        ClearMonkeyPicture *picture = stageClear_monkeyPicture;
        draw(picture);
        Layout_setTextureFrame(picture->layout, picture->picture);
        loop(stageClear_monkeyPicture);
        CaughtPanel *panel = stageClear_caughtPanel;
        if (panel->showsMark) {
            Layout_setFlags(panel->mark, SPRITE_ONCE);
            Layout_setFrame(panel->mark, panel->markTime);
            Layout_setTextureFrame(panel->mark, 1.0f);
        }
        if (stageClear_caughtPanel->markEnd <= stageClear_caughtPanel->markTime)
            stageClear_caughtPanel->markTime = 0.0f;
        else
            stageClear_caughtPanel->markTime += 1.0f;
    }
    if (stageClear_monkeysFrames >= 96) {
        if (stageClear_numberSoundWaits) {
            __builtin_memcpy(&second, &NAME("COM2_SYS_StageClear_Peace"), sizeof(second));
            sound_play(&second);
            stageClear_numberSoundWaits = false;
        }
        CaughtPanel_drawNumber(stageClear_caughtPanel);
        if (stageClear_caughtPanel->end <= stageClear_caughtPanel->time)
            stageClear_caughtPanel->time = stageClear_caughtPanel->end;
        else
            stageClear_caughtPanel->time += 1.0f;
    }
    if (stageClear_monkeysFrames >= 360)
        endReport();
    if (D_006496FC & 2) {
        __builtin_memcpy(&second, &NAME("SysButton1"), sizeof(second));
        sound_play(&second);
        endReport();
    }
    ++stageClear_monkeysFrames;
}

/* Three seconds in which only the sign "live" is there; after two of them the picture is noise. Then comes the report. */
void stageClear_showNoise()
{
    ClearPlace eye, target;
    if (!stageClear_noiseSoundMade) {
        stageClear_noiseSoundMade = 1;
        stageClear_noiseSound = 0;
    }
    if (!stageClear_step.isStarted) {
        stageClear_noiseFrames = 0;
        stageClear_noiseSoundPlays = false;
        screenFade_fromLast(0.2f);
        stageClear_step.isStarted = true;
    }
    s32 camera = D_0064943C;
    if (stageClear_occasion == CLEAR_PROLOGUE) {
        eye = stageClear_prologueEye;
        target = stageClear_prologueTarget;
        eye[1] = stageClear_prologueEye[1] + 2.0f;
    } else {
        eye = stageClear_cameraEye;
        target = stageClear_cameraTarget;
        eye[1] = stageClear_cameraEye[1] + 2.0f;
    }
    SET_CAMERA(camera, camera, eye, target);

    stageClear_background->sprite->flags |= SPRITE_ONCE;
    draw(stageClear_liveSign);
    loop(stageClear_liveSign);

    if (stageClear_noiseFrames >= 120) {
        if (!stageClear_noiseSoundPlays) {
            simd::Octaword name = NAME("COM3_Tvnoise");
            stageClear_noiseSound = sound_play(&name);
            stageClear_noiseSoundPlays = true;
        }
        draw(stageClear_noise);
        loop(stageClear_noise);
    }
    if (stageClear_noiseFrames >= 180) {
        sound_stop(stageClear_noiseSound, 1);
        StepRunner_change(&stageClear_step, stageClear_showMonkeys);
    }
    ++stageClear_noiseFrames;
}

/* In the story: loads the sign "live", the title, the picture and the number, and sets the camera. The report on the
 * stage that the story has reached begins with the noise; after "zero", in the second round and on a return it begins at once. */
void stageClear_loadMonkeys()
{
    ClearPlace eye, target;
    if (!stageClear_step.isStarted) {
        /* matching device: the address of the loader is taken once more for the third layout. */
        LayoutLoader **loaderSlot = &boss_cutinLoader;
        stageClear_liveSign = loadAnimation(&boss_cutinLoader, "ui_clear_live");
        stageClear_title = loadAnimation(&boss_cutinLoader, "ui_clear_title", true);
        stageClear_monkeyPicture = loadMonkeyPicture(loaderSlot);

        CaughtPanel *panel = (CaughtPanel *)::operator new(sizeof(CaughtPanel));
        CaughtPanel_construct(panel);
        stageClear_caughtPanel = panel;
        stageClear_monkeyPicture->picture = stageClear_boss;
        if (stageClear_occasion == CLEAR_SECOND_ROUND)
            panel->showsMark = true;
        else
            panel->showsMark = false;
        stageClear_step.isStarted = true;
    }
    s32 camera = D_0064943C;
    ClearPlace *eyePointer = &eye;
    if (stageClear_occasion == CLEAR_PROLOGUE) {
        eye = stageClear_prologueEye;
        target = stageClear_prologueTarget;
        (*eyePointer)[1] = stageClear_prologueEye[1] + 2.0f;
    } else {
        eye = stageClear_cameraEye;
        target = stageClear_cameraTarget;
        (*eyePointer)[1] = stageClear_cameraEye[1] + 2.0f;
    }
    /* matching device: the camera goes to its register after the target. */
    register s32 handle asm("a0") = camera;
    asm("" : "+r"(handle));
    SET_CAMERA(camera, handle, eye, target);

    if (stageClear_occasion >= CLEAR_SECOND_ROUND && stageClear_occasion <= CLEAR_AGAIN)
        StepRunner_change(&stageClear_step, stageClear_showMonkeys);
    else
        StepRunner_change(&stageClear_step, stageClear_showNoise);
}

/* The first step: loads the noise and the last picture of the stage, which both versions need, and chooses the version. */
void stageClear_begin()
{
    stageClear_title = 0;
    stageClear_monkeyPicture = 0;
    stageClear_caughtPanel = 0;
    stageClear_liveSign = 0;
    stageClear_noise = 0;
    stageClear_lastPicture = 0;
    stageClear_timeTitle = 0;
    stageClear_prize = 0;
    stageClear_timePanel = 0;
    stageClear_comment = 0;

    ClearAnimation *noise = (ClearAnimation *)_Znwj(sizeof(ClearAnimation));
    LOAD_CLEAR_LAYOUT(noise->layout, "ui_clear_noise");
    Layout_setPriority(noise->layout, 2);
    Layout_visitPictures(noise->layout);
    noise->end = noise->layout->data->length - 1.0f;
    noise->time = 0;
    stageClear_noise = noise;

    ShrinkingPicture *picture = (ShrinkingPicture *)_Znwj(sizeof(ShrinkingPicture));
    ShrinkingPicture_construct(picture);
    stageClear_lastPicture = picture;
    switch (stageClear_kind) {
    case STAGE_CLEAR_MONKEYS:
        StepRunner_change(&stageClear_step, stageClear_loadMonkeys);
        break;
    case STAGE_CLEAR_TIME:
        StepRunner_change(&stageClear_step, stageClear_loadTime);
        break;
    case 2:
        break;
    }
}

StageClearScene *StageClearScene_create(const simd::Octaword *stage)
{
    StageClearScene *self = (StageClearScene *)_Znwj(sizeof(StageClearScene));
    self->isEntered = false;
    self->stage = *stage;
    *(const void ***)self = StageClearScene_vtable;
    return self;
}

/* Made by the compiler for the global objects of the file: the step and the four places of the camera. */
void stageClear_initStatics(s32 constructs, s32 priority)
{
    s32 other = priority ^ 0xFFFF;
    if (!(other | (constructs ^ 1))) {
        StepRunner_construct(&stageClear_step);
        stageClear_prologueEye.quad = pack(-30.984f, 19, 13.653f, 0);
        stageClear_prologueTarget.quad = pack(-40.722f, 19.804f, 15.925f, 0);
        stageClear_cameraTarget.quad = pack(-6.717f, 19.703f, -62.938f, 0);
        stageClear_cameraEye.quad = pack(-7.516f, 18, -52.97f, 0);
        stageClear_music = 0;
    }
    if (!(other | constructs))
        StepRunner_destruct(&stageClear_step);
}

void stageClear_runInitStatics()
{
    stageClear_initStatics(1, 0xFFFF);
}

void stageClear_destroyStatics()
{
    stageClear_initStatics(0, 0xFFFF);
}

/* ---- The last picture of the stage ----------------------------------------------------------------------------------- */

static inline void coverScreen(UiSprite *sprite)
{
    sprite->scaleCenterX = 0.5f;
    sprite->scaleCenterY = 0.5f;
    sprite->turnCenterX = 0.5f;
    sprite->turnCenterY = 0.5f;
    Sprite_setRect(sprite, 0.0f, 0.0f, 1.0f, 1.0f);
}

static inline void showWholeTexture(UiSprite *sprite)
{
    sprite->u0 = 0.0f;
    sprite->v0 = 0.0f;
    sprite->u1 = 1.0f;
    sprite->v1 = 1.0f;
}

static inline void hide(UiSprite *sprite)
{
    sprite->flags &= ~(SPRITE_SHOWN | 2);
    Sprite_setPriority(sprite, 1, 1);
}

static inline void makeBlack(UiSprite *sprite)
{
    sprite->colors[0] = 0x80000000;
    sprite->colors[1] = 0x80000000;
    sprite->colors[2] = 0x80000000;
    sprite->colors[3] = 0x80000000;
    coverScreen(sprite);
}

void ShrinkingPicture_construct(ShrinkingPicture *self)
{
    spriteLayers_addTexture(CLEAR_LAYER, ".disp");
    self->texture = spriteLayers_findTexture(CLEAR_LAYER, ".disp");
    UiSprite *back = spriteLayers_newSprite(CLEAR_LAYER);
    self->back = back;
    Sprite_setTexture(back, self->texture, -1, -1);
    hide(self->back);
    self->back->mode = 6;
    self->back->blend = 0;
    makeBlack(self->back);
    showWholeTexture(self->back);

    spriteLayers_addTexture(CLEAR_LAYER, ".disp");
    self->texture = spriteLayers_findTexture(CLEAR_LAYER, ".disp");
    UiSprite *front = spriteLayers_newSprite(CLEAR_LAYER);
    self->front = front;
    Sprite_setTexture(front, self->texture, -1, -1);
    hide(self->front);
    self->front->mode = 5;
    self->front->blend = 0;
    coverScreen(self->front);
    showWholeTexture(self->front);
    self->lastInsetX = 0.0f;
    self->insetX = 0.0f;
    self->lastInsetY = 0.0f;
    self->insetY = 0.0f;
}

/* Every frame: first the picture gets flat, a third of the rest in each frame; once it is nearly a line, it gets narrow. */
void ShrinkingPicture_update(ShrinkingPicture *self)
{
    f32 x = self->insetX;
    f32 y = self->insetY;
    Sprite_setRect(self->front, x, y, 1.0f - x, 1.0f - y);
    f32 left = self->insetX;
    f32 top = self->lastInsetY;
    UiSprite *sprite = self->front;
    sprite->u0 = left;
    sprite->v0 = top;
    sprite->u1 = 1.0f - left;
    sprite->v1 = 1.0f - top;
    f32 insetY = self->insetY;
    f32 insetX = self->insetX;
    self->lastInsetY = insetY;
    self->lastInsetX = insetX;
    f32 next = minimum(0.49f, insetY + (0.49f - insetY) * 0.3333333f);
    self->insetY = next;
    if (next >= 0.48f)
        self->insetX = minimum(0.48f, insetX + (0.48f - insetX) * 0.0625f);
}

/* ---- What the screen shows ------------------------------------------------------------------------------------------- */

void CaughtPanel_construct(CaughtPanel *self)
{
    LOAD_CLEAR_LAYOUT(self->layout, "ui_clear_number");
    Layout_visitPictures(self->layout);
    self->end = self->layout->data->length - 1.0f;
    self->time = 0;
    self->onlyDigit = Layout_findPictureOrFirst(self->layout, "num01");
    self->tens = Layout_findPictureOrFirst(self->layout, "num10");
    self->units = Layout_findPictureOrFirst(self->layout, "num11");

    UiLayout *mark = newLayout();
    self->mark = mark;
    Layout_setFile(mark, LayoutFinder_find(getLoader(), "ss_clearmark", "/etc/stageclear", "ui_stageclear"));
    Layout_createSprites(mark, CLEAR_LAYER);
    Layout_clearFlags(self->mark, SPRITE_SHOWN);
    Layout_setPicturePriority(self->mark, Layout_findPictureOrFirst(self->mark, "s_ClearName"), 1);
    Layout_setTextureMode(self->mark, 5);
    Layout_visitPictures(self->mark);
    self->showsMark = false;
    self->markEnd = self->mark->data->length - 1.0f;
    self->markTime = 0;
}

/* The number of caught monkeys: one digit in the middle, or two. */
void CaughtPanel_drawNumber(CaughtPanel *self)
{
    Layout_setFlags(self->layout, SPRITE_ONCE);
    Layout_setFrame(self->layout, self->time);
    if (stageClear_monkeys.caught >= 10) {
        Layout_clearPictureFlags(self->layout, self->onlyDigit, SPRITE_ONCE);
        Layout_setPictureTextureFrame(self->layout, self->tens, (f32)(stageClear_monkeys.caught / 10));
        Layout_setPictureTextureFrame(self->layout, self->units, (f32)(stageClear_monkeys.caught % 10));
    } else {
        Layout_setPictureTextureFrame(self->layout, self->onlyDigit, (f32)stageClear_monkeys.caught);
        Layout_clearPictureFlags(self->layout, self->tens, SPRITE_ONCE);
        Layout_clearPictureFlags(self->layout, self->units, SPRITE_ONCE);
    }
}

void ClearTimePanel_construct(ClearTimePanel *self)
{
    LOAD_CLEAR_LAYOUT(self->layout, "ui_clear_tatck_time");
    Layout_visitPictures(self->layout);
    UiLayout *layout = self->layout;
    f32 length = layout->data->length;
    self->frames = 0;
    self->time = 0;
    self->end = length - 1.0f;
    self->parts[0] = Layout_findPictureOrFirst(layout, "time01");
    self->parts[1] = Layout_findPictureOrFirst(self->layout, "time10");
    self->parts[2] = Layout_findPictureOrFirst(self->layout, "time11");
    self->parts[3] = Layout_findPictureOrFirst(self->layout, "time20");
    self->parts[4] = Layout_findPictureOrFirst(self->layout, "time21");
    self->hasStopped[0] = false;
    self->hasStopped[4] = false;
    self->hasStopped[3] = false;
    self->hasStopped[2] = false;
    self->hasStopped[1] = false;
    self->digits[0] = stageClear_time.hundredths % 100 / 10;
    self->digits[1] = stageClear_time.hundredths / 100 % 60 % 10;
    self->digits[2] = stageClear_time.hundredths / 100 % 60 / 10;
    self->digits[3] = stageClear_time.hundredths / 6000 % 60 % 10;
    self->digits[4] = stageClear_time.hundredths / 6000 % 60 / 10;
}

/* matching device: both shared texts are formed in each branch, not behind them. */
#define LOAD_COMMENT(layout, name)                                                                          \
    do {                                                                                                    \
        const char *path, *node;                                                                            \
        if (!boss_cutinLoader)                                                                                    \
            boss_cutinLoader = (LayoutLoader *)_Znwj(sizeof(LayoutLoader));                                       \
        path = "/etc/stageclear";                                                                           \
        node = "ui_stageclear";                                                                             \
        asm("" : "+r"(path), "+r"(node));                                                                   \
        Layout_setFile(layout, LayoutFinder_find(boss_cutinLoader, name, path, node));                                     \
    } while (0)

/* Three comments: for no medal, for a gold medal with a new record, and for all others. */
void ClearCommentPanel_construct(ClearCommentPanel *self, s32 medal)
{
    UiLayout *layout = (UiLayout *)_Znwj(sizeof(UiLayout));
    layout->data = 0;
    layout->parts = 0;
    layout->partData = 0;
    layout->pad0C[0] = 0;
    layout->pad0C[1] = 0;
    layout->pad0C[2] = 0;
    self->layout = layout;
    if (medal >= MEDAL_NONE)
        LOAD_COMMENT(layout, "ui_clear_tatck_result2");
    else if (stageClear_isRecord && medal == MEDAL_GOLD)
        LOAD_COMMENT(layout, "ui_clear_tatck_result1");
    else
        LOAD_COMMENT(layout, "ui_clear_tatck_result3");
    Layout_createSprites(layout, CLEAR_LAYER);
    Layout_clearFlags(self->layout, SPRITE_SHOWN);
    Layout_setTextureMode(self->layout, 5);
    Layout_visitPictures(self->layout);
    self->medal = medal;
    self->end = self->layout->data->length - 1.0f;
    self->time = 0.0f;
}

/* ---- The scene ------------------------------------------------------------------------------------------------------- */

static inline void destroy(StageClearScene *self)
{
    *(const void ***)self = StageClearScene_vtable;
    ClearArchive *archive = self->archive;
    if (archive) {
        PackDirectory_destruct(archive);
        _ZdlPv(archive);
    }
    MemoryManager_popGroup();
    *(const void ***)self = Scene_vtable;
}

void StageClearScene_destruct(StageClearScene *self)
{
    destroy(self);
}

void StageClearScene_delete(StageClearScene *self)
{
    destroy(self);
    _ZdlPv(self);
}

/*
 * The start of the scene: opens the archive, works out what there is to report, and starts the first step and the music.
 *
 * After a time attack it finds the medal and saves the time if it is the best one. Otherwise it counts the monkeys of the stage,
 * counts this end of a stage in "unsave_clear_count", and finds the occasion.
 */
void StageClearScene_begin(StageClearScene *self)
{
    MemoryManager_pushGroup("Clear");
    {
        simd::Octaword name = NAME("default");
        SceneManager_create(getSceneManager(), name);
    }
    stageFiles_loadDirectory("/etc/stageclear");
    if (!gameProgress_isSurvival() && strcmp("zero", (char *)&self->stage) == 0)
        self->archive = (ClearArchive *)new NewClearArchive("/etc/stageclear/bg_b");
    else
        self->archive = (ClearArchive *)new NewClearArchive("/etc/stageclear/bg_a");
    scene_loadFiles(self->archive);

    stageClear_kind = STAGE_CLEAR_MONKEYS;
    stageClear_monkeys.total = 0;
    stageClear_monkeys.caught = 0;
    stageClear_time.hundredths = 0;
    stageClear_time.medal = MEDAL_GOLD;
    if (gameMode_isTimeAttack()) {
        stageClear_kind = STAGE_CLEAR_TIME;
        stageClear_time.hundredths = stageTime_getHundredths();
        stageClear_time.medal = timeAttack_getMedal(&self->stage, stageClear_time.hundredths);
        s32 best = timeAttack_getBestTime(&self->stage);
        stageClear_isRecord = false;
        if (best == 0 || stageClear_time.hundredths < best) {
            timeAttack_setBestTime(&self->stage, stageClear_time.hundredths);
            stageClear_isRecord = true;
        }
    } else {
        stageClear_kind = STAGE_CLEAR_MONKEYS;
        StageMonkeyList list(self->stage);
        stageClear_monkeys.caught = 0;
        stageClear_monkeys.total = list.count;
        for (s32 i = 0; i < stageClear_monkeys.total; ++i) {
            if (playerStatus.caught[list.monkeys[i].number])
                ++stageClear_monkeys.caught;
        }
        s32 clears = Variables_getNumber(getGameValues(), simd::Octaword(NAME("unsave_clear_count")));
        ++clears;
        Variables_setNumber(getGameValues(), simd::Octaword(NAME("unsave_clear_count")), clears);
        ClearName progress;
        progress.name = getNamedValue(getGameValues(), simd::Octaword(NAME("stage_progress")));

        if (strcmp("boss1", (char *)&self->stage) == 0)
            stageClear_boss = 1;
        else if (strcmp("boss2", (char *)&self->stage) == 0)
            stageClear_boss = 2;
        else if (strcmp("boss3", (char *)&self->stage) == 0)
            stageClear_boss = 3;
        else if (strcmp("boss4", (char *)&self->stage) == 0)
            stageClear_boss = 4;
        else if (strcmp("boss5", (char *)&self->stage) == 0)
            stageClear_boss = 5;
        else if (strcmp("boss6", (char *)&self->stage) != 0 &&
                 (strcmp("specter1", (char *)&self->stage) == 0 || strcmp("specter2", (char *)&self->stage) == 0))
            stageClear_boss = 6;
        else
            stageClear_boss = 0;

        if (gameProgress_isSurvival())
            stageClear_monkeys.occasion = CLEAR_AGAIN;
        else if (strcmp("zero", (char *)&self->stage) == 0)
            stageClear_monkeys.occasion = CLEAR_PROLOGUE;
        else {
            StageMonkeyCount *monkeys;
            s32 occasion;
            if (strcmp("round2", progress.text) != 0) {
                if (strcmp((char *)&self->stage, progress.text) != 0) {
                    stageClear_monkeys.occasion = CLEAR_AGAIN;
                    goto found;
                }
                monkeys = &stageClear_monkeys;
                if (monkeys->caught >= monkeys->total) {
                    occasion = CLEAR_COMPLETE;
                    monkeys->occasion = occasion;
                } else
                    monkeys->occasion = CLEAR_MONKEYS_LEFT;
            } else {
                monkeys = &stageClear_monkeys;
                /* matching device: the address is complete before the constant is loaded. */
                asm("" : : "r"(monkeys));
                occasion = CLEAR_SECOND_ROUND;
                monkeys->occasion = occasion;
            }
        }
    found:;
    }

    spriteLayers_create(CLEAR_LAYER, 64, 64);
    stageClear_background = (StageClearBackground *)new NewClearBackground((const ClearName &)self->stage);
    StepRunner_start(&stageClear_step, stageClear_begin);
    stageClear_isDone = false;
    if (stageClear_monkeys.occasion == CLEAR_SECOND_ROUND)
        stageClear_music = bgm_load("j_7", 1);
    else
        stageClear_music = bgm_load("j_6", 1);
    bgm_play(stageClear_music);
}

/* The end of the scene: frees the background, the music and the archives. */
s32 StageClearScene_end(StageClearScene *)
{
    char path[0x80] __attribute__((aligned(16)));
    simd::Octaword name;

    StageClearBackground *background = stageClear_background;
    const char *texture = background->name.text;
    if (background) {
        TexDb_remove(getTexDb(), texture, 0);
        FileManager *files = fileReader();
        sprintf(path, "/etc/stageclear/bg/%s", background->fileName);
        FileReader_free(files, path);
        _ZdlPv(background);
    }
    s32 *music = &stageClear_music;
    if (SHandle_isAlive(*music) & 0xFF) {
        bgm_stop(*music, 0);
        bgm_unload(*music);
        bgm_kill(*music);
    }
    spriteLayers_delete(CLEAR_LAYER);
    StepRunner_stop(&stageClear_step);
    sceneCollision_deleteAll();
    stageFiles_free();
    name = NAME("default");
    SceneManager_remove(getSceneManager(), &name);
    return 2;
}

/* Every frame: runs the present step and draws the sprites; at the end it returns the next scene. */
GameScene *StageClearScene_update(StageClearScene *self)
{
    StepRunner_run(&stageClear_step);
    spriteLayers_draw();
    if (stageClear_isDone)
        return StageClearScene_createNext(self);
    SceneManager_draw(getSceneManager());
    return 0;
}

}

/* ---- What comes after it --------------------------------------------------------------------------------------------- */

typedef short Halves __attribute__((vector_size(16)));

/* matching device: packs the four word comparisons into one doubleword. */
static inline u64 packedEqual(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    return full;
}

static inline s32 equalHalf(u128 a, u128 b)
{
    u64 bits = packedEqual(a, b);
    s32 result;
    /* matching device: test the inverted 64-bit mask. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~bits));
    return result;
}

/* A name that can be compared. */
struct NameKey : simd::Octaword {
    bool empty() const { return equalHalf(lo, 0) && equalHalf(hi, 0); }
    bool operator!=(const NameKey &other) const { return !(*this == other); }
    bool operator==(const NameKey &other) const { return equalHalf(lo, other.lo) && equalHalf(hi, other.hi); }
};

/* A stage in the list of all stages. */
struct ClearStage {
    NameKey key;
    s32 scene;                      /* 0x20: the name of the scene, for createStageStartScene */
};

union NameConstant {
    char text[32];
    NameKey key;
};

/* Each use has a constant of its own, also when the text is the same. */
namespace next_scene {
extern const NameConstant STAGE_PROGRESS = {"stage_progress"};
extern const NameConstant SURVIVAL = {"survival"};
extern const NameConstant SURVIVAL_PROGRESS = {"survival_progress"};
extern const NameConstant SECRET_SURVIVAL = {"secret_survival"};
extern const NameConstant HAS_SEEN_FILM = {"demo_s015a_c"};
extern const NameConstant NEXT_STAGE_CHOICE = {"next_stage_choice"};
extern const NameConstant LAST_STAGE = {"specter2"};
extern const NameConstant STATION = {"travel_a"};
extern const NameConstant ZERO = {"zero"};
extern const NameConstant SEASIDE = {"seaside"};
extern const NameConstant STUDIO = {"studio"};
extern const NameConstant STAGE_PROGRESS_NEXT = {"stage_progress"};
extern const NameConstant NEXT_STAGE_CHOICE_STORY = {"next_stage_choice"};
extern const NameConstant BOSS = {"boss"};
extern const NameConstant ZERO_AFTER = {"zero"};
extern const NameConstant FILM_PROLOGUE = {"scene02"};
extern const NameConstant SPECTER1 = {"specter1"};
extern const NameConstant FILM_SPECTER = {"scene07"};
extern const NameConstant STATION_LAST = {"travel_a"};
#ifdef VERSION_SCPS_15096
extern const NameConstant DEMO_TYPE = {"demo_type"};
extern const NameConstant EDOTOWN = {"edotown"};
extern const NameConstant ARABIAN = {"arabian"};
extern const NameConstant ARABIAN_LAST = {"arabian"};
#endif
}

extern "C" {
ClearStage *findStage(const simd::Octaword *stage);
ClearStage *findNextStage(const simd::Octaword *stage);     /* the stage after this one in the list, or 0 */
}

typedef long DoubleWords __attribute__((mode(V2DI)));
typedef signed char SignedBytes __attribute__((vector_size(16)));

/* matching device: expand each nonzero byte of the pattern into a mask. */
static inline s32 matchLow(u128 value, u128 pattern)
{
    SignedBytes mask;
    asm("pceqb %0,%1,$0" : "=r"(mask) : "r"(pattern));
    /* matching device: invert the zero-byte mask against the zero register. */
    asm("pceqb %0,%1,$0" : "=r"(mask) : "r"(mask));
    DoubleWords masked = __builtin_mips5900_pand((DoubleWords)value, (DoubleWords)mask);
    u64 bits = packedEqual((u128)masked, pattern);
    s32 result;
    /* matching device: reduce the packed mask with the inverted low doubleword. */
    asm("not %0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(bits));
    return result;
}

static inline bool matches(const NameKey &name, const NameKey &pattern)
{
    return matchLow(name.lo, pattern.lo) && simd_matchesPattern(name.hi, pattern.hi);
}

/* matching device: the low byte of the value is inverted before it is tested. */
static inline bool isUnset(void *values, const NameKey &name)
{
    return (u8)Variables_getNumber(values, name) ^ 1;
}

/* matching device: interleave each quadword load with its store. */
static inline void copyName(volatile NameKey &dest, const volatile NameKey &src)
{
    dest.lo = src.lo;
    dest.hi = src.hi;
}

#ifdef VERSION_SCPS_15096
/* One more slot for temporary names: the early names and the names of the places share it. */
#define EARLY_NAME extra
#define PLACE_NAME extra
#else
#define EARLY_NAME last
#define PLACE_NAME target
#endif

extern "C" {

/*
 * The scene that follows:
 *   in survival mode      the question whether to save; then the next stage, or the secrets after the last one
 *   a stage that is not the one of the story     back to the station; with all monkeys caught and the film "demo_s015a_c" not
 *                         seen yet, "specter2" is the stage chosen there
 *   a stage of the story  the story goes on with the next stage: to it at once if it is a boss, otherwise by a film or the station
 * A demo disc ends here with the scene "demo_end", but for its first stages, after which it gives a gadget and goes on.
 */
GameScene *StageClearScene_createNext(StageClearScene *self)
{
    using namespace next_scene;
#ifdef VERSION_SCPS_15096
    NameKey current, key, target, value, result, extra, last;
#else
    NameKey current, key, target, value, result, last;
#endif
    void *values = getGameValues();
    playStatus_endStage();
    ClearStage *stage = findStage(&self->stage);
    void *source = getGameValues();
    Variables_getText(&current, source, key = STAGE_PROGRESS.key);
    if (current == (key = SURVIVAL.key)) {
        PlayerStatus_setPellets(&playerStatus, 1, 9);
        PlayerStatus_setPellets(&playerStatus, 2, 9);
        ClearStage *next = findNextStage(&self->stage);
        target = SURVIVAL_PROGRESS.key;
        if (next) {
            copyName(value, next->key);
        } else {
            value.hi = value.lo = 0;
        }
        Variables_setText(values, target, value);
        if (next) {
            copyName(result, next->key);
        } else {
            result = SECRET_SURVIVAL.key;
        }
        return SaveQueryScene_create(&result);
    }
    if (stage->key != current) {
        if (isUnset(values, target = HAS_SEEN_FILM.key) && gameProgress_hasCaughtAllMonkeys()) {
            key = NEXT_STAGE_CHOICE.key;
            EARLY_NAME = LAST_STAGE.key;
            Variables_setText(values, key, EARLY_NAME);
        }
        EARLY_NAME = STATION.key;
        return createStageScene(&EARLY_NAME, 0);
    }

    ClearStage *next = findNextStage(&current);
#ifdef VERSION_SCPS_15096
    if (isDemo()) {
        PlayerStatus *player = &playerStatus;
        s32 demoType = Variables_getNumber(values, EARLY_NAME = DEMO_TYPE.key);
        if (!(stage->key == (EARLY_NAME = ZERO.key))) {
            if (stage->key == (target = SEASIDE.key)) {
                player->items.gadgets[GADGET_RADAR] = ITEM_OWNED;
            } else if (stage->key == (key = STUDIO.key)) {
                player->items.gadgets[11] = ITEM_OWNED;     /* a place behind the seven gadgets */
                if (demoType == 1) {
                    next = findStage(&(last = EDOTOWN.key));
                    player->items.costumes[COSTUME_COWBOY] = ITEM_OWNED;
                } else if (demoType == 2) {
                    next = findStage(&(last = ARABIAN.key));
                    player->items.costumes[COSTUME_COWBOY] = ITEM_OWNED;
                    player->items.costumes[COSTUME_NINJA] = ITEM_OWNED;
                }
            } else if (demoType != 3 || stage->key == (last = ARABIAN_LAST.key)) {
                return SecretScene_create("demo_end");
            }
        }
    }
#else
    if (isDemo()) {
        PlayerStatus *player = &playerStatus;
        if (!(stage->key == (last = ZERO.key))) {
            if (stage->key == (target = SEASIDE.key))
                player->items.gadgets[GADGET_RADAR] = ITEM_OWNED;
            else if (stage->key == (key = STUDIO.key))
                player->items.gadgets[11] = ITEM_OWNED;
            else
                return SecretScene_create("demo_end");
        }
    }
#endif
    source = getGameValues();
    Variables_setText(source, last = STAGE_PROGRESS_NEXT.key, next->key);
    Variables_setText(values, last = NEXT_STAGE_CHOICE_STORY.key, next->key);
    if (matches(next->key, last = BOSS.key))
        return createStageStartScene(next->scene, 0);
    if (stage->key == (last = ZERO_AFTER.key))
        return MpegDemoScene_create(PLACE_NAME = FILM_PROLOGUE.key, 0, 0);
    if (stage->key == (last = SPECTER1.key))
        return MpegDemoScene_create(PLACE_NAME = FILM_SPECTER.key, 0, 0);
    strDemo_getForStageClear(&last, &stage->key);
    if (!last.empty())
        return StrDemoScene_create(&last, 0);
    PLACE_NAME = STATION_LAST.key;
    return createStageScene(&PLACE_NAME, 0);
}

/* ---- The background -------------------------------------------------------------------------------------------------- */

/*
 * Loads the picture of a stage. An unknown name gets the picture of "zero". The last test can never be true: "specter1" stands
 * there twice, and the picture of "specter2" is not used.
 */
void StageClearBackground_construct(StageClearBackground *self, const ClearName &stage)
{
    ClearName local;
    /* matching device: keep the name in its register for the second half. */
    register const ClearName *source asm("s0") = &stage;
    local.halves[0] = stage.halves[0];
    local.halves[1] = source->halves[1];
    ClearName selected;
    char path[128];
    if (strcmp("seaside", local.text) == 0) {
        sprintf(self->fileName, "ui_clear_bg_seaside.tm2");
        self->name = selected = CLEAR_NAME("ui_01");
    }     else if (strcmp("woods", local.text) == 0) {
        sprintf(self->fileName, "ui_clear_bg_woods.tm2");
        self->name = selected = CLEAR_NAME("ui_02");
    }     else if (strcmp("castle", local.text) == 0) {
        sprintf(self->fileName, "ui_clear_bg_castle.tm2");
        self->name = selected = CLEAR_NAME("ui_03");
    }     else if (strcmp("boss1", local.text) == 0) {
        sprintf(self->fileName, "ui_clear_bg_boss1.tm2");
        self->name = selected = CLEAR_NAME("ui_04");
    }     else if (strcmp("ciscocity", local.text) == 0) {
        sprintf(self->fileName, "ui_clear_bg_ciscocity.tm2");
        self->name = selected = CLEAR_NAME("ui_05");
    }     else if (strcmp("studio", local.text) == 0) {
        sprintf(self->fileName, "ui_clear_bg_studio.tm2");
        self->name = selected = CLEAR_NAME("ui_06");
    }     else if (strcmp("halloween", local.text) == 0) {
        sprintf(self->fileName, "ui_clear_bg_halloween.tm2");
        self->name = selected = CLEAR_NAME("ui_07");
    }     else if (strcmp("onsen", local.text) == 0) {
        sprintf(self->fileName, "ui_clear_bg_onsen.tm2");
        self->name = selected = CLEAR_NAME("ui_08");
    }     else if (strcmp("heaven", local.text) == 0) {
        sprintf(self->fileName, "ui_clear_bg_heaven.tm2");
        self->name = selected = CLEAR_NAME("ui_09");
    }     else if (strcmp("western", local.text) == 0) {
        sprintf(self->fileName, "ui_clear_bg_western.tm2");
        self->name = selected = CLEAR_NAME("ui_10");
    }     else if (strcmp("boss2", local.text) == 0) {
        sprintf(self->fileName, "ui_clear_bg_boss2.tm2");
        self->name = selected = CLEAR_NAME("ui_11");
    }     else if (strcmp("snowfesta", local.text) == 0) {
        sprintf(self->fileName, "ui_clear_bg_snowfesta.tm2");
        self->name = selected = CLEAR_NAME("ui_12");
    }     else if (strcmp("edotown", local.text) == 0) {
        sprintf(self->fileName, "ui_clear_bg_edotown.tm2");
        self->name = selected = CLEAR_NAME("ui_13");
    }     else if (strcmp("boss3", local.text) == 0) {
        sprintf(self->fileName, "ui_clear_bg_boss3.tm2");
        self->name = selected = CLEAR_NAME("ui_14");
    }     else if (strcmp("toyhouse", local.text) == 0) {
        sprintf(self->fileName, "ui_clear_bg_toyhouse.tm2");
        self->name = selected = CLEAR_NAME("ui_15");
    }     else if (strcmp("iceland", local.text) == 0) {
        sprintf(self->fileName, "ui_clear_bg_iceland.tm2");
        self->name = selected = CLEAR_NAME("ui_16");
    }     else if (strcmp("arabian", local.text) == 0) {
        sprintf(self->fileName, "ui_clear_bg_arabian.tm2");
        self->name = selected = CLEAR_NAME("ui_17");
    }     else if (strcmp("boss4", local.text) == 0) {
        sprintf(self->fileName, "ui_clear_bg_boss4.tm2");
        self->name = selected = CLEAR_NAME("ui_18");
    }     else if (strcmp("asia", local.text) == 0) {
        sprintf(self->fileName, "ui_clear_bg_asia.tm2");
        self->name = selected = CLEAR_NAME("ui_19");
    }     else if (strcmp("plane", local.text) == 0) {
        sprintf(self->fileName, "ui_clear_bg_plane.tm2");
        self->name = selected = CLEAR_NAME("ui_20");
    }     else if (strcmp("hong", local.text) == 0) {
        sprintf(self->fileName, "ui_clear_bg_hong.tm2");
        self->name = selected = CLEAR_NAME("ui_21");
    }     else if (strcmp("boss5", local.text) == 0) {
        sprintf(self->fileName, "ui_clear_bg_boss5.tm2");
        self->name = selected = CLEAR_NAME("ui_22");
    }     else if (strcmp("bay", local.text) == 0) {
        sprintf(self->fileName, "ui_clear_bg_bay.tm2");
        self->name = selected = CLEAR_NAME("ui_23");
    }     else if (strcmp("tomo", local.text) == 0) {
        sprintf(self->fileName, "ui_clear_bg_tomo.tm2");
        self->name = selected = CLEAR_NAME("ui_24");
    }     else if (strcmp("boss6", local.text) == 0) {
        sprintf(self->fileName, "ui_clear_bg_boss6.tm2");
        self->name = selected = CLEAR_NAME("ui_25");
    }     else if (strcmp("space", local.text) == 0) {
        sprintf(self->fileName, "ui_clear_bg_space.tm2");
        self->name = selected = CLEAR_NAME("ui_26");
    }     else if (strcmp("specter1", local.text) == 0) {
        sprintf(self->fileName, "ui_clear_bg_specter1.tm2");
        self->name = selected = CLEAR_NAME("ui_27");
    }     else if (strcmp("specter1", local.text) == 0) {
        sprintf(self->fileName, "ui_clear_bg_specter2.tm2");
        self->name = selected = CLEAR_NAME("ui_28");
    } else {
        sprintf(self->fileName, "ui_clear_bg_zero.tm2");
        /* matching device: keep the register up to the last comparison. */
        asm("" : : "r"(source));
        self->name = selected = CLEAR_NAME("ui_01");
    }

    FileManager *files = fileReader();
    sprintf(path, "/etc/stageclear/bg/%s.sz", self->fileName);
    self->file = FileReader_load(files, path, FileReader_getDefaultAllocator(files), 0);
    TexDb_add(getTexDb(), self->name.text, self->file, 0);
    spriteLayers_addTexture(CLEAR_LAYER, self->name.text);
    self->texture = spriteLayers_findTexture(CLEAR_LAYER, self->name.text);
    self->sprite = spriteLayers_newSprite(CLEAR_LAYER);
    Sprite_setTexture(self->sprite, self->texture, -1, -1);
    UiSprite *sprite = self->sprite;
    sprite->flags &= ~(SPRITE_SHOWN | 2);
    Sprite_setPriority(sprite, 3, 1);
    self->sprite->mode = 5;
    self->sprite->blend = 0;
    UiSprite *whole = self->sprite;
    whole->scaleCenterX = 0.5f;
    whole->scaleCenterY = 0.5f;
    whole->turnCenterX = 0.5f;
    whole->turnCenterY = 0.5f;
    f32 zero = 0.0f, one = 1.0f;
    Sprite_setRect(whole, zero, zero, one, one);
    UiSprite *texture = self->sprite;
    texture->u0 = zero;
    texture->v0 = zero;
    texture->u1 = one;
    texture->v1 = one;
}

}
