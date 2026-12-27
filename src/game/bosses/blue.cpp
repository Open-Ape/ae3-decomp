/*
 * The blue boss: boss_Blue on his motorcycle, boss_Blue2 on foot, his dynamite, the manager that creates him and the one
 * that creates the enemies. The header explains the classes, their fields and the numbers of the states.
 *
 * A state function begins with activeStep(): the step that runs now, or -1 while the object waits for stepDelay or for the
 * end of a motion. Then comes one case for each step.
 *
 * The functions of other files that nearly every state calls (blue_local.h has all of them):
 *   boss_Attachment_start   starts an effect or a sound, boss_Attachment_startAfter starts it after some seconds, boss_Attachment_stop ends it
 *   boss_Effect_setPosition   puts an effect at a position, boss_Effect_setUniformScale gives it a size
 *   boss_HitReaction_setFlinches   whether hits stop what the boss does, boss_HitReaction_setAddsUp whether hits in a short time are added up
 *   boss_Puppet_play   plays a motion by its short name, boss_Puppet_hasPlayed asks whether it has ended
 *   Random_int   a random number, from <= n < to; boss_pickModeByName draws an attack with the weights of a named row
 *   boss_getPlayerPosition   the position of the player, boss_getDistanceToPlayer the distance to him, boss_getDirectionToPlayer the direction to him
 *   boss_FloatTable_findLevel   the cell of the stage in which a coordinate lies
 */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/blue_local.h"

/* The effects of this fight. boss_debugMenu_setEffects keeps the list, so that they are loaded. */
static const char *effectNames[15] asm("boss_Blue_effectNames") = {
    "fx_bs2_exp1_m",        /* explosions */
    "fx_bs2_exp2_m",
    "fx_bs2_douka_m",       /* the burning fuse */
    "fx_bs2_maffler_m",     /* exhaust */
    "fx_bs2_smoke1_m",      /* smoke behind the motorcycle, driving and dashing */
    "fx_bs2_smoke2_m",
    "fx_bs2_mazl_m",        /* the shot of the shotgun */
    "fx_bs2_yakkyo_m",      /* an empty shell */
    "fx_bs2_taore1_m",      /* he falls with the motorcycle */
    "fx_bs2_yarare_m",
    "fx_bs2_ko_m",          /* he is defeated */
    "fx_bs2_ikaku_m",       /* the threat */
    "fx_sp2_warp1_m",
    "fx_sp2_warp3_m",
    "fx_sp2_warp2_m",
};

extern "C" {

/* ---- the streets ---- */

/* matching device: the result stands in a variable, so that the call does not become a jump */
static inline s32 findTable(const char *file, s32 type)
{
    s32 table = configPool_findTable(file, type);
    return table;
}

/* The table that divides the stage into cells. Rows 0 and 1 are the borders in x and z, wider for the player; rows 2 and 3
 * those for the motorcycle. */
s32 boss_BlueField_getTable()
{
    return findTable("b_blue_fielddiv_tbl.exdb", Exdbboss_float_tbl_getTypeName());
}

/* The row for a street that he has entered from a crossing, or 0 if (x, z) is no street. */
boss_BlueCrossing *boss_BlueField_findCrossing(s32 x, s32 z, s32 fromX, s32 fromZ)
{
    for (u32 i = 0; i < 24; i++) {
        boss_BlueCrossing *crossing = &boss_BlueField_crossings[i];
        if (crossing->x == x && crossing->z == z && crossing->fromX == fromX && crossing->fromZ == fromZ)
            return crossing;
    }
    return 0;
}

/* Creates Blue on foot and puts back the crates that were broken. He takes over the voice that already plays, or 0. */
void boss_Blue2_create(boss_Stream *stream)
{
    struct {
        const void *vtable;
    } crates;
    boss_Blue2_construct((boss_Blue2 *)operator new(sizeof(boss_Blue2)), stream);
    crates.vtable = boss_CrateRestorer_vtable;
    PlaceholderTable_visit(stagePlaceholders, &crates);
}

/* Begins the fight: the manager, Blue on his motorcycle and the manager of the enemies. */
boss_ManagerBlue *boss_ManagerBlue_create(const simd::Octaword *name)
{
    boss_ManagerBlue *manager = (boss_ManagerBlue *)operator new(sizeof(boss_ManagerBlue));
    boss_Manager_construct_base(manager, name);
    *(const void ***)manager = boss_ManagerBlue_vtable;
    boss_createCamerasBlue();
    (u8 &)boss_Blue_isNewFight = true;
    static const union { char text[32]; Name name; } demo = { "boss_blue" };
    stageSounds_ignoreStageName(demo.name);
    boss_debugMenu_setBossName("boss_blue");
    boss_Blue *boss = (boss_Blue *)operator new(sizeof(boss_Blue));
    boss_Blue_construct(boss);
    manager->boss = boss;
    boss_EnemyManagerBlue_construct((boss_EnemyManagerBlue *)operator new(sizeof(boss_EnemyManagerBlue)));
    boss_debugMenu_setEffects(effectNames, 15);
    return manager;
}

/* matching device: these texts are weak symbols, so that the compiler keeps the question whether there is a following motion */
extern const char motion_MOVE[] asm("D_006B82F0") __attribute__((weak));
extern const char motion_DinamiteFront1[] asm("D_006B82F8") __attribute__((weak));
extern const char motion_Tired[] asm("D_006B83C0") __attribute__((weak));
extern const char motion_Down[] asm("D_006B83E0") __attribute__((weak));
extern const char motion_DinamiteBack1[] asm("D_006B83E8") __attribute__((weak));
extern const char motion_KO1[] asm("D_006B8400") __attribute__((weak));
extern const char motion_Dash0[] asm("D_006B8418") __attribute__((weak));
extern const char motion_Damage1[] asm("D_006B8430") __attribute__((weak));

/* matching device: write each line of the tables in place, which keeps the order of the stores */
#define SET_MOTION(entry, shortName, file, following, repeats) do { \
    (entry).name = (shortName);                                     \
    (entry).motion = (file);                                        \
    (entry).next = (following);                                     \
    (entry).loops = (repeats);                                      \
} while (0)

/* Fills the motion tables: short name, motion, the motion that follows (or 0) and whether the last one repeats. The compiler
 * makes such a function from tables that are written with constructors. */
void boss_Blue_initTables(s32 initialize, s32 priority)
{
    if (((priority ^ 0xFFFF) | (initialize ^ 1)) == 0) {
        boss_MotionEntry *bodyMotions = boss_Blue_bodyMotions;
        boss_MotionEntry *bodyMotions2 = boss_Blue2_bodyMotions;
        boss_MotionEntry *gatlingMotions = boss_Blue2_gatlingMotions;
        boss_MotionEntry *gunMotions = boss_Blue_gunMotions;
        boss_MotionEntry *bikeMotions = boss_Blue_bikeMotions;

        SET_MOTION(bodyMotions[0], motion_MOVE, "bos_blu_drive1_a_m", 0, true);
        SET_MOTION(bodyMotions[1], "ShotF", "bos_blu_shot1F_a_m", motion_MOVE, !motion_MOVE);
        SET_MOTION(bodyMotions[2], "ShotR", "bos_blu_shot1R_a_m", motion_MOVE, !motion_MOVE);
        SET_MOTION(bodyMotions[3], "ShotL", "bos_blu_shot1L_a_m", motion_MOVE, !motion_MOVE);
        SET_MOTION(bodyMotions[4], "ShotB", "bos_blu_shot1B_a_m", motion_MOVE, !motion_MOVE);
        SET_MOTION(bodyMotions[5], "Dinamite", "bos_blu_baku1_a_m", 0, false);
        SET_MOTION(bodyMotions[6], "DinamiteFront", "bos_blu_baku3_a_m", motion_DinamiteFront1, !motion_DinamiteFront1);
        SET_MOTION(bodyMotions[7], motion_DinamiteFront1, "bos_blu_baku4_a_m", motion_MOVE, !motion_MOVE);
        SET_MOTION(bodyMotions[8], "DinamiteBack", "bos_blu_baku2_a_m", motion_DinamiteBack1, !motion_DinamiteBack1);
        SET_MOTION(bodyMotions[9], motion_DinamiteBack1, "bos_blu_baku4_a_m", motion_MOVE, !motion_MOVE);
        SET_MOTION(bodyMotions[10], "DownS", "bos_blu_yarare1_a_m", motion_Down, !motion_Down);
        SET_MOTION(bodyMotions[11], motion_Down, "bos_blu_yarare2_a_m", 0, false);
        SET_MOTION(bodyMotions[12], "DownE", "bos_blu_yarare3_a_m", motion_MOVE, !motion_MOVE);
        SET_MOTION(bodyMotions[13], "Damage", "bos_blu_yarareM_a_m", motion_MOVE, !motion_MOVE);
        SET_MOTION(bodyMotions[14], "TiredS", "bos_blu_tired1_a_m", motion_Tired, !motion_Tired);
        SET_MOTION(bodyMotions[15], motion_Tired, "bos_blu_tired2_a_m", 0, true);
        SET_MOTION(bodyMotions[16], "TiredE", "bos_blu_tired3_a_m", motion_MOVE, !motion_MOVE);
        SET_MOTION(bodyMotions[17], "Dash", "bos_blu_dush1_a_m", motion_Dash0, !motion_Dash0);
        SET_MOTION(bodyMotions[18], motion_Dash0, "bos_blu_dush2_a_m", 0, true);
        SET_MOTION(bodyMotions[19], "KO", "bos_blu_ko1_a_m", motion_KO1, !motion_KO1);
        SET_MOTION(bodyMotions[20], motion_KO1, "bos_blu_ko2_a_m", 0, true);
        SET_MOTION(bodyMotions[21], "Turn", "bos_blu_turn1_a_m", 0, true);
        SET_MOTION(bodyMotions[22], "Ikaku", "bos_blu_ikaku1_a_m", motion_MOVE, !motion_MOVE);
        SET_MOTION(bodyMotions[23], "Demo", "dem_bs2a_blue1a_m", 0, false);

        SET_MOTION(bodyMotions2[0], "WAIT", "bos_blu2_taiki1_a_m", 0, true);
        SET_MOTION(bodyMotions2[1], "LEFT", "bos_blu2_shot1L_a_m", 0, true);
        SET_MOTION(bodyMotions2[2], "CENTER", "bos_blu2_shot1F_a_m", 0, true);
        SET_MOTION(bodyMotions2[3], "RIGHT", "bos_blu2_shot1R_a_m", 0, true);
        SET_MOTION(bodyMotions2[4], "Damage", "bos_blu2_yarare1_a_m", motion_Damage1, !motion_Damage1);
        SET_MOTION(bodyMotions2[5], motion_Damage1, "bos_blu2_yarare2_a_m", 0, true);
        SET_MOTION(bodyMotions2[6], "KO", "bos_blu2_ko1_a_m", motion_KO1, !motion_KO1);
        SET_MOTION(bodyMotions2[7], motion_KO1, "bos_blu2_ko2_a_m", 0, true);
        SET_MOTION(bodyMotions2[8], "DEMO", "dem_bs2a_blue2a_m", 0, true);

        SET_MOTION(gatlingMotions[0], "WAIT", "bos_blu2_taiki1_d_m", 0, true);
        SET_MOTION(gatlingMotions[1], "LEFT", "bos_blu2_shot1L_d_m", 0, true);
        SET_MOTION(gatlingMotions[2], "CENTER", "bos_blu2_shot1F_d_m", 0, true);
        SET_MOTION(gatlingMotions[3], "RIGHT", "bos_blu2_shot1R_d_m", 0, true);
        SET_MOTION(gatlingMotions[4], "Damage", "bos_blu2_yarare1_d_m", motion_Damage1, !motion_Damage1);
        SET_MOTION(gatlingMotions[5], motion_Damage1, "bos_blu2_yarare2_d_m", 0, true);
        SET_MOTION(gatlingMotions[6], "KO", "bos_blu2_ko1_d_m", motion_KO1, !motion_KO1);
        SET_MOTION(gatlingMotions[7], motion_KO1, "bos_blu2_ko2_d_m", 0, true);
        SET_MOTION(gatlingMotions[8], "DEMO", "dem_bs2a_blue2d_m", 0, true);

        SET_MOTION(gunMotions[0], motion_MOVE, "bos_blu_drive1_b_m", 0, true);
        SET_MOTION(gunMotions[1], "ShotF", "bos_blu_shot1F_b_m", motion_MOVE, !motion_MOVE);
        SET_MOTION(gunMotions[2], "ShotR", "bos_blu_shot1R_b_m", motion_MOVE, !motion_MOVE);
        SET_MOTION(gunMotions[3], "ShotL", "bos_blu_shot1L_b_m", motion_MOVE, !motion_MOVE);
        SET_MOTION(gunMotions[4], "ShotB", "bos_blu_shot1B_b_m", motion_MOVE, !motion_MOVE);
        SET_MOTION(gunMotions[5], "Dinamite", "bos_blu_baku1_b_m", 0, false);
        SET_MOTION(gunMotions[6], "DinamiteFront", "bos_blu_baku3_b_m", motion_DinamiteFront1, !motion_DinamiteFront1);
        SET_MOTION(gunMotions[7], motion_DinamiteFront1, "bos_blu_baku4_b_m", motion_MOVE, !motion_MOVE);
        SET_MOTION(gunMotions[8], "DinamiteBack", "bos_blu_baku2_b_m", motion_DinamiteBack1, !motion_DinamiteBack1);
        SET_MOTION(gunMotions[9], motion_DinamiteBack1, "bos_blu_baku4_b_m", motion_MOVE, !motion_MOVE);
        SET_MOTION(gunMotions[10], "Damage", "bos_blu_yarareM_b_m", motion_MOVE, !motion_MOVE);
        SET_MOTION(gunMotions[11], "DownS", "bos_blu_yarare1_b_m", motion_Down, !motion_Down);
        SET_MOTION(gunMotions[12], motion_Down, "bos_blu_yarare2_b_m", 0, false);
        SET_MOTION(gunMotions[13], "DownE", "bos_blu_yarare3_b_m", motion_MOVE, !motion_MOVE);
        SET_MOTION(gunMotions[14], "TiredS", "bos_blu_tired1_b_m", motion_Tired, !motion_Tired);
        SET_MOTION(gunMotions[15], motion_Tired, "bos_blu_tired2_b_m", 0, true);
        SET_MOTION(gunMotions[16], "TiredE", "bos_blu_tired3_b_m", motion_MOVE, !motion_MOVE);
        SET_MOTION(gunMotions[17], "Dash", "bos_blu_dush1_b_m", motion_Dash0, !motion_Dash0);
        SET_MOTION(gunMotions[18], motion_Dash0, "bos_blu_dush2_b_m", 0, true);
        SET_MOTION(gunMotions[19], "KO", "bos_blu_ko1_b_m", motion_KO1, !motion_KO1);
        SET_MOTION(gunMotions[20], motion_KO1, "bos_blu_ko2_b_m", 0, false);
        SET_MOTION(gunMotions[21], "Turn", "bos_blu_turn1_b_m", 0, true);
        SET_MOTION(gunMotions[22], "Ikaku", "bos_blu_ikaku1_b_m", motion_MOVE, !motion_MOVE);
        SET_MOTION(gunMotions[23], "Demo", "dem_bs2a_blue1b_m", 0, false);

        SET_MOTION(bikeMotions[0], motion_MOVE, "bos_blu_drive1_c_m", 0, true);
        SET_MOTION(bikeMotions[1], "ShotF", "bos_blu_drive1_c_m", motion_MOVE, !motion_MOVE);
        SET_MOTION(bikeMotions[2], "ShotR", "bos_blu_drive1_c_m", motion_MOVE, !motion_MOVE);
        SET_MOTION(bikeMotions[3], "ShotL", "bos_blu_drive1_c_m", motion_MOVE, !motion_MOVE);
        SET_MOTION(bikeMotions[4], "ShotB", "bos_blu_drive1_c_m", motion_MOVE, !motion_MOVE);
        SET_MOTION(bikeMotions[5], "Dinamite", "bos_blu_baku1_c_m", 0, false);
        SET_MOTION(bikeMotions[6], "DinamiteFront", "bos_blu_baku3_c_m", 0, false);
        SET_MOTION(bikeMotions[7], motion_DinamiteFront1, "bos_blu_baku4_c_m", motion_MOVE, !motion_MOVE);
        SET_MOTION(bikeMotions[8], "DinamiteBack", "bos_blu_baku2_c_m", 0, false);
        SET_MOTION(bikeMotions[9], motion_DinamiteBack1, "bos_blu_baku4_c_m", motion_MOVE, !motion_MOVE);
        SET_MOTION(bikeMotions[10], "Damage", "bos_blu_yarareM_c_m", motion_MOVE, !motion_MOVE);
        SET_MOTION(bikeMotions[11], "DownS", "bos_blu_yarare1_c_m", motion_Down, !motion_Down);
        SET_MOTION(bikeMotions[12], motion_Down, "bos_blu_yarare2_c_m", 0, false);
        SET_MOTION(bikeMotions[13], "DownE", "bos_blu_yarare3_c_m", motion_MOVE, !motion_MOVE);
        SET_MOTION(bikeMotions[14], "TiredS", "bos_blu_tired1_c_m", motion_Tired, !motion_Tired);
        SET_MOTION(bikeMotions[15], motion_Tired, "bos_blu_tired2_c_m", 0, true);
        SET_MOTION(bikeMotions[16], "TiredE", "bos_blu_tired3_c_m", motion_MOVE, !motion_MOVE);
        SET_MOTION(bikeMotions[17], "Dash", "bos_blu_dush1_c_m", motion_Dash0, !motion_Dash0);
        SET_MOTION(bikeMotions[18], motion_Dash0, "bos_blu_dush2_c_m", 0, true);
        SET_MOTION(bikeMotions[19], "KO", "bos_blu_ko1_c_m", 0, false);
        SET_MOTION(bikeMotions[20], "Turn", "bos_blu_turn1_c_m", 0, true);
        SET_MOTION(bikeMotions[21], "Ikaku", "bos_blu_ikaku1_c_m", motion_MOVE, !motion_MOVE);
        SET_MOTION(bikeMotions[22], "Demo", "dem_bs2a_blue1c_m", 0, false);
        s128 *directions = (s128 *)boss_BlueField_directions;
        directions[0] = m2c_ee_vec4_bits(0.0f, 0.0f, 1.0f, 0.0f);
        directions[1] = m2c_ee_vec4_bits(0.0f, 0.0f, -1.0f, 0.0f);
        directions[2] = m2c_ee_vec4_bits(1.0f, 0.0f, 0.0f, 0.0f);
        directions[3] = m2c_ee_vec4_bits(-1.0f, 0.0f, 0.0f, 0.0f);
    }
}

void boss_Blue_initTablesAtStart()
{
    boss_Blue_initTables(1, 0xFFFF);
}

/* ---- the manager ---- */

}

boss_ManagerBlue::~boss_ManagerBlue() throw() {}

extern "C" {

}

/* ---- the manager of the enemies ---- */

/* What query("generator") returns for a generator of enemies. */
struct EnemyGenerator {
    virtual void virtual_00();
    virtual void virtual_04();
    virtual void virtual_08();
    virtual void virtual_0C();
    virtual void create(s32 count);                     /* 0x10 */
    virtual void setListener(boss_EnemyListener *);     /* 0x14 */
};

/* What query("enemy") returns for an enemy. */
struct EnemyPart {
    virtual void virtual_00();
    virtual void virtual_04();
    virtual void virtual_08();
    virtual void virtual_0C();
    virtual void virtual_10();
    virtual void virtual_14();
    virtual void virtual_18();
    virtual void virtual_1C();
    virtual void disappear(s32);                        /* 0x20 */
};

/* matching device: without the question whether self is 0, which a conversion to the second base class asks */
static inline boss_EnemyListener *listener(boss_EnemyManagerBlue *self)
{
    return (boss_EnemyListener *)((u8 *)self + 0x124);
}

extern "C" {

void boss_EnemyManagerBlue_construct(boss_EnemyManagerBlue *self)
{
    u128 zero = splat(0.0f);
    simd::Octaword name = Octaword_fromText("EnemyManager");
    boss_bossBase_construct_base(self, (const Name *)&name, zero, ENTITY_BOSS);
    *(const void ***)self = boss_EnemyManagerBlue_vtable;
    *(const void ***)listener(self) = boss_EnemyManagerBlue_vtable + 19;
    EntityHandle *enemy;
    EntityHandle *generator = self->generator;
    s32 i = 7;
    do {
        generator->entity = 0;
        i--;
        generator++;
    } while (i != -1);
    enemy = self->enemy;
    i = 15;
    do {
        enemy->entity = 0;
        i--;
        enemy++;
    } while (i != -1);
    boss_BlueParam *param = readParam();
    self->angleLimit = param->angleLimit;
    self->enemyMax = param->EnemyMax;
    self->angleLimit2 = param->angleLimit2;
    self->genintervalTime = param->genintervalTime;
    self->outerTime = param->outerTime;
    self->interval = param->interval;
    self->nearLimit = param->nearLimit;
    self->time = 0.0f;
    boss_EnemyManagerBlue_findGenerators(self);
}

static const Name16 generatorPart = { "generator" };

/* Takes hold of the eight generators of the stage and asks them to report each enemy. */
void boss_EnemyManagerBlue_findGenerators(boss_EnemyManagerBlue *self)
{
    char text[0x80] __attribute__((aligned(16)));
    f32 *unseenTime;
    EntityHandle *enemy;
    s32 count;
    EntityHandle *handle = self->generator;
    f32 *delay = self->generatorDelay;
    s32 i = 0;
    do {
        sprintf(text, "enemy_generator%d", i);
        simd::Octaword name = Octaword_fromText(text);
        i++;
        EntityHandle_assign(handle, entities_find(&name));
        *delay = 0.0f;
        EnemyGenerator *generator = (EnemyGenerator *)EntityHandle_get(handle)->query(generatorPart.q);
        handle++;
        delay++;
        generator->setListener(listener(self));
    } while (i < 8);
    unseenTime = self->unseenTime;
    count = 15;
    enemy = self->enemy;
    do {
        EntityHandle_assign(enemy, 0);
        enemy++;
        *unseenTime = 0.0f;
        count--;
        unseenTime++;
    } while (count >= 0);
}

}

/* ---- the constructors of Blue ---- */

/* The three numbers of boss_Blue::fade at the beginning. */
struct EmptyFade {
    const void *vtable;
    s32 value, time, target, rate;

    EmptyFade() : vtable(boss_FloatSlide_vtable), value(0), time(0), target(0), rate(0) {}
};

struct EmptyFades {
    EmptyFade fade[3];
};

extern "C" {

/* Adds a part that moves with each frame. */
static inline void addPart(boss_Blue *self, void *part)
{
    boss_Part **parts = self->parts.part;
    s32 count = self->parts.count;
    parts[count] = (boss_Part *)part;
    self->parts.count = count + 1;
}

/*
 * Blue on his motorcycle. The energy is the one stored under "blueHP", or blueHPMax if nothing is stored. When the fight begins
 * anew it is raised to at least 30 percent. The part of it that is left chooses the next threshold: below duel0, duel1 or duel2
 * he gets off, after that not again.
 */
void boss_Blue_construct(boss_Blue *self)
{
#ifndef VERSION_SCPS_15096
    *(const void ***)static_cast<boss_MonkeyPart *>(self) = boss_MonkeyPart_vtable;
    *(const void ***)playerListener(self) = boss_PlayerListener_vtable;
    *(const void ***)damageListener(self) = boss_DamageListener_vtable;
#endif
    boss_bossBase_construct_named((boss_bossBase *)((u8 *)self + BASE), Octaword_fromText("Blue"), vector(0, 0, 0, 0), ENTITY_BOSS);
    setTables(self);
    boss_DemoEvent_construct(&self->demoCamera);
    boss_Lamp_construct(&self->lamp);
    boss_Effect_construct(&self->exhaustLeft);
    boss_Effect_construct(&self->exhaustRight);
    boss_Effect_construct(&self->driveSmoke);
    boss_Effect_construct(&self->dashSmoke);
    boss_Effect_construct(&self->muzzleFlash);
    boss_Effect_construct(&self->shell1);
    boss_Effect_construct(&self->fallDust);
    boss_Effect_construct(&self->defeatEffect);
    boss_Effect_construct(&self->shell);
    boss_Effect_construct(&self->threatEffect);
    boss_Effect_construct(&self->counterStart);
    boss_Effect_construct(&self->unnamedEffect);
    boss_Attachment_construct_base(&self->ramShake);
    self->ramShake.vtable = boss_CameraShake_vtable;
    boss_Sound_construct(&self->voiceGunman);
    boss_Sound_construct(&self->voiceSaigo);
    boss_Sound_construct(&self->voiceKizuwo);
    boss_Sound_construct(&self->voiceZyukka);
    boss_Sound_construct(&self->voiceSora);
    boss_Sound_construct(&self->voiceMoratta);
    boss_Sound_construct(&self->voiceKurae);
    boss_Sound_construct(&self->voiceUgokuna);
    boss_Sound_construct(&self->voiceHissatsu);
    boss_Sound_construct(&self->voiceKu);
    boss_Sound_construct(&self->voiceGuwa);
    boss_Sound_construct(&self->voiceShimatta);
    boss_Sound_construct(&self->voiceYaruna);
    boss_Sound_construct(&self->voiceGecchu);
    boss_Sound_construct(&self->driveSound);
    boss_Sound_construct(&self->dashSound);
    boss_Sound_construct(&self->gunshotSound);
    boss_Sound_construct(&self->reloadSound);
    boss_Sound_construct(&self->throwSound);
    boss_Sound_construct(&self->fallSound);
    boss_Sound_construct(&self->rockSound);
    boss_Sound_construct(&self->counterSound);
    boss_Sound_construct(&self->brakeSound);
    new ((void *)self->fade) EmptyFades;
    boss_KnockBack_construct(&self->knockBack);
    self->energy.vtable = boss_Energy_vtable;
    {
        f32 zero = 0;
        self->energy.value = zero;
        self->energy.maximum = zero;
        self->energy.before = zero;
    }
    self->energy.active = false;
    self->energy.name = 0;
    (u128 &)self->flash.color = 0;
    self->flash.keys = 0;
    self->flash.loops = 1;
    self->flash.strength = 1;
    self->flash.speed = 1;
    self->flash.index = 0;
    self->flash.frame = 0;
    self->flash.model = 0;
    self->flash.vtable = boss_ColorFlash_vtable;
    boss_HitReaction_construct(&self->damage);
    boss_VectorFade_construct(&self->fall);
    boss_HitHistory_construct(&self->hits);
    self->hitTable = findDamageReceiver(Octaword_fromText("boss2"));
    boss_PlayerEnergy_construct(&self->playerEnergy);
    Matrix_construct(&self->way.basis[0]);
    Matrix_construct(&self->way.basis[1]);
    boss_Blue_readParameters(self);
    self->unknown_79 = true;
    self->entersShapes = true;
    addPart(self, &self->fade[DRIVE_SMOKE]);
    addPart(self, &self->fade[DASH_SMOKE]);
    addPart(self, &self->fade[2]);
    addPart(self, &self->knockBack);
    addPart(self, &self->energy);
    addPart(self, &self->fall);

    boss_Puppet *model = (boss_Puppet *)::operator new(sizeof(boss_Puppet));
    boss_Puppet_construct(model, base(self), Octaword_fromText("bos_blu_body_m"), boss_Blue_bodyMotions, 24);
    body(self) = model;
    boss_Puppet_play(model, "MOVE");
    Puppet_createSimulations(body(self));
    body(self)->visible = false;
    self->flash.model = boss_Puppet_getModel(body(self));

    boss_Puppet *gun = (boss_Puppet *)::operator new(sizeof(boss_Puppet));
    boss_Puppet_construct(gun, base(self), Octaword_fromText("bos_blu_gun_m"), boss_Blue_gunMotions, 24);
    self->gun = gun;
    boss_Puppet_play(gun, "MOVE");
    self->gun->visible = false;

    boss_Puppet *bike = (boss_Puppet *)::operator new(sizeof(boss_Puppet));
    boss_Puppet_construct(bike, base(self), Octaword_fromText("bos_blu_bike_m"), boss_Blue_bikeMotions, 23);
    self->bike = bike;
    boss_Puppet_play(bike, "MOVE");
    self->bike->unknown_AD = true;
    self->bike->visible = true;
    Puppet_setShadowMark(self->bike, Octaword_fromText("mark_blu_bike_center"));
    self->bike->unknown_B0 = 12.0f;
    self->bike->unknown_B4 = 200.0f;
    Puppet_addShapes(body(self), Octaword_fromText("col_blu_body_m"));
    Puppet_addShapes(self->gun, Octaword_fromText("col_blu_gun_m"));
    Puppet_addShapes(self->bike, Octaword_fromText("col_blu_bike_m"));
    boss_Energy_init(&self->energy, "blueHP", !boss_Blue_isNewFight, self->blueHPMax);
    boss_Blue_isNewFight = false;

    /* matching device: the number stands before the branches, so that it gets its register late */
    f32 depth = 230;
    f32 energy = energyRatio(self);
    if (self->duel[0] < energy) {
        self->duelThreshold = self->duel[0];
        boss_Blue_duelNumber = 0;
    } else if (self->duel[1] < energy) {
        self->duelThreshold = self->duel[1];
        boss_Blue_duelNumber = 1;
    } else if (self->duel[2] < energy) {
        self->duelThreshold = self->duel[2];
        boss_Blue_duelNumber = 2;
    } else {
        self->duelThreshold = -1;
    }
    boss_Energy_addToDebugMenu(&self->energy, base(self), &self->debugMenus);

    u128 start, end, middle;
    {
        /* matching device: shared constants, and stores in this order for the schedule of retail */
        f32 zero = 0, one = 1;
        start = vector(zero, zero, depth, zero);
        end = add(start, vector(zero, zero, -100, zero));
        middle = add(start, vector(zero, zero, -200, zero));
        bits(self->roadPosition) = start;
        bits(self->fall.value) = vector(zero, zero, zero, zero);
        bits(self->netOffset) = vector(zero, zero, zero, zero);
        bits(self->sway) = vector(zero, zero, zero, zero);
        bits(self->slide) = vector(zero, zero, zero, zero);
        bits(self->wayOut) = vector(zero, zero, -1, zero);
        self->swayAngle = zero;
        bits(self->push) = vector(zero, zero, zero, zero);
        bits(self->nextWay) = vector(zero, zero, -1, zero);
        self->fall.time = zero;
        self->targetSpeed = one;
        bits(self->direction) = vector(zero, zero, -1, zero);
        self->speed = one;
    }
    {
        UnfilledCurve curve;
        Curve_setThreePoints((boss_Curve *)&curve, start, end, middle, 0);
        (UnfilledCurve &)self->way = curve;
    }
    f32 zero = 0;
    u128 position = vector(zero, zero, 300, zero);
    bits(self->roadPosition) = position;
    self->counterTimeRuns = false;
    self->unknown_2168 = zero;
    self->unknown_2148 = zero;
    bits(self->origin) = add(add(position, (u128)(VuWords &)self->sway), bits(self->slide));
    self->dynamite = Octaword_fromText("");
    boss_Blue_attachEffects(self);
    boss_HitReaction_setFlinches(&self->damage, 1);
    boss_HitReaction_setAddsUp(&self->damage, 1);
    self->ramPause = zero;
    self->ramSerial = nextHitSerial();
    boss_bossBase_setState(base(self), BLUE_MOVE, true);
    self->motionCamera = 0;
    self->inDemo = false;
    boss_Lamp_init(&self->lamp, base(self), body(self));
    boss_Attachment_start(&self->voiceGunman);
    boss_setEnemiesAllowed(1);
}

/* Blue on foot. He stands at (0, 0, 800) and looks to the middle of the stage. */
void boss_Blue2_construct(boss_Blue2 *self, boss_Stream *stream)
{
    f32 zero = 0;

    boss_bossBase_construct_named(self, Octaword_fromText("Blue2"), m2c_ee_vec4_bits(zero, zero, zero, zero), ENTITY_BOSS);
    setTables(self);
    boss_DemoEvent_construct(&self->demoCamera);
    boss_Lamp_construct(&self->lamp);
    boss_Effect_construct(&self->muzzleFlash);
    boss_Effect_construct(&self->defeatEffect);
    boss_Sound_construct(&self->voiceKiken);
    boss_Sound_construct(&self->voiceSaigo);
    boss_Sound_construct(&self->voiceKizuwo);
    boss_Sound_construct(&self->voiceZyukka);
    boss_Sound_construct(&self->voiceKurae);
    boss_Sound_construct(&self->voiceZikanda);
    boss_Sound_construct(&self->voiceGecchu);
    boss_Sound_construct(&self->gatlingSound);
    boss_Sound_construct(&self->gatlingEndSound);
    (s128 &)self->flash.color = 0;
    self->flash.keys = 0;
    self->flash.loops = 1;
    self->flash.strength = 1;
    self->flash.speed = 1;
    self->flash.index = 0;
    self->flash.frame = 0;
    self->flash.model = 0;
    self->flash.vtable = boss_ColorFlash_vtable;
    self->energy.vtable = boss_Energy_vtable;
    self->energy.value = zero;
    self->energy.maximum = zero;
    self->energy.before = zero;
    self->energy.active = false;
    self->energy.name = 0;
    boss_HitHistory_construct(&self->hits);
    boss_PlayerEnergy_construct(&self->playerEnergy);
    boss_HitReaction_construct(&self->damage);
    boss_BlueParam *param = readParam();
    self->blueHPMax = param->blueHPMax;
    self->duelInterval[0] = param->duelInterval0;
    self->duelInterval[1] = param->duelInterval1;
    self->duelInterval[2] = param->duelInterval2;
    self->duelTimeMax = param->duelTime;
    boss_Effect_init(&self->muzzleFlash, self, "fx_bs2_mazl2_m", 0, 16);
    boss_Effect_init(&self->defeatEffect, self, "fx_bs2_ko_m", 1, 1);
    boss_Sound_init(&self->voiceKiken, self, "blu_vo_kiken", 1);
    boss_Sound_init(&self->voiceSaigo, self, "blu_vo_saigo", 1);
    boss_Sound_init(&self->voiceKizuwo, self, "blu_vo_kizuwo", 1);
    boss_Sound_init(&self->voiceZyukka, self, "blu_vo_zyukka", 1);
    boss_Sound_init(&self->voiceKurae, self, "blu_vo_kurae", 1);
    boss_Sound_init(&self->voiceZikanda, self, "blu_vo_zikanda", 1);
    boss_Sound_init(&self->voiceGecchu, self, "blu_vo_gecchu", 1);
    boss_Sound_init(&self->gatlingSound, self, "blu_Ggun_shot_LP", 0);
    boss_Sound_init(&self->gatlingEndSound, self, "blu_Ggun_stop", 0);
    s128 position = m2c_ee_vec4_bits(zero, zero, 800, zero);
    s128 forward = m2c_ee_vec4_bits(zero, zero, -1, zero);
    boss_PartList *parts = &self->parts;
    parts->part[parts->count] = (boss_Part *)&self->energy;
    parts->count++;
    (s128 &)self->origin = position;
    (s128 &)self->direction = forward;
    self->voiceZyukka.unknown_7B = true;
    boss_Puppet *model = (boss_Puppet *)::operator new(sizeof(boss_Puppet));
    boss_Puppet_construct(model, self, Octaword_fromText("bos_blu_body_m"), boss_Blue2_bodyMotions, 9);
    body(self) = model;
    Puppet_createSimulations(model);
    Puppet_addShapes(body(self), Octaword_fromText("col_blu_body_m"));
    self->flash.model = boss_Puppet_getModel(body(self));
    boss_Puppet *gatling = (boss_Puppet *)::operator new(sizeof(boss_Puppet));
    boss_Puppet_construct(gatling, self, Octaword_fromText("bos_blu_gatring_m"), boss_Blue2_gatlingMotions, 9);
    self->gatling = gatling;
    Puppet_addCollision(self->gatling, Octaword_fromText("col_blu_gatring_m"));
    Puppet_addShapes(self->gatling, Octaword_fromText("col_blu_gatring_m"));
    boss_Puppet_play(body(self), "WAIT");
    boss_Puppet_play(self->gatling, "WAIT");
    u128 middle = add(boss_getPlayerPosition(), bits(self->origin));
    bits(self->aim) = scaled(middle, 0.5f);
    boss_switchCamera("Duel", zero);
    boss_bossBase_setState(self, BLUE2_DEMO, true);
    boss_Energy_init(&self->energy, "blueHP", 1, self->blueHPMax);
    boss_Energy_addToDebugMenu(&self->energy, self, &self->debugMenus);
    self->aimWeight = zero;
    self->unknown_79 = true;
    self->entersShapes = true;
    self->motionCamera = 0;
    boss_Lamp_init(&self->lamp, self, body(self));
    self->stream = stream;
}

}

/* ---- the crates ---- */

/* A name of a BreakableEntity that is set to nothing. */
struct SettingsName {
    u128 lo, hi;

    void clear() { lo = 0; hi = 0; }
};

/* matching device: a name that is written as characters too, which keeps its order with the numbers beside it */
union SettingsWord {
    char text[16];
    u128 q;
};

struct SettingsKey {
    SettingsWord lo, hi;

    SettingsKey() { lo.q = 0; hi.q = 0; }
};

/* What a BreakableEntity is made from: the same as BreakableEntitySettings in game/entity/BreakableEntity.h. The names come from
 * the texts that script_new_ent_Breakable looks for. */
struct CrateSettings {
    SettingsWord tag[2];            /* 0x000 */
    simd::Octaword name;            /* 0x020 */
    simd::Octaword model;           /* 0x040 */
    simd::Octaword place;           /* 0x060 */
    SettingsName animation;         /* 0x080 */
    simd::Octaword brokenAnimation; /* 0x0A0 */
    SettingsName brokenEffect;      /* 0x0C0 */
    SettingsName brokenEffect2;     /* 0x0E0 */
    u8 pad100[0x40];
    simd::Octaword pieceModel[3];   /* 0x140 */
    SettingsName part;              /* 0x1A0: "none" */
    u8 pad1C0[0x20];
    SettingsName unknown_1E0, unknown_200;
    SettingsName target;            /* 0x220 */
    s32 pieces;                     /* 0x240 */
    f32 shake;                      /* 0x244 */
    bool unknown_248, unknown_249, unknown_24A, unknown_24B;
    s32 life;                       /* 0x24C */
    f32 swing;                      /* 0x250 */
    u8 pad254[0xC];
    SettingsName unknown_260;
    SettingsName parent;            /* 0x280 */
    SettingsName parentPoint;       /* 0x2A0 */
    bool vehicleOnly;               /* 0x2C0 */
    u8 pad2C1[0xF];
    SettingsName unknown_2D0;
    SettingsName event;             /* 0x2F0 */
    f32 points;                     /* 0x310 */
    u8 pad314[0xC];
    SettingsName section;           /* 0x320 */
    SettingsName sound;             /* 0x340 */
};

extern "C" {

void BreakableEntitySettings_construct(CrateSettings *self);

void boss_CrateRestorer_delete(const void **self)
{
    *self = boss_PlaceVisitor_vtable;
    _ZdlPv(self);
}

void boss_CrateRestorer_destruct(const void **self)
{
    *self = boss_PlaceVisitor_vtable;
}

/* Whether a name begins with a pattern of up to 16 characters. */
static inline s32 beginsWith(u128 name, u128 pattern)
{
    u128 used = zeroBytes(zeroBytes(pattern));
    u128 value;
    /* matching device: the two steps as assembler, so that the pattern is loaded first and holds the result */
    asm("pand %0,%1,%2" : "=r"(value) : "r"(name), "r"(used));
    asm("pceqw %0,%1,%0" : "+r"(pattern) : "r"(value));
    return allSetNot(pattern);
}

#define SET_NAME(field, text) (Octaword_fromTextTo(&part, text), (simd::Octaword &)(field) = part)

/* Called for each place of the stage when Blue begins to fight on foot: a place whose name begins with "hako" (box) and
 * that has no object gets a new crate. */
void boss_CrateRestorer_visit(void *, const simd::Octaword &place)
{
    static const Name16 box = { "hako" };
    if (beginsWith(place.lo, box.q) && !entities_find(&place)) {
        CrateSettings settings;
        simd::Octaword part;
        BreakableEntitySettings_construct(&settings);
        SET_NAME(settings.model, "boss2_a_block3");
        settings.place = place;
        settings.pieces = 12;
        SET_NAME(settings.unknown_260, "");
        SET_NAME(settings.brokenEffect, "fx_bs2_block_m");
        SET_NAME(settings.pieceModel[0], "boss2_a_block_piece1");
        SET_NAME(settings.pieceModel[1], "boss2_a_block_piece2");
        SET_NAME(settings.pieceModel[2], "boss2_a_block_piece3");
        SET_NAME(settings.sound, "blu_box_hit");
        SET_NAME(settings.animation, "");
        SET_NAME(settings.brokenAnimation, "");
        settings.life = 250;
        BreakableEntity_create(&settings);
    }
}

#undef SET_NAME

}

/* ---- parts of a boss ---- */

/* An empty hit of the history. It takes a serial number that no other hit has. */
struct EmptyHit {
    u128 direction, position;
    s32 power;
    u128 kind;
    s64 serial;

    EmptyHit()
    {
        power = 0;
        direction = 0;
        position = 0;
        kind = 0;
        serial = nextHitSerial();
    }
};

struct EmptyHistory {
    EmptyHit entry[8];
    s32 next;

    EmptyHistory() { next = 0; }
};

extern "C" {

void boss_HitHistory_construct(boss_HitHistory *self)
{
    new (self) EmptyHistory;
}

void boss_PlaceVisitor_destruct(const void **self)
{
    *self = boss_PlaceVisitor_vtable;
}

void boss_PlaceVisitor_delete(const void **self)
{
    *self = boss_PlaceVisitor_vtable;
    _ZdlPv(self);
}

void boss_ColorFlash_destruct(boss_ColorFlash *self) throw()
{
    self->vtable = boss_ColorFlashBase_vtable;
}

void boss_ColorFlash_delete(boss_ColorFlash *self)
{
    self->vtable = boss_ColorFlashBase_vtable;
    _ZdlPv(self);
}

/* The defaults of a breakable object. */
void BreakableEntitySettings_construct(CrateSettings *self)
{
    self->unknown_249 = false;
    self->life = 6;
    self->tag[0].q = 0;
    self->tag[1].q = 0;
    self->shake = 6.0f;
    SettingsKey none;
    self->target.clear();
    Octaword_fromTextTo((simd::Octaword *)&none, "none");
    self->unknown_248 = false;
    self->part.lo = *(const u128 *)&none.lo;
    self->part.hi = *(const u128 *)&none.hi;
    self->unknown_1E0.clear();
    self->pieces = 5;
    self->unknown_200.clear();
    self->animation.clear();
    self->parentPoint.lo = 0;
    self->swing = 0.2f;
    self->parentPoint.hi = 0;
    self->parent.lo = 0;
    self->points = 3.0f;
    self->parent.hi = 0;
    self->unknown_260.clear();
    self->brokenEffect2.clear();
    self->brokenEffect.clear();
    self->event.clear();
    self->unknown_2D0.clear();
    self->unknown_24A = false;
    self->unknown_24B = false;
    self->vehicleOnly = false;
    self->section.clear();
    self->sound.clear();
}

void boss_VectorFade_construct(boss_VectorFade *self)
{
    u128 origin = splat(0.0f);
    self->vtable = boss_VectorSlide_vtable;
    bits(self->value) = origin;
    self->time = 0.0f;
    bits(self->target) = origin;
    bits(self->rate) = origin;
}

}

/* The matrix that changes nothing. */
struct UnitMatrix {
    VuWords x, y, z, w;

    UnitMatrix() { Matrix_construct(this); }
    UnitMatrix(const UnitMatrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

/* matching device: always_inline, the body is above the limit of the compiler */
static inline __attribute__((always_inline)) UnitMatrix unitMatrix()
{
    UnitMatrix m;
    VuDoublewords zero = (VuDoublewords)(__int128_t)0;
    VuDoublewords w = __builtin_mips5900_pcpyud(zero, (VuDoublewords)__builtin_mips5900_prot3w((VuWords)vuUnitW));
    VuDoublewords y = __builtin_mips5900_pcpyud(w, zero);
    VuWords x = __builtin_mips5900_prot3w((VuWords)y);
    VuWords z = __builtin_mips5900_prot3w(x);
    m.w = (VuWords)w;
    m.x = x;
    m.y = (VuWords)y;
    m.z = z;
    return UnitMatrix(m);
}

static inline VuWords splatWords(s32 x)
{
    VuWords pair;
    asm("ppacw %0,%1,%2" : "=r"(pair) : "r"(x), "r"(x));
    return __builtin_mips5900_ppacw(pair, pair);
}

/* matching device: the table is written by a base class, before the members */
struct EmptyKnockBackBase {
    const void *vtable;

    EmptyKnockBackBase() : vtable(boss_Push_vtable) {}
};

struct EmptyKnockBack : EmptyKnockBackBase {
    s32 time;
    VuWords direction, velocity;
    UnitMatrix matrix;
    s32 strength;

    EmptyKnockBack()
    {
        time = 0;
        s32 zero = *(volatile s32 *)&time; /* matching device: read the zero back */
        direction = splatWords(zero);
        velocity = splatWords(zero);
        UnitMatrix unit = unitMatrix();
        matrix.x = unit.x;
        matrix.y = unit.y;
        matrix.z = unit.z;
        matrix.w = unit.w;
        strength = zero;
    }
};

extern "C" {

void boss_KnockBack_construct(boss_KnockBack *self)
{
    new (self) EmptyKnockBack;
}

/* The base classes of the listeners: messages that nobody wants. */
void boss_DamageListener_onHit(boss_DamageListener *) {}
void boss_DamageListener_onDamage(boss_DamageListener *) {}
void boss_DamageListener_onReaction08(boss_DamageListener *) {}
void boss_DamageListener_onSmallDamage(boss_DamageListener *) {}
void boss_DamageListener_onReaction10(boss_DamageListener *) {}
void boss_DamageListener_onBigDamage(boss_DamageListener *) {}
void boss_DamageListener_onKnockBack(boss_DamageListener *) {}
void boss_PlayerListener_onPlayerHurt(boss_PlayerListener *) {}
void boss_PlayerListener_onPlayerDead(boss_PlayerListener *) {}

}

/* ---- the manager of the enemies: its frame ---- */

extern "C" {

const char *boss_EnemyManagerBlue_getStateName(boss_EnemyManagerBlue *, s32 state)
{
    if (state <= 0)
        return boss_EnemyManagerBlue_stateNames[state];
    return 0;
}

/* matching device: the loop with goto, as the compiler writes the destructor of an array. */
#define DESTROY_HANDLES(handles, count, next)        \
    if ((handles) != 0) {                            \
        EntityHandle *handle = (handles) + (count);  \
    next:                                            \
        if ((handles) != handle) {                   \
            handle--;                                \
            EntityHandle_destruct(handle);           \
            goto next;                               \
        }                                            \
    }

static inline void destroyEnemyManager(boss_EnemyManagerBlue *self) __attribute__((always_inline));
static inline void destroyEnemyManager(boss_EnemyManagerBlue *self)
{
    *(const void ***)self = boss_EnemyManagerBlue_vtable;
    *(const void ***)listener(self) = boss_EnemyManagerBlue_vtable + 19;
    DESTROY_HANDLES(self->enemy, 16, nextEnemy)
    DESTROY_HANDLES(self->generator, 8, nextGenerator)
    destructBase(self);
}

void boss_EnemyManagerBlue_destruct(boss_EnemyManagerBlue *self)
{
    destroyEnemyManager(self);
}

void boss_EnemyManagerBlue_delete(boss_EnemyManagerBlue *self)
{
    destroyEnemyManager(self);
    _ZdlPv(self);
}

void boss_EnemyManagerBlue_removeUnseenEnemies(boss_EnemyManagerBlue *self);
void boss_EnemyManagerBlue_updateDelays(boss_EnemyManagerBlue *self);
bool boss_EnemyManagerBlue_generateEnemy(boss_EnemyManagerBlue *self);
Entity *boss_EnemyManagerBlue_chooseGenerator(boss_EnemyManagerBlue *self);
void boss_EnemyManagerBlue_setDelay(boss_EnemyManagerBlue *self, Entity *generator, f32 seconds);

/* Tries to create an enemy each genintervalTime seconds. While boss_setEnemiesAllowed has switched the enemies off (in the demos) it
 * only forgets them. */
void boss_EnemyManagerBlue_doUpdate(boss_EnemyManagerBlue *self)
{
    if (!boss_areEnemiesAllowed()) {
        EntityHandle *handle = self->enemy;
        s32 i = 0;
        do {
            EntityHandle_assign(handle, 0);
            i++;
            handle++;
        } while (i < 16);
        return;
    }
    self->time += self->frameTime;
    if (self->genintervalTime <= self->time) {
        boss_EnemyManagerBlue_generateEnemy(self);
        self->time = 0.0f;
    }
    boss_EnemyManagerBlue_updateDelays(self);
    boss_EnemyManagerBlue_removeUnseenEnemies(self);
}

/* A generator has created an enemy: keeps it in the first free place. */
void boss_EnemyManagerBlue_onEnemyCreated(boss_EnemyManagerBlue *self, s32, Entity *enemy)
{
    EntityHandle *handle = self->enemy;
    s32 i = 15;
    do {
        if (!EntityHandle_isValid(handle)) {
            EntityHandle_assign(handle, enemy);
            return;
        }
        i--;
        handle++;
    } while (i >= 0);
}

void boss_EnemyManagerBlue_onEnemyCreated_thunk(u8 *listener, s32 generator, Entity *enemy)
{
    boss_EnemyManagerBlue_onEnemyCreated((boss_EnemyManagerBlue *)(listener - 0x124), generator, enemy);
}

/* Enemies more than angleLimit2 away from the direction of the view for outerTime seconds disappear. The seconds are added up:
 * they do not begin at 0 again when the enemy comes back into the view. */
void boss_EnemyManagerBlue_removeUnseenEnemies(boss_EnemyManagerBlue *input)
{
    static const Name16 enemyPart = { "enemy" };
    static const Name16 cameraBase1 = { "base" };
    /* matching device: form both pointers from the object in s3 before the first call */
    register boss_EnemyManagerBlue *self asm("s3") = input;
    EntityHandle *handle = self->enemy;
    f32 *cursor = (f32 *)self;
    WorldMatrix player;
    Matrix_construct(&player);
    getPlayer()->getMatrix(cameraBase1.q, (Matrix *)&player);
    /* matching device: hold the direction in s4 through the loop */
    register u128 view asm("s4") = boss_getViewDirection();
    s32 i = 15;
    do {
        f32 &unseen = cursor[0x208 / 4];    /* unseenTime */
        if (EntityHandle_isValid(handle)) {
            u128 position = bits(EntityHandle_get(handle)->position);
            f32 angle = boss_getAngleBetween(view, boss_getDirection(boss_getCameraPosition(), position));
            if (angle < -self->angleLimit2 || self->angleLimit2 < angle) {
                f32 time = unseen + self->frameTime;
                f32 limit = self->outerTime;
                unseen = time;
                if (limit <= time) {
                    EnemyPart *enemy = (EnemyPart *)EntityHandle_get(handle)->query(enemyPart.q);
                    enemy->disappear(1);
                    EntityHandle_assign(handle, 0);
                }
            }
        } else {
            unseen = 0;
        }
        cursor++;
        ++handle;
    } while (--i >= 0);
}

void boss_EnemyManagerBlue_updateDelays(boss_EnemyManagerBlue *self)
{
    s32 i = 7;
    f32 *cursor = (f32 *)self;
    do {
        f32 delay = cursor[0x168 / 4];      /* generatorDelay */
        i--;
        if (delay > 0.0f)
            cursor[0x168 / 4] = delay - self->frameTime;
        cursor++;
    } while (i >= 0);
}

/* One enemy more, if fewer than enemyMax are alive and a generator is ready where the player looks. */
bool boss_EnemyManagerBlue_generateEnemy(boss_EnemyManagerBlue *self)
{
    if (!(enemy_getCount(self) < self->enemyMax))
        return false;
    Entity *generator = boss_EnemyManagerBlue_chooseGenerator(self);
    if (generator == 0)
        return false;
    ((EnemyGenerator *)generator->query(generatorPart.q))->create(1);
    boss_EnemyManagerBlue_setDelay(self, generator, self->interval);
    return true;
}

/* The generator nearest to the camera of those that are ready, not nearer than nearLimit and within angleLimit of the
 * direction of the view; 0 if there is none. */
Entity *boss_EnemyManagerBlue_chooseGenerator(boss_EnemyManagerBlue *self)
{
    static const Name16 cameraBase2 = { "base" };
    WorldMatrix player;
    Matrix_construct(&player);
    getPlayer()->getMatrix(cameraBase2.q, (Matrix *)&player);
    u128 view = boss_getViewDirection();
    f32 nearest = 3.4028235e38f;
    Entity *result = 0;
    for (s32 i = 0; i < 8; ++i) {
        if (self->generatorDelay[i] > 0.0f)
            continue;
        EntityHandle *handle = &self->generator[i];
        u128 camera = boss_getCameraPosition();
        f32 distance = length(sub(camera, bits(EntityHandle_get(handle)->position)));
        if (nearest < distance || distance < self->nearLimit)
            continue;
        u128 position = bits(EntityHandle_get(handle)->position);
        f32 angle = boss_getAngleBetween(view, boss_getDirection(boss_getCameraPosition(), position));
        if (-self->angleLimit < angle && angle < self->angleLimit) {
            nearest = distance;
            result = handle->entity;
        }
    }
    return result;
}

}

/* ---- Blue on his motorcycle: the virtual functions ---- */

extern "C" {

/* Gives the effects and sounds their names. The smoke, the exhaust and the voice of the first sentence begin at once. */
void boss_Blue_attachEffects(boss_Blue *self)
{
    boss_bossBase *owner = base(self);
    boss_Effect_init(&self->exhaustLeft, owner, "fx_bs2_maffler_m", 0, 0x10);
    boss_Effect_init(&self->exhaustRight, owner, "fx_bs2_maffler_m", 0, 0x10);
    boss_Attachment_start(&self->exhaustLeft);
    boss_Attachment_start(&self->exhaustRight);
    boss_Effect_init(&self->driveSmoke, owner, "fx_bs2_smoke1_m", 0, 0x50);
    boss_Effect_init(&self->dashSmoke, owner, "fx_bs2_smoke2_m", 0, 0x50);
    boss_Effect_init(&self->threatEffect, owner, "fx_bs2_ikaku_m", 0, 0x50);
    boss_Attachment_start(&self->driveSmoke);
    boss_Attachment_start(&self->dashSmoke);
    boss_Effect_setUniformScale(&self->driveSmoke, 0.0f);
    boss_Effect_setUniformScale(&self->dashSmoke, 0.0f);

    boss_Effect_init(&self->counterStart, owner, "fx_zak_Kill2", 1, 0x10);
    boss_Effect_init(&self->muzzleFlash, owner, "fx_bs2_mazl_m", 0, 0x10);
    boss_Effect_init(&self->shell, owner, "fx_bs2_yakkyo_m", 0, 0x10);
    boss_Effect_init(&self->shell1, owner, "fx_bs2_yakkyo_m", 1, 1);
    boss_Effect_init(&self->defeatEffect, owner, "fx_bs2_ko_m", 1, 1);
    boss_Effect_init(&self->fallDust, owner, "fx_bs2_taore1_m", 1, 1);
    self->fade[DRIVE_SMOKE].value = 0.0f;
    self->fade[DRIVE_SMOKE].time = 0.0f;
    self->fade[DASH_SMOKE].value = 0.0f;
    self->fade[DASH_SMOKE].time = 0.0f;
    self->fade[2].value = 0.0f;
    self->fade[2].time = 0.0f;
    boss_Sound_init(&self->voiceGunman, owner, "blu_vo_gunman", 1);
    boss_Sound_init(&self->voiceSaigo, owner, "blu_vo_saigo", 1);
    boss_Sound_init(&self->voiceKizuwo, owner, "blu_vo_kizuwo", 1);
    boss_Sound_init(&self->voiceZyukka, owner, "blu_vo_zyukka", 1);
    boss_Sound_init(&self->voiceSora, owner, "blu_vo_sora", 1);
    boss_Sound_init(&self->voiceMoratta, owner, "blu_vo_moratta", 1);
    boss_Sound_init(&self->voiceKurae, owner, "blu_vo_kurae", 1);
    boss_Sound_init(&self->voiceUgokuna, owner, "blu_vo_ugokuna", 1);
    boss_Sound_init(&self->voiceHissatsu, owner, "blu_vo_hissatsu", 1);
    boss_Sound_init(&self->voiceKu, owner, "blu_vo_ku", 1);
    boss_Sound_init(&self->voiceGuwa, owner, "blu_vo_guwa", 1);
    boss_Sound_init(&self->voiceShimatta, owner, "blu_vo_shimatta", 1);
    boss_Sound_init(&self->voiceYaruna, owner, "blu_vo_yaruna", 1);
    boss_Sound_init(&self->voiceGecchu, owner, "blu_vo_gecchu", 1);
    boss_Sound_init(&self->driveSound, owner, "blu_move", 0);
    boss_Sound_init(&self->dashSound, owner, "blu_move_highspeed", 0);
    boss_Sound_init(&self->gunshotSound, owner, "blu_gunshot", 0);
    boss_Sound_init(&self->reloadSound, owner, "blu_reload", 0);
    boss_Sound_init(&self->throwSound, owner, "blu_throw", 0);
    boss_Sound_init(&self->fallSound, owner, "blu_bike_koke", 0);
    boss_Sound_init(&self->rockSound, owner, "st_obj_rock_bound", 0);
    boss_Sound_init(&self->counterSound, owner, "ZAKO_buta_attack", 0);
    boss_Sound_init(&self->brakeSound, owner, "ZAKO_buta_stop", 0);
    boss_Attachment_setStopsWithIt(&self->driveSound, 1);
    boss_Attachment_setStopsWithIt(&self->dashSound, 1);
    self->driveSound.unknown_7C = 1;
    self->dashSound.unknown_7C = 1;
    self->voiceZyukka.unknown_7B = 1;
    self->voiceHissatsu.unknown_7B = 1;
}

/* Copies the numbers of the fight out of b_BlueParam.exdb. */
void boss_Blue_readParameters(boss_Blue *self)
{
    boss_BlueParam *param = readParam();
    self->blueHPMax = param->blueHPMax;
    self->shotGunBullet = param->shotGunBullet;
    self->moveSpeed = param->moveSpeed;
    self->moveTurbo = param->moveTurbo;
    self->moveCounter = param->moveCounter;
    self->turboOnDistance = param->turboOnDistance;
    self->staminaMax = param->staminaMax;
    self->staminaTurbo = param->staminaTurbo;
    self->shotGunDiffusion = param->shotGunDiffusion;
    self->damageBlinking = param->damageBlinking;
    self->duel[0] = param->duel0;
    self->duel[1] = param->duel1;
    self->duel[2] = param->duel2;
    self->specialAttackInterval = param->specialAttackInterval;
    self->normalAttackDistMin = param->noramalAttackDistMin;
    self->normalAttackDistMax = param->noramalAttackDistMax;
    self->turnAngleLimitPlayer = param->turnAngleLimitPlayer;
    self->turnAngleLimitCamera = param->turnAngleLimitCamera;
    self->turnMinimumDistance = param->turnMinimumDistance;
    self->nockBackRate = param->nockBackRate;
    self->nockBackTime = param->nockBackTime;
    self->hitStopTimeS = param->hitStopTimeS;
    self->hitStopTimeM = param->hitStopTimeM;
    self->hitStopTimeL = param->hitStopTimeL;
    self->unknown_1D9C[0] = 1.0f;
    self->unknown_1D9C[1] = 1.0f;
    self->unknown_1D9C[2] = 1.0f;
    self->unknown_1D9C[3] = 1.0f;
    self->unknown_1D9C[4] = 1.0f;
    self->unknown_1D9C[5] = 1.0f;
    self->ramShake.unknown_3C = 0.3f;
    self->ramShake.unknown_40 = 0.3f;
    self->ramShake.unknown_44 = 0.2f;
    self->ramShake.unknown_48 = 0.0f;
    self->ramShake.runsWithoutOwner = true;
}

const char *boss_Blue_getStateName(boss_Blue *, s32 state)
{
    if (state < 20)
        return boss_Blue_stateNames[state];
    return 0;
}

/*
 * The functions named _thunk stand in the tables of the base classes. They get the address of the base class, take off its
 * distance from the beginning and call the real function. The Japanese class has another order of its base classes, so there
 * the function at the same place belongs to another one of the real functions.
 */
#ifdef VERSION_SCPS_15096
void boss_Blue_getStateName_thunk(u8 *self) { boss_Attachment_start((boss_Trigger *)(self + 0x1110)); } /* onPlayerHurt */
#else
const char *boss_Blue_getStateName_thunk(boss_bossBase *self, s32 state)
{
    return boss_Blue_getStateName(FROM(0x10), state);
}
#endif

/* Removes the models and switches the lamp off. */
void boss_Blue_onKill(boss_Blue *self)
{
    boss_bossBase_releaseModels(base(self));
    boss_Puppet *gun = self->gun;
    if (gun != 0) {
        Puppet_destruct_base(gun);
        _ZdlPv(gun);
    }
    boss_Puppet *bike = self->bike;
    self->gun = 0;
    if (bike != 0) {
        Puppet_destruct_base(bike);
        _ZdlPv(bike);
    }
    self->bike = 0;
    boss_Lamp_remove(&self->lamp);
}

void boss_Blue_onKill_thunk(boss_bossBase *self)
{
#ifdef VERSION_SCPS_15096
    boss_Blue_getStateName_thunk((u8 *)self - 0x128);
#else
    boss_Blue_onKill(FROM(0x10));
#endif
}

static inline void destroyBlue(boss_Blue *self) __attribute__((always_inline));
static inline void destroyBlue(boss_Blue *self)
{
    setTables(self);
    self->fall.vtable = boss_Part_vtable;
    self->damage.vtable = boss_Part_vtable;
    boss_ColorFlash_destruct(&self->flash);
    boss_Energy_destruct(&self->energy);
    self->knockBack.vtable = boss_Part_vtable;
    if ((void *)self->fade != 0) {
        boss_Fade *fade = self->fade + 3;
    next:
        if (self->fade != fade) {
            fade--;
            ((void (**)(boss_Fade *))fade->vtable)[2](fade);
            goto next;
        }
    }
    boss_Sound_destruct(&self->brakeSound);
    boss_Sound_destruct(&self->counterSound);
    boss_Sound_destruct(&self->rockSound);
    boss_Sound_destruct(&self->fallSound);
    boss_Sound_destruct(&self->throwSound);
    boss_Sound_destruct(&self->reloadSound);
    boss_Sound_destruct(&self->gunshotSound);
    boss_Sound_destruct(&self->dashSound);
    boss_Sound_destruct(&self->driveSound);
    boss_Sound_destruct(&self->voiceGecchu);
    boss_Sound_destruct(&self->voiceYaruna);
    boss_Sound_destruct(&self->voiceShimatta);
    boss_Sound_destruct(&self->voiceGuwa);
    boss_Sound_destruct(&self->voiceKu);
    boss_Sound_destruct(&self->voiceHissatsu);
    boss_Sound_destruct(&self->voiceUgokuna);
    boss_Sound_destruct(&self->voiceKurae);
    boss_Sound_destruct(&self->voiceMoratta);
    boss_Sound_destruct(&self->voiceSora);
    boss_Sound_destruct(&self->voiceZyukka);
    boss_Sound_destruct(&self->voiceKizuwo);
    boss_Sound_destruct(&self->voiceSaigo);
    boss_Sound_destruct(&self->voiceGunman);
    self->ramShake.vtable = boss_CameraShake_vtable;
    boss_Attachment_destruct_base(&self->ramShake);
    boss_Effect_destruct(&self->unnamedEffect);
    boss_Effect_destruct(&self->counterStart);
    boss_Effect_destruct(&self->threatEffect);
    boss_Effect_destruct(&self->shell);
    boss_Effect_destruct(&self->defeatEffect);
    boss_Effect_destruct(&self->fallDust);
    boss_Effect_destruct(&self->shell1);
    boss_Effect_destruct(&self->muzzleFlash);
    boss_Effect_destruct(&self->dashSmoke);
    boss_Effect_destruct(&self->driveSmoke);
    boss_Effect_destruct(&self->exhaustRight);
    boss_Effect_destruct(&self->exhaustLeft);
    boss_Effect_destruct(&self->lamp.light[2]);
    boss_Effect_destruct(&self->lamp.light[1]);
    boss_Effect_destruct(&self->lamp.light[0]);
    self->demoCamera.vtable = ModelEvent_vtable;
    destructBase((boss_bossBase *)((u8 *)self + BASE));
}

void boss_Blue_destruct(boss_Blue *self)
{
    destroyBlue(self);
}

void boss_Blue_destruct_thunk(boss_bossBase *self)
{
#ifdef VERSION_SCPS_15096
    boss_Attachment_start((boss_Trigger *)((u8 *)self + 0x1090));   /* onPlayerDead */
#else
    boss_Blue_destruct(FROM(0x10));
#endif
}

void boss_Blue_delete(boss_Blue *self)
{
    destroyBlue(self);
    _ZdlPv(self);
}

void boss_Blue_onCaught(boss_Blue *self);

void boss_Blue_delete_thunk(boss_bossBase *self)
{
#ifdef VERSION_SCPS_15096
    boss_Blue_onCaught(FROM(0x124));
#else
    boss_Blue_delete(FROM(0x10));
#endif
}

/* matching device: the comparison with the packed halfwords from the compiler, which a call after it needs */
static inline bool isName(u128 a, u128 b)
{
    typedef short Halfwords __attribute__((vector_size(16)));
    VuWords same = __builtin_mips5900_pceqw((VuWords)a, (VuWords)b);
    Halfwords packed = __builtin_mips5900_ppach((Halfwords)(__int128_t)0, (Halfwords)same);
    __int128_t wide = (__int128_t)packed;
    u64 low = wide;
    s32 result;
    asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(low));
    return result;
}

static const Name16 monkeyPart = { "monkey" };

/* The part "monkey" lets the net catch him. boss_hideMonkeyPart hides it. */
void *boss_Blue_query(boss_Blue *self, u128 part)
{
    if (isName(part, monkeyPart.q))
        return boss_isMonkeyPartHidden() ? 0 : (u8 *)self + MONKEY_PART;
    return 0;
}

#ifdef VERSION_SCPS_15096
void boss_Blue_onMonkey1C(boss_MonkeyPart *self);
void boss_Blue_query_thunk(boss_MonkeyPart *self) { boss_Blue_onMonkey1C((boss_MonkeyPart *)((u8 *)self - 0x124)); }
#else
void *boss_Blue_query_thunk(boss_bossBase *self, u128 part) { return boss_Blue_query(FROM(0x10), part); }
#endif

/* matching device: the hit is made by a constructor */
struct RamHit : Hit {
    RamHit() {}
    RamHit(u128 d, u128 p, f32 strength, u128 name, s64 number)
    {
        (u128 &)direction = d;
        (u128 &)position = p;
        power = strength;
        kind = name;
        serial = number;
    }
};

/* matching device: reading the list twice keeps the operands of the address sum in order */
static inline void sendHit(const EntityHitList &found, s32 i, boss_bossBase *self, const Hit *hit)
{
    Entity *target = found.item[i].entity;
    s32 shape = found.item[i].shape;
    target->onHit(self, shape, hit);
}

/*
 * Runs into what is 15 units in front of him: power 20, if he is faster than 40 and has moved in this frame. The same player
 * is hit again only after a second. Crates and others get a new serial number each time.
 */
void boss_Blue_interact(boss_Blue *self)
{
    static const Name16 bash2 = { "bash" };
    static const Name16 bash1 = { "bash" };
    if (self->speed >= 40.0f && self->moves) {
        EntityHitList found = FoundObjects_constructInSphere(add(bits(self->origin), scaled(bits(self->direction), 15.0f)), 4.0f, base(self), 4);
        if (found.found) {
            for (s32 i = 0; i < found.count; i++) {
                Entity *target = found.item[i].entity;
                if (isPlayer(target)) {
                    RamHit hit(bits(self->direction), add(bits(target->position), vectorZwXy(0.0f, 1.0f, 0.0f, 0.0f)), 20.0f,
                               bash1.q, self->ramSerial);
                    sendHit(found, i, base(self), &hit);
                    boss_Attachment_start(&self->ramShake);
                    self->ramPause = 1.0f;
                } else {
                    RamHit hit(bits(self->direction), bits(self->origin), 20.0f, bash2.q, nextHitSerial());
                    sendHit(found, i, base(self), &hit);
                }
            }
        }
        endHitList(&found);
    }
    if (self->ramPause >= 0.0f) {
        self->ramPause -= self->frameTime;
        if (self->ramPause <= 0.0f) {
            self->ramPause = 0.0f;
            self->ramSerial = (s32)nextHitSerial();
        }
    }
}

#ifdef VERSION_SCPS_15096
s32 boss_Blue_getMonkeyValue18(boss_Blue *self);
void boss_Blue_onMonkey14(boss_Blue *self);
f32 boss_Blue_getMonkeyValue08(boss_Blue *self);
f32 boss_Blue_getMonkeyValue0C(boss_Blue *self);

void boss_Blue_interact_thunk(boss_MonkeyPart *self) { boss_Blue_getMonkeyValue18(FROM(0x124)); }
void boss_Blue_onPlayerHurt(boss_MonkeyPart *self) { boss_Blue_onMonkey14(FROM(0x124)); }
f32 boss_Blue_onPlayerHurt_thunk(boss_MonkeyPart *self) { return boss_Blue_getMonkeyValue08(FROM(0x124)); }
f32 boss_Blue_onPlayerDead(boss_MonkeyPart *self) { return boss_Blue_getMonkeyValue0C(FROM(0x124)); }
void boss_Blue_onPlayerDead_thunk(boss_PlayerListener *self) { boss_Blue_destruct_thunk((boss_bossBase *)((u8 *)self - 0x128)); }
#else
void boss_Blue_interact_thunk(boss_bossBase *self) { boss_Blue_interact(FROM(0x10)); }
void boss_Blue_onPlayerHurt(boss_Blue *self) { boss_Attachment_start(&self->voiceKizuwo); }
void boss_Blue_onPlayerHurt_thunk(boss_PlayerListener *self) { boss_Blue_onPlayerHurt(FROM(4)); }
void boss_Blue_onPlayerDead(boss_Blue *self) { boss_Attachment_start(&self->voiceSaigo); }
void boss_Blue_onPlayerDead_thunk(boss_PlayerListener *self) { boss_Blue_onPlayerDead(FROM(4)); }
#endif

/* Flashes after a hit, more strongly from power 10 on. */
void boss_Blue_onDamage(boss_Blue *self, f32 power)
{
    if (self->bossState == BLUE_DEFEATED)
        return;
    if (power >= 10.0f)
        boss_ColorFlash_start(&self->flash, colorFlash_getDamageKeys(), 0.7f, 1.25f);
    else
        boss_ColorFlash_start(&self->flash, colorFlash_getDamageKeys(), 0.5f, 1.0f);
}

void boss_Blue_onDamage_thunk(boss_DamageListener *self, f32 power) { boss_Blue_onDamage(FROM(DAMAGE_LISTENER), power); }

/* matching device: assembler for the lower half, as in retail */
static inline u128 withY(u128 v, f32 y)
{
    VuWords low;
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    VuDoublewords high = __builtin_mips5900_pcpyud((VuDoublewords)v, (VuDoublewords)v);
    return (u128)__builtin_mips5900_pcpyld(high, (VuDoublewords)low);
}

/* Begins the push after a hit: horizontally in the direction in which he drives. */
void boss_Blue_onKnockBack(boss_Blue *self)
{
    u128 direction = withY(bits(self->direction), 0.0f);
    f32 strength = self->nockBackRate * 10.0f;
    f32 time = self->nockBackTime;
    direction = normalized(direction);
    self->knockBack.strength = strength;
    self->knockBack.time = time;
    bits(self->knockBack.velocity) = 0;
    self->knockBack.direction = floats(direction);
}

void boss_Blue_onKnockBack_thunk(boss_DamageListener *self) { boss_Blue_onKnockBack(FROM(DAMAGE_LISTENER)); }

void boss_Blue_onSmallDamage(boss_Blue *self)
{
    boss_bossBase *object = base(self);
    if (self->bossState == BLUE_DEFEATED)
        return;
    boss_bossBase_setState(object, BLUE_SMALL_DAMAGE, true);
}

void boss_Blue_onSmallDamage_thunk(boss_DamageListener *self) { boss_Blue_onSmallDamage(FROM(DAMAGE_LISTENER)); }

void boss_Blue_onBigDamage(boss_Blue *self)
{
    boss_bossBase *object = base(self);
    if (self->bossState == BLUE_DEFEATED)
        return;
    boss_bossBase_setState(object, BLUE_BIG_DAMAGE, true);
}

void boss_Blue_onBigDamage_thunk(boss_DamageListener *self) { boss_Blue_onBigDamage(FROM(DAMAGE_LISTENER)); }

}

extern "C" {

/* The states. Those declared with s32 have no return statement, and nobody reads a result: with void the last calls in them
 * would become jumps, which they are not in the game. */
s32 boss_Blue_stateDemo(boss_Blue *self);
void boss_Blue_stateWait(boss_Blue *self);
void boss_Blue_stateMove(boss_Blue *self);
void boss_Blue_stateDash(boss_Blue *self);
s32 boss_Blue_stateTurn(boss_Blue *self);
void boss_Blue_stateThreat(boss_Blue *self);
void boss_Blue_stateCounter(boss_Blue *self);
void boss_Blue_stateEscape(boss_Blue *self);
void boss_Blue_stateShotgun(boss_Blue *self);
void boss_Blue_stateDynamite(boss_Blue *self);
void boss_Blue_stateShortShotgun(boss_Blue *self);
void boss_Blue_stateSmallDamage(boss_Blue *self);
s32 boss_Blue_stateBigDamage(boss_Blue *self);
void boss_Blue_stateDefeated(boss_Blue *self);
s32 boss_Blue_stateBeforeDemo(boss_Blue *self);
s32 boss_Blue_stateCaught(boss_Blue *self);
void boss_Blue_drive(boss_Blue *self);

/* matching device: small questions as functions, the result of an inline function is a byte */
static inline bool isPaused(const boss_Blue *self) { return self->pause > 0.0f; }

/*
 * One frame: first the messages of the hits of the last frame, then the state. The effects follow the points of the
 * motorcycle.
 */
void boss_Blue_doUpdate(boss_Blue *self)
{
    struct {
        WorldMatrix left, right, smoke;
    } mark;

    if (body(self) == 0)
        return;
    boss_HitReaction_report(&self->damage, (boss_DamageListener *)((u8 *)self + DAMAGE_LISTENER));
    boss_PlayerEnergy_watch(&self->playerEnergy, (boss_PlayerListener *)((u8 *)self + PLAYER_LISTENER));
    if (!isPaused(self)) {
        if (self->gun != 0)
            boss_Puppet_update(self->gun);
        if (self->bike != 0)
            boss_Puppet_update(self->bike);
    }
    if (body(self) != 0 && self->bossState != BLUE_DEFEATED)
        Puppet_updateSimulations(body(self));
    u128 slide = bits(self->slide);
    u128 position = add(bits(self->roadPosition), bits(self->sway));
    u128 step = scaled(slide, self->frameTime);
    u128 rest = sub(slide, scaled(step, 0.5f));
    bits(self->origin) = add(add(position, slide), bits(self->push));
    bits(self->slide) = rest;
    self->moves = false;
    switch ((u32)self->bossState) {
    case BLUE_PREPARING:
        break;
    case BLUE_DEMO:
        boss_Blue_stateDemo(self);
        break;
    case BLUE_WAIT:
        boss_Blue_stateWait(self);
        break;
    case BLUE_MOVE:
        boss_Blue_stateMove(self);
        break;
    case BLUE_DASH:
        boss_Blue_stateDash(self);
        break;
    case BLUE_TURN:
        boss_Blue_stateTurn(self);
        break;
    case BLUE_THREAT:
        boss_Blue_stateThreat(self);
        break;
    case BLUE_COUNTER:
        boss_Blue_stateCounter(self);
        break;
    case BLUE_ESCAPE:
        boss_Blue_stateEscape(self);
        break;
    case BLUE_SHOTGUN:
        boss_Blue_stateShotgun(self);
        break;
    case BLUE_DYNAMITE:
        boss_Blue_stateDynamite(self);
        break;
    case BLUE_SHORT_SHOTGUN:
        boss_Blue_stateShortShotgun(self);
        break;
    case BLUE_SMALL_DAMAGE:
        boss_Blue_stateSmallDamage(self);
        break;
    case BLUE_BIG_DAMAGE:
        boss_Blue_stateBigDamage(self);
        break;
    case BLUE_DEFEATED:
        boss_Blue_stateDefeated(self);
        break;
    case BLUE_BEFORE_DEMO:
        boss_Blue_stateBeforeDemo(self);
        break;
    case BLUE_CAUGHT:
        boss_Blue_stateCaught(self);
        break;
    }
    if (body(self) == 0)
        return;
    if (self->counterTimeRuns == 1)
        self->counterTime += self->frameTime;
    getPoint(&mark.left, self->bike, "mark_blu_mafflerL");
    boss_Effect *driveSmoke = &self->driveSmoke;
    getPoint(&mark.right, self->bike, "mark_blu_mafflerR");
    boss_Effect *dashSmoke = &self->dashSmoke;
    boss_Effect_setPosition(&self->exhaustLeft, mark.left.row[3].q);
    boss_Effect_setPosition(&self->exhaustRight, mark.right.row[3].q);
    getPoint(&mark.smoke, self->bike, "mark_blu_smoke");
    boss_Effect_setPosition(driveSmoke, mark.smoke.row[3].q);
    boss_Effect_setPosition(dashSmoke, mark.smoke.row[3].q);
    boss_Effect_setPosition(&self->threatEffect, mark.smoke.row[3].q);
    boss_Effect_setUniformScale(driveSmoke, self->fade[DRIVE_SMOKE].value);
    boss_Effect_setUniformScale(dashSmoke, self->fade[DASH_SMOKE].value);
    boss_ColorFlash_update(&self->flash);
    f32 value = self->energy.value;
    f32 maximum = self->energy.maximum;
    boss_Lamp_setEnergy(&self->lamp, value / maximum);
}

#ifdef VERSION_SCPS_15096
s32 boss_Blue_getMonkeyValue04(boss_Blue *self);
void boss_Blue_doUpdate_thunk(boss_MonkeyPart *self) { boss_Blue_getMonkeyValue04(FROM(0x124)); }
#else
void boss_Blue_doUpdate_thunk(boss_bossBase *self) { boss_Blue_doUpdate(FROM(0x10)); }
#endif

}

extern "C" {

/* Where the model stands: in the demo in the middle of the stage and 2.5 times as large, else at the sum of all its
 * positions, looking along direction, 1.8 times as large. */
Placement boss_Blue_getWorldMatrix(boss_Blue *self)
{
    if (self->inDemo)
        return translation(vectorQuads(0.0f, 0.0f, 0.0f, 0.0f)) * scaling(2.5f);
    if (equal(bits(self->direction), vectorQuads(0.0f, 0.0f, 0.0f, 0.0f)))
        bits(self->direction) = vectorQuads(0.0f, 0.0f, 1.0f, 0.0f);
    u128 position = add(add(add(add(add(bits(self->roadPosition), bits(self->sway)), bits(self->slide)), bits(self->push)),
                            bits(self->fall.value)), bits(self->netOffset));
    return translation(position) * lookAlong(bits(self->direction)) * scaling(1.8f) * scaling(bits(self->scale));
}

void *boss_Blue_getWorldMatrix_thunk(void *out, u8 *self)
{
    ((void (*)(void *, void *))boss_Blue_getWorldMatrix)(out, self - 0x10);
    return out;
}

/* matching device: the name of the source stands in the register of the comparison */
static inline bool startsWith(Entity *source, const simd::Octaword &pattern)
{
    register s128 name asm("t7") = source->name.lo;
    /* matching device: the first of the two tests as assembler, the second from the compiler, for the order of the loads */
    s128 used = (s128)__builtin_mips5900_pceqb((VuBytes)zeroBytes(pattern.lo), (VuBytes)(s128)0);
    s128 value = (s128)__builtin_mips5900_pand((m2c_ee_v2di)name, (m2c_ee_v2di)used);
    return allSetNot(m2c_ee_pceqw(value, pattern.lo)) && simd_matchesPattern(source->name.hi, pattern.hi);
}

static inline bool canBeHurt(boss_Blue *self)
{
    return self->unknown_7B && self->cooldown <= 0.0f;
}

/*
 * Another object hits him. Nothing happens if the player is dead, if it was his own dynamite, for some seconds after big
 * damage, and for a blow that has counted already. An enemy that runs into him does no damage. Below the threshold he gets
 * off the motorcycle, without energy he is defeated. If he holds dynamite, it explodes.
 */
s32 boss_Blue_onHit(boss_Blue *self, Entity *source, s32, const Hit *hit)
{
    static const Name16 enemyKind = { "enemy" };
    simd::Octaword name, effect;
    if (!boss_isPlayerAlive())
        return 0;
    Octaword_fromTextTo(&name, "Dinamite");
    if (startsWith(source, name))
        return 0;
    if (!canBeHurt(self))
        return 0;
    boss_HitHistory *hits = &self->hits;
    if (!boss_HitHistory_isNew(hits, hit))
        return 0;
    s32 next = self->hits.next;
    s32 slot = hits->next;
    self->hits.next = next == 7 ? 0 : next + 1;
    (HitWords &)hits->entry[slot] = (const HitWords &)*hit;
    if (self->bossState == BLUE_DEFEATED)
        return 1;
    if (m2c_ee_eq128(hit->kind, enemyKind.q))
        return 2;

    DamageReceiver_getReaction(self->hitTable, hit);
    f32 power = hit->power;
    boss_HitReaction_hit(&self->damage, power);
    if (!reduceEnergy(self, power))
        return 1;
    if (energyRatio(self) < self->duelThreshold)
        boss_bossBase_setState(base(self), BLUE_BEFORE_DEMO, true);
    if (energyRatio(self) < 0.0f)
        boss_bossBase_setState(base(self), BLUE_DEFEATED, true);

    name.lo = self->dynamite.lo;
    name.hi = self->dynamite.hi;
    Entity *dynamite = entities_find(&name);
    if (dynamite) {
        s128 up = m2c_ee_vec4_bits(0.0f, 1.0f, 0.0f, 0.0f);
        Octaword_fromTextTo(&effect, "Dinamite");
        Exploade_create(&effect, "blue_dinamite", bits(((boss_bossBase *)dynamite)->origin), up, dynamite);
        Entity_kill(dynamite);
    }
    return 1;
}

}
extern "C" {

void *boss_Blue_getProfile(boss_MonkeyPart *self);

#ifdef VERSION_SCPS_15096
void *boss_Blue_onHit_thunk(boss_MonkeyPart *self) { return boss_Blue_getProfile((boss_MonkeyPart *)((u8 *)self - 0x124)); }
#else
s32 boss_Blue_onHit_thunk(boss_bossBase *self, Entity *source, s32 shape, const Hit *hit)
{
    return boss_Blue_onHit(FROM(0x10), source, shape, hit);
}
#endif

/* ---- Blue as the part "monkey", and what the net does with him ---- */

/* His row of monkeyprofile.exdb: name, energy and so on of the monkey. */
void *boss_Blue_getProfile(boss_MonkeyPart *)
{
    static const union { char text[32]; simd::Octaword name; } profileName = { "ape_bs2_00" };
    simd::Octaword name = profileName.name;
    return ExdbMonkeyProfile_findRow(configPool_findTable("monkeyprofile.exdb", ExdbMonkeyProfile_getTypeName()), &name);
}

s32 boss_Blue_getMonkeyValue04(boss_Blue *) { return 2; }
#ifdef VERSION_SCPS_15096   /* the list of addresses of this version has these two the other way round */
f32 boss_Blue_getMonkeyValue0C(boss_Blue *) { return -1.0f; }
f32 boss_Blue_getMonkeyValue08(boss_Blue *) { return -1.0f; }
#else
f32 boss_Blue_getMonkeyValue08(boss_Blue *) { return -1.0f; }
f32 boss_Blue_getMonkeyValue0C(boss_Blue *) { return -1.0f; }
#endif
void boss_Blue_onMonkey14(boss_Blue *) {}
s32 boss_Blue_getMonkeyValue18(boss_Blue *) { return 0; }
void boss_Blue_onMonkey1C(boss_MonkeyPart *) {}

/* The net has caught him: the fight is won. */
void boss_Blue_onCaught(boss_Blue *self)
{
    simd::Octaword name;
    boss_DebugMenus_release(&self->debugMenus);
    boss_bossBase_setState((boss_bossBase *)((u8 *)self + BASE), BLUE_CAUGHT, true);
    Puppet_setContext(body(self), 13);
    Octaword_fromTextTo(&name, "ape_bs2_00");
    boss_markMonkey(&name);
}

/* While he is caught, the net gives him its matrix: he hangs 2 units below its position. */
void boss_Blue_followNet(boss_Blue *self, u128 key, const WorldMatrix *net)
{
    static const Name16 caughtByNet = { "getyou" };
    if (equal(key, caughtByNet.q) && self->bossState == BLUE_CAUGHT) {
        u128 offset = sub(net->row[3].q, bits(self->origin));
        bits(self->netOffset) = sub(offset, vectorZwXy(0.0f, 2.0f, 0.0f, 0.0f));
    }
}

/* The three models stand and look like the object. While he lies defeated on the ground the net finds him in a box of
 * 20 by 30 by 20 units around him. */
void boss_Blue_doPreDraw(boss_Blue *self)
{
    boss_bossBase *object = (boss_bossBase *)((u8 *)self + BASE);
    if (body(self)) {
        Puppet_setDirection(body(self), bits(self->direction));
        Puppet_setDirection(self->gun, bits(self->direction));
        Puppet_setDirection(self->bike, bits(self->direction));
        u128 size = vector(1.8f, 1.8f, 1.8f, 0.0f);
        body(self)->scale = size;
        self->gun->scale = size;
        self->bike->scale = size;
        StoredMatrix matrix = worldMatrix(object);
        place(body(self), matrix, &matrix.w);
        boss_Puppet_placeModel(body(self));
        place(self->gun, matrix, &matrix.w);
        boss_Puppet_placeModel(self->gun);
        place(self->bike, matrix, &matrix.w);
        boss_Puppet_placeModel(self->bike);
        bits(self->push) = scaled(add(bits(self->push), bits(self->knockBack.velocity)), 0.95f);
        if (self->bossState == BLUE_DEFEATED && !screenFade_isBusy()) {
            u128 box = vector(20.0f, 30.0f, 20.0f, 0.0f);
            enterBox(8, bits(self->origin), unturned(), box, object, 0);
        }
        showOnRadar(add(bits(self->origin), vector(0.0f, 15.0f, 0.0f, 0.0f)));
        Puppet_draw(self->gun);
        Puppet_draw(self->bike);
        boss_ColorFlash_apply(&self->flash);
    }
}

#ifdef VERSION_SCPS_15096
void boss_Blue_doPreDraw_thunk(boss_MonkeyPart *self, u128 key, const WorldMatrix *net)
{
    boss_Blue_followNet(FROM(0x124), key, net);
}
#else
void boss_Blue_doPreDraw_thunk(boss_bossBase *self) { boss_Blue_doPreDraw(FROM(0x10)); }
#endif

/* The point "target0", at which the player aims: 15 units above the ground, defeated 5. */
s32 boss_Blue_getMatrix(boss_Blue *self, u128 point, PlainMatrix *out)
{
    static const Name16 target0 = { "target0" };
    if (equal(point, target0.q)) {
        if (self->bossState != BLUE_DEFEATED) {
            u128 above = add(bits(self->origin), vector(0.0f, 15.0f, 0.0f, 0.0f));
            *out = plainTranslation(add(above, scaled(bits(self->direction), 3.0f)));
        } else {
            *out = plainTranslation(add(bits(self->origin), vector(0.0f, 5.0f, 0.0f, 0.0f)));
        }
        return 1;
    }
    return 0;
}

s32 boss_Blue_getMatrix_thunk(boss_bossBase *self, u128 point, PlainMatrix *out)
{
    /* matching device: the result stands in a variable, so that the call does not become a jump */
    s32 (*get)(boss_Blue *, u128, PlainMatrix *) = boss_Blue_getMatrix;
    return get((boss_Blue *)((u8 *)self - 0x10), point, out);
}

}

/* ---- Blue on his motorcycle: the states ---- */

extern "C" {
s32 boss_Blue_shouldTurn(boss_Blue *self);
void boss_Blue_attackPlayerOnBlock(boss_Blue *self);
s32 boss_Blue_getPlayerSide(boss_Blue *self);
void boss_Blue_fireShotgun(boss_Blue *self);
void boss_Blue_throwDynamite(boss_Blue *self);
void boss_Blue_turnRound(boss_Blue *self);
u128 boss_Blue_getCellEdge(boss_Blue *self, u8 out);

/* Ends smoke and exhaust, frees the debug menus and stores the energy, so that Blue on foot can take over. */
static inline void leaveMotorcycle(boss_Blue *self)
{
    boss_Attachment_stop(&self->driveSmoke);
    boss_Attachment_stop(&self->dashSmoke);
    boss_Attachment_stop(&self->exhaustLeft);
    boss_Attachment_stop(&self->exhaustRight);
    boss_DebugMenus_release(&self->debugMenus);
    boss_Energy_save(&self->energy);
}

/* State 1, after he fell from the motorcycle: the first half of the demo in which he takes the gatling gun. At the end he
 * creates boss_Blue2 and removes himself. The button that skips demos works from step 3 on. */
s32 boss_Blue_stateDemo(boss_Blue *self)
{
    switch (activeStep(self)) {
    case 0: {   /* the picture becomes black */
        f32 seconds = 0.5f;
        boss_holdPlayer();
        screenFade_toBlack(seconds);
        stageCommand_beginModelEvent(&self->demoCamera);
        boss_bossBase_advance(base(self), BOSS_STEP);
        self->stepDelay = seconds;
        break;
    }
    case 1: {   /* loads the sound of the demo */
        boss_Stream *stream = (boss_Stream *)::operator new(sizeof(boss_Stream));
        stream->time = 0.0f;
        stream->handle = -1;
        self->stream = stream;
        boss_Stream_play(stream, "D_S004");
        boss_bossBase_advance(base(self), BOSS_STEP);
        break;
    }
    case 2:     /* waits for it */
        if (boss_Stream_hasStarted(self->stream)) {
            boss_bossBase_advance(base(self), BOSS_STEP);
            boss_disableGenie();
            boss_placePlayerAt(m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 0.0f), 0);
        }
        break;
    case 3: {   /* the demo begins */
        boss_bossBase *object = base(self);
        screenFade_fromBlack(0.5f);
        self->inDemo = true;
        boss_setEnemiesAllowed(0);
        boss_Attachment_stop(&self->driveSmoke);
        boss_Attachment_stop(&self->dashSmoke);
        s128 zeros = m2c_ee_ppacw_bits(0.0f, 0.0f);
        s128 forward = m2c_ee_ppacw(m2c_ee_ppacw_bits(0.0f, 1.0f), zeros);
        (s128 &)self->roadPosition = m2c_ee_ppacw(zeros, zeros);
        (s128 &)self->direction = forward;
        playAll(self, "Demo");
        boss_holdPlayer();
        boss_Util_MotionCamera *camera = (boss_Util_MotionCamera *)::operator new(sizeof(boss_Util_MotionCamera));
        boss_Util_MotionCamera_construct(camera, boss_Blue_demoCameras, 2, "demo_bs2_CAM");
        self->motionCamera = camera;
        boss_Util_MotionCamera_setUsesZoom(camera, 1);
        boss_switchCamera("CtrlCam", 0);
        boss_bossBase_advance(object, BOSS_STEP);
        self->stepDelay = 5.0f;
        break;
    }
    case 4:
        screenFade_toWhite(0.48f);
        boss_bossBase_advance(base(self), BOSS_STEP);
        break;
    case 5:     /* with the second camera he is gone */
        if (self->motionCamera->advanced) {
            boss_Lamp_remove(&self->lamp);
            boss_bossBase_advance(base(self), BOSS_STEP);
            Puppet_show(body(self), 0);
            Puppet_show(self->gun, 0);
            Puppet_show(self->bike, 0);
            self->stepDelay = 0.1f;
        }
        break;
    case 6:
        screenFade_fromWhite(0.5f);
        boss_bossBase_advance(base(self), BOSS_STEP);
        self->stepDelay = 2.8f;
        break;
    case 7:
        screenFade_toWhite(0.5f);
        boss_bossBase_advance(base(self), BOSS_STEP);
        break;
    case 8:
        if (self->motionCamera->ended) {
            screenFade_fromWhite(0.5f);
            boss_bossBase_advance(base(self), BOSS_STEP);
        }
        break;
    case 9:
        leaveMotorcycle(self);
        boss_Util_MotionCamera_remove(self->motionCamera);
        boss_Blue2_create(self->stream);
        boss_DemoEvent_end(&self->demoCamera);
        Entity_kill(base(self));
        break;
    }
    if (boss_isSkipPressed()) {
        boss_bossBase *object = base(self);
        if (self->step >= 3) {
            leaveMotorcycle(self);
            boss_Util_MotionCamera *camera = self->motionCamera;
            if (camera != 0)
                boss_Util_MotionCamera_remove(camera);
            boss_Stream *stream = self->stream;
            if (stream != 0) {
                boss_Stream_stop(stream);
                _ZdlPv(stream);
            }
            self->stream = 0;
            boss_Blue2_create(0);
            boss_DemoEvent_end(&self->demoCamera);
            screenFade_fromWhite(0.5f);
            Entity_kill(object);
        }
    }
}

static inline bool isNear(boss_Blue *self) { return boss_getDistanceToPlayer(bits(self->origin)) < self->turboOnDistance; }

static inline bool isInRange(boss_Blue *self)
{
    return boss_getDistanceToPlayer(bits(self->origin)) < self->normalAttackDistMax &&
           boss_getDistanceToPlayer(bits(self->origin)) > self->normalAttackDistMin;
}

/*
 * State 3, the normal one: drives through the streets. If the player is nearer than turboOnDistance, he dashes. Else, from
 * 0.2 seconds after the beginning, if he sees him and the distance is between normalAttackDistMin and Max, he draws an
 * attack: shotgun, short shotgun, dynamite or a second of driving. The chances are the rows "normal_camin" (the player looks
 * at him) and "normal_camout" of the table of the bosses. If nothing was drawn, a player on a block gets dynamite.
 */
void boss_Blue_stateMove(boss_Blue *self)
{
    self->chasesPlayer = false;
    self->goesToTarget = false;
    switch (activeStep(self)) {
    case -1:
        break;
    case 0: {
        boss_bossBase_advance(base(self), BOSS_STEP);
        playAll(self, "MOVE");
        self->fade[DRIVE_SMOKE].target = 0.0f;
        f32 zero = self->fade[DRIVE_SMOKE].target;
        f32 driveTime = 4.0f;
        self->fade[DRIVE_SMOKE].time = driveTime;
        self->fade[DASH_SMOKE].target = zero;
        self->fade[DRIVE_SMOKE].target = 1.0f;
        self->fade[DRIVE_SMOKE].rate = (1.0f - self->fade[DRIVE_SMOKE].value) / driveTime;
        f32 dashTime = 0.5f;
        self->fade[DASH_SMOKE].rate = -self->fade[DASH_SMOKE].value / dashTime;
        self->fade[DASH_SMOKE].time = dashTime;
        boss_Attachment_start(&self->driveSound);
        boss_Attachment_stop(&self->dashSound);
        boss_HitReaction_setAddsUp(&self->damage, 1);
        boss_HitReaction_setFlinches(&self->damage, 1);
        break;
    }
    case 1: {
        self->targetSpeed = self->moveSpeed;
        if (isNear(self)) {
            boss_bossBase *object = base(self);
            playAll(self, "Dash");
            self->stamina = self->staminaMax;
            boss_bossBase_setState(object, BLUE_DASH, true);
            boss_HitReaction_setAddsUp(&self->damage, 0);
            boss_HitReaction_setFlinches(&self->damage, 0);
            break;
        }
        if (seesPlayer(self)) {
            f32 time = boss_bossBase_getTime(base(self), BOSS_STEP);
            if (time >= 0.2f) {
                if (isInRange(self)) {
                    s32 attack;
                    if (boss_isInView(bits(self->origin), 0.5f))
                        attack = boss_pickModeByName("normal_camin");
                    else
                        attack = boss_pickModeByName("normal_camout");
                    self->stateAfterAttack = self->bossState;
                    self->attacks = Random_int(gameRandom, 1, 3);
                    switch (attack) {
                    case 0:
                        boss_bossBase_setState(base(self), BLUE_SHOTGUN, true);
                        return;
                    case 1:
                        boss_bossBase_setState(base(self), BLUE_SHORT_SHOTGUN, true);
                        return;
                    case 2:
                        boss_bossBase_setState(base(self), BLUE_DYNAMITE, true);
                        return;
                    case 3:
                        self->stepDelay = 1.0f;
                        break;
                    }
                }
            }
        }
        boss_Blue_attackPlayerOnBlock(self);
        break;
    }
    }
    boss_Blue_drive(self);
}

static inline f32 smaller(f32 a, f32 b)
{
    return a <? b;
}

/* Plays the motions of the three models faster or slower; 1.0 is normal. */
static inline void setMotionRate(boss_Blue *self, f32 rate)
{
    Puppet_setRate(body(self), 0, rate);
    Puppet_setRate(self->gun, 0, rate);
    Puppet_setRate(self->bike, 0, rate);
}

/*
 * State 4: drives with moveTurbo until the stamina is used up. Until the motion of the start has ended hits do not stop him.
 * He turns round if boss_Blue_shouldTurn says so. Without stamina he brakes at the next crossing that is not a corner (a
 * number of it is 2) and is tired; one time of three he drives on in state 3 instead.
 */
void boss_Blue_stateDash(boss_Blue *self)
{
    self->chasesPlayer = false;
    s32 step = -1;
    self->goesToTarget = false;
    if (!self->awaitsMotion && !(self->stepDelay > 0.0f))
        step = self->step;
    switch (step) {
    case 0:
        boss_Attachment_stop(&self->driveSound);
        boss_Attachment_start(&self->dashSound);
        self->targetSpeed = self->moveTurbo;
        boss_bossBase_advance(base(self), BOSS_STEP);
        self->fade[DRIVE_SMOKE].target = 0.0f;
        self->fade[DASH_SMOKE].time = 4.0f;
        self->fade[DASH_SMOKE].target = 1.0f;
        self->fade[DRIVE_SMOKE].time = 0.5f;
        self->fade[DRIVE_SMOKE].rate = -self->fade[DRIVE_SMOKE].value / self->fade[DRIVE_SMOKE].time;
        self->fade[DASH_SMOKE].rate = (1.0f - self->fade[DASH_SMOKE].value) / self->fade[DASH_SMOKE].time;
        break;
    case -1:
        break;
    case 1: {
        s32 fresh = 0;
        if (!(self->stamina < 0.0f))
            fresh = 1;
        if (!(fresh & 0xFF)) {
            boss_bossBase_setStep(base(self), 2);
        } else {
            if (boss_Blue_shouldTurn(self)) {
                self->stateAfterTurn = self->bossState;
                boss_bossBase_setState(base(self), BLUE_TURN, true);
            }
            if (boss_Puppet_hasPlayed(body(self), 0)) {
                boss_DamageMeter *damage = &self->damage;
                boss_HitReaction_setAddsUp(damage, 1);
                boss_HitReaction_setFlinches(damage, 1);
            }
        }
        break;
    }
    case 2:     /* goes on until the next crossing */
        if (CELL_CHANGED(self)) {
            s32 x = self->cell.x;
            if (x == 2 || self->cell.z == 2) {
                bool oddX = x & 1;
                bool oddZ = self->cell.z & 1;
                if (!oddX && !oddZ) {
                    boss_bossBase *object = base(self);
                    boss_bossBase_advance(object, BOSS_STEP);
                    if (Random_int(gameRandom, 0, 3) == 0)
                        boss_bossBase_setState(object, BLUE_MOVE, true);
                }
            }
        }
        break;
    case 3: {   /* brakes, the motions become slower with the speed: rate = speed / 160 + 0.2, at most 1 */
        f32 rate = self->speed;
        boss_bossBase *object = base(self);
        rate *= 0.0062499996f;
        rate += 0.2f;
        rate = smaller(rate, 1.0f);
        setMotionRate(self, rate);
        self->targetSpeed = 0;
        f32 speed = self->speed - (self->frameTime * 10.0f);
        self->speed = speed;
        if (speed <= 10.0f) {
            setMotionRate(self, 1.0f);
            boss_bossBase_setStep(object, 4);
        }
        self->unknown_2148 = 1.0f;
        break;
    }
    case 4:
        self->speed = 0.0f;
        boss_bossBase_setState(base(self), BLUE_WAIT, true);
        break;
    }
    boss_Blue_drive(self);
}

/*
 * State 5: brakes, shoots back at the player once and drives on in the opposite direction with the same speed and in the state
 * from before.
 */
s32 boss_Blue_stateTurn(boss_Blue *self)
{
    switch (activeStep(self)) {
    case -1:
    case 5:
    case 6:
        break;
    case 0: {
        boss_Sound *dashSound = &self->dashSound;
        boss_Attachment_stop(&self->driveSound);
        boss_DamageMeter *damage = &self->damage;
        boss_Attachment_stop(dashSound);
        boss_Attachment_startAfter(dashSound, 0.7f);
        boss_bossBase_advance(base(self), BOSS_STEP);
        playAll(self, "Turn");
        self->speedBeforeTurn = self->speed;
        boss_Attachment_start(boss_pickSound(0, &self->voiceMoratta, &self->voiceKurae, 0, 0, 0));
        boss_Attachment_start(&self->brakeSound);
        boss_HitReaction_setAddsUp(damage, 0);
        boss_HitReaction_setFlinches(damage, 0);
        break;
    }
    case 1: {   /* 0.6 seconds of braking */
        boss_bossBase *object = base(self);
        f32 speed = self->speed - (self->speedBeforeTurn * self->frameTime * 1.6666665f);
        self->speed = speed;
        if (speed <= 0.0f)
            self->speed = 0.0f;
        bits(self->slide) = add(bits(self->slide), scaled(scaled(bits(self->direction), self->speed), self->frameTime));
        if (boss_bossBase_getTime(object, BOSS_STEP) >= 0.6f) {
            boss_bossBase_advance(object, BOSS_STEP);
            self->stepDelay = 0.1f;
        }
        break;
    }
    case 2:
        boss_Blue_fireShotgun(self);
        boss_bossBase_advance(base(self), BOSS_STEP);
        break;
    case 3: {   /* until the motion ends */
        boss_bossBase *object = base(self);
        f32 speed = self->speed - (2.0f * self->speedBeforeTurn * self->frameTime);
        self->speed = speed;
        bits(self->slide) = add(bits(self->slide), scaled(scaled(bits(self->direction), self->speed), self->frameTime));
        if (boss_Puppet_hasPlayed(body(self), 0)) {
            u128 reversed = scaled(bits(self->direction), -1.0f);
            self->speed = self->speedBeforeTurn;
            bits(self->direction) = reversed;
            s32 on = 1;
            boss_Blue_turnRound(self);
            boss_Puppet *model = body(self);
            model->blends = false;
            self->gun->blends = false;
            self->bike->blends = false;
            boss_Puppet_play(model, "Dash0");
            boss_Puppet_play(self->gun, "Dash0");
            boss_Puppet_play(self->bike, "Dash0");
            body(self)->blends = on;
            self->gun->blends = on;
            self->bike->blends = on;
            boss_bossBase_setState(object, self->stateAfterTurn, true);
        }
        break;
    }
    case 4:
        bits(self->slide) = add(bits(self->slide), scaled(scaled(bits(self->direction), self->speed), self->frameTime));
        break;
    }
}

/* State 2, after a dash or an escape: he stands and is tired, 3 seconds and a motion. Every hit of power 5 and more stops
 * him now. After small damage (state 14 calls the state before it again) he drives on at once. */
void boss_Blue_stateWait(boss_Blue *self)
{
    self->chasesPlayer = false;
    self->goesToTarget = false;
    switch (activeStep(self)) {
    case -1:
        break;
    case 0: {
        boss_bossBase *object = base(self);
        if (self->previousState == BLUE_SMALL_DAMAGE) {
            boss_bossBase_setState(object, BLUE_MOVE, true);
            break;
        }
        boss_DamageMeter *damage = &self->damage;
        boss_Attachment_stop(&self->driveSound);
        boss_Attachment_stop(&self->dashSound);
        boss_bossBase_advance(object, BOSS_STEP);
        playAll(self, "TiredS");
        f32 half = 0.5f, zero = 0.0f;
        self->fade[DRIVE_SMOKE].time = half;
        self->stepDelay = 3.0f;
        self->fade[DASH_SMOKE].target = zero;
        self->fade[DRIVE_SMOKE].target = zero;
        self->fade[DASH_SMOKE].time = half;
        self->fade[DRIVE_SMOKE].rate = -self->fade[DRIVE_SMOKE].value / half;
        self->fade[DASH_SMOKE].rate = -self->fade[DASH_SMOKE].value / half;
        boss_HitReaction_setAddsUp(damage, true);
        boss_HitReaction_setFlinches(damage, true);
        break;
    }
    case 1: {
        boss_bossBase *object = base(self);
        playAll(self, "TiredE");
        boss_bossBase_advance(object, BOSS_STEP);
        self->awaitsMotion = true;
        self->awaitedMotion = 0;
        break;
    }
    case 2:
        boss_bossBase_setState(base(self), BLUE_MOVE, true);
        break;
    }
    boss_Blue_drive(self);
}

/* The motion for a shot to this side. */
static inline const char *shotMotion(boss_Blue *self)
{
    const char *names[4] = { boss_Blue_shotLeft, boss_Blue_shotFront, boss_Blue_shotRight, boss_Blue_shotBehind };
    return names[boss_Blue_getPlayerSide(self)];
}

/* State 10: one or two shots while he drives, the first after 0.6 seconds, the second 1.5 seconds after the first. */
void boss_Blue_stateShotgun(boss_Blue *self)
{
    switch (activeStep(self)) {
    case -1:
        break;
    case 0: {
        boss_bossBase_advance(base(self), BOSS_STEP);
        boss_DamageMeter *damage = &self->damage;
        const char *motion = shotMotion(self);
        boss_Puppet_play(body(self), motion);
        boss_Puppet_play(self->gun, motion);
        self->stepDelay = 0.6f;
        boss_HitReaction_setAddsUp(damage, 1);
        boss_HitReaction_setFlinches(damage, 1);
        break;
    }
    case 1:
        boss_Blue_fireShotgun(self);
        boss_bossBase_advance(base(self), BOSS_STEP);
        self->stepDelay = 1.0f;
        break;
    case 2: {   /* throws the empty shell out */
        boss_Effect *shell = &self->shell;
        boss_Effect_setPosition(shell, boss_Puppet_getNodeMatrix(self->gun, "mark_blu_gun_shell").row[3].q);
        boss_Attachment_start(shell);
        boss_Attachment_start(&self->reloadSound);
        s32 current = self->bossState;
        s32 next = self->stateAfterAttack;
        boss_bossBase *object = base(self);
        if (next != current) {
            s32 left = self->attacks - 1;
            self->attacks = left;
            if (left <= 0) {
                boss_bossBase_setStep(object, 4);
                self->awaitedMotion = 0;
                self->awaitsMotion = true;
            } else {
                boss_bossBase_setStep(object, 3);
            }
            break;
        }
        boss_bossBase_setState(object, BLUE_MOVE, true);
        return;
    }
    case 3: {   /* once more */
        boss_bossBase *object = base(self);
        const char *motion = shotMotion(self);
        body(self)->blendTime = 0.25f;
        self->gun->blendTime = 0.25f;
        boss_Puppet_play(body(self), motion);
        boss_Puppet_play(self->gun, motion);
        body(self)->blendTime = 0.083333f;
        self->gun->blendTime = 0.083333f;
        boss_bossBase_setStep(object, 1);
        self->stepDelay = 0.5f;
        break;
    }
    case 4: {   /* back to the state from before */
        s32 current = self->bossState;
        s32 next = self->stateAfterAttack;
        boss_bossBase *object = base(self);
        if (next == current) {
            boss_bossBase_setState(object, BLUE_MOVE, true);
            return;
        }
        boss_bossBase_setState(object, next, true);
        break;
    }
    }
    boss_Blue_drive(self);
}

/*
 * State 11: takes dynamite, holds it for 1.5 seconds and throws it. At each third attack a cut-in shows him, he throws three
 * and each of them splits into five in the air; for 4 seconds from the beginning of the cut-in he cannot be hurt.
 */
void boss_Blue_stateDynamite(boss_Blue *self)
{
    struct {
        simd::Octaword name;
        WorldMatrix hand;
    } local;

    switch (activeStep(self)) {
    case -1:
        break;
    case 0: {
        boss_bossBase *object = base(self);
        self->targetSpeed = self->moveSpeed;
        boss_DamageMeter *damage = &self->damage;
        self->unknown_2168 = 2.0f;
        playAll(self, "Dinamite");
        boss_bossBase_advance(object, BOSS_STEP);
        self->awaitsMotion = true;
        self->awaitedMotion = 0;
        boss_HitReaction_setAddsUp(damage, 1);
        boss_HitReaction_setFlinches(damage, 1);
        s32 count = boss_Blue_dynamiteThrows + 1;
        boss_Blue_dynamiteThrows = count;
        if (count == 3) {
            boss_Blue_dynamiteThrows = 0;
            boss_Blue_throwsBigDynamite = true;
            boss_Cutin_create("UI_blu_cutin1_m", 1, 1.5f);
            boss_Attachment_startAfter(&self->voiceHissatsu, 1.8f);
            self->attacks = count;
            self->cooldown = 4.0f;
        } else {
            boss_Blue_throwsBigDynamite = false;
        }
        break;
    }
    case 1: {
        if (boss_Blue_getPlayerSide(self) == BLUE_BEHIND)
            playAll(self, "DinamiteBack");
        else
            playAll(self, "DinamiteFront");
        boss_Dinamite *dynamite = (boss_Dinamite *)::operator new(sizeof(boss_Dinamite));
        boss_Dinamite_construct(dynamite);
        self->dynamite = dynamite->name;
        dynamite->splits = boss_Blue_throwsBigDynamite;
        boss_bossBase_advance(base(self), BOSS_STEP);
        break;
    }
    case 2: {   /* the dynamite stays in his right hand */
        local.name = self->dynamite;
        boss_Dinamite *dynamite = (boss_Dinamite *)entities_find(&local.name);
        if (dynamite != 0) {
            getPoint(&local.hand, body(self), "mark_blu_handR");
            u128 position = local.hand.row[3].q;
            dynamite->heldTime = 0.0f;
            bits(dynamite->origin) = position;
            bits(dynamite->start) = position;
        }
        boss_bossBase *object = base(self);
        if (boss_bossBase_getTime(object, BOSS_STEP) > 1.5f)
            boss_bossBase_advance(object, BOSS_STEP);
        break;
    }
    case 3:
        local.name = self->dynamite;
        if (entities_find(&local.name) != 0) {
            boss_Blue_throwDynamite(self);
            boss_Attachment_start(&self->voiceSora);
        }
        boss_bossBase_advance(base(self), BOSS_STEP);
        self->awaitedMotion = 0;
        self->awaitsMotion = true;
        break;
    case 4: {
        s32 left = self->attacks - 1;
        self->attacks = left;
        if (left > 0) {
            boss_bossBase_setStep(base(self), 1);
            break;
        }
        boss_Blue_throwsBigDynamite = false;
        s32 current = self->bossState;
        s32 next = self->stateAfterAttack;
        boss_bossBase *object = base(self);
        if (next == current) {
            boss_bossBase_setState(object, BLUE_MOVE, true);
            return;
        }
        boss_bossBase_setState(object, next, true);
        break;
    }
    }
    boss_Blue_drive(self);
}

/* State 12: one shot with the motion at double speed. */
void boss_Blue_stateShortShotgun(boss_Blue *self)
{
    const char *motion = shotMotion(self);
    switch (activeStep(self)) {
    case -1:
        break;
    case 0:
        boss_bossBase_advance(base(self), BOSS_STEP);
        body(self)->blendTime = 0.25f;
        self->gun->blendTime = 0.25f;
        boss_Puppet_play(body(self), motion);
        boss_Puppet_play(self->gun, motion);
        Puppet_setRate(body(self), 0, 2.0f);
        Puppet_setRate(self->gun, 0, 2.0f);
        body(self)->blendTime = 0.083333f;
        self->gun->blendTime = 0.083333f;
        boss_HitReaction_setAddsUp(&self->damage, 1);
        boss_HitReaction_setFlinches(&self->damage, 1);
        self->stepDelay = 0.3f;
        break;
    case 1:
        boss_Blue_fireShotgun(self);
        boss_bossBase_advance(base(self), BOSS_STEP);
        Puppet_setRate(body(self), 0, 1.0f);
        Puppet_setRate(self->gun, 0, 1.0f);
        self->stepDelay = 1.0f;
        break;
    case 2: {
        boss_Effect_setPosition(&self->shell, boss_Puppet_getNodeMatrix(self->gun, "mark_blu_gun_shell").row[3].q);
        boss_Attachment_start(&self->shell);
        boss_Attachment_start(&self->reloadSound);
        s32 current = self->bossState;
        s32 next = self->stateAfterAttack;
        boss_bossBase *object = base(self);
        if (next == current) {
            boss_bossBase_setState(object, BLUE_MOVE, true);
            return;
        }
        boss_bossBase_setState(object, next, true);
        break;
    }
    }
    boss_Blue_drive(self);
}

/* State 14: a short motion while he drives on, then the state from before begins again. */
void boss_Blue_stateSmallDamage(boss_Blue *self)
{
    switch (activeStep(self)) {
    case 0: {
        boss_DamageMeter *damage = &self->damage;
        boss_bossBase *object = base(self);
        boss_HitReaction_setAddsUp(damage, 0);
        boss_HitReaction_setFlinches(damage, 0);
        playAll(self, "Damage");
        boss_bossBase_advance(object, BOSS_STEP);
        self->awaitedMotion = 0;
        self->awaitsMotion = true;
        boss_Attachment_start(boss_pickSound(0, &self->voiceKu, &self->voiceGuwa, 0, 0, 0));
        break;
    }
    case 1:
        boss_bossBase_setState(base(self), self->previousState, true);
        break;
    }
    boss_Blue_drive(self);
}

/* State 15: falls with the motorcycle, cannot be hurt for 2 seconds and blinks for damageBlinking seconds. After that 80 percent
 * of the time a threat with a counterattack, else he breaks away. */
s32 boss_Blue_stateBigDamage(boss_Blue *self)
{
    switch (activeStep(self)) {
    case -1:
        break;
    case 0: {
        boss_bossBase *object = base(self);
        boss_DamageMeter *damage = &self->damage;
        boss_Attachment_stop(&self->driveSound);
        boss_Attachment_stop(&self->dashSound);
        boss_Attachment_start(&self->fallDust);
        boss_Puppet *model = body(self);
        self->cooldown = 2.0f;
        model->blendTime = 0.25f;
        self->gun->blendTime = 0.25f;
        self->bike->blendTime = 0.25f;
        Puppet_setRate(model, 0, 1.0f);
        Puppet_setRate(self->gun, 0, 1.0f);
        Puppet_setRate(self->bike, 0, 1.0f);
        playAll(self, "DownS");
        body(self)->blendTime = 0.083333f;
        self->bike->blendTime = 0.083333f;
        f32 zero = 0.0f;
        self->fade[DRIVE_SMOKE].value = zero;
        self->fade[DRIVE_SMOKE].time = zero;
        self->fade[DASH_SMOKE].value = zero;
        self->fade[DASH_SMOKE].time = zero;
        self->blinkDelay = 0.2f;
        self->blinkTime = self->damageBlinking;
        boss_bossBase_advance(object, BOSS_STEP);
        boss_HitReaction_setAddsUp(damage, 0);
        boss_HitReaction_setFlinches(damage, 0);
        self->awaitedMotion = 0;
        self->awaitsMotion = true;
        boss_Attachment_start(&self->voiceShimatta);
        boss_Attachment_startAfter(&self->fallSound, 0.3f);
        break;
    }
    case 1:
        boss_bossBase_advance(base(self), BOSS_STEP);
        self->stepDelay = 0.5f;
        break;
    case 2: {
        boss_bossBase *object = base(self);
        playAll(self, "DownE");
        boss_Attachment_start(&self->voiceYaruna);
        boss_bossBase_advance(object, BOSS_STEP);
        self->awaitedMotion = 0;
        self->awaitsMotion = true;
        break;
    }
    case 3:
        if (Random_int(gameRandom, 0, 100) < 20)
            boss_bossBase_setState(base(self), BLUE_ESCAPE, true);
        else
            boss_bossBase_setState(base(self), BLUE_THREAT, true);
        break;
    }
}

/* matching device: call the last function of a step through a variable, so that the call does not become a jump */
static inline void setReactsLast(boss_DamageMeter *damage, s32 reacts)
{
    void (*set)(boss_DamageMeter *, s32) = boss_HitReaction_setFlinches;
    set(damage, reacts);
}

static inline void startLast(boss_Trigger *trigger)
{
    void (*start)(boss_Trigger *) = boss_Attachment_start;
    start(trigger);
}

/* State 6, after big damage four times of five: he stops and threatens until the motion ends. Hits do not count during that time
 * and half a second longer. Then the counterattack begins, at first with 1.6 times its speed. */
void boss_Blue_stateThreat(boss_Blue *self)
{
    s32 step = activeStep(self);
    switch (step) {
    case 0: {
        boss_bossBase *object = base(self);
        self->unknown_7B = false;
        self->targetSpeed = 0.0f;
        self->speed = 0.0f;
        playAll(self, "Ikaku");
        boss_bossBase_advance(object, BOSS_STEP);
        self->awaitedMotion = 0;
        self->awaitsMotion = true;
        boss_Attachment_stop(&self->driveSound);
        boss_Attachment_stop(&self->dashSound);
        boss_Attachment_start(&self->rockSound);
        boss_Attachment_start(&self->threatEffect);
        boss_HitReaction_setAddsUp(&self->damage, 0);
        setReactsLast(&self->damage, 0);
        break;
    }
    case 1: {
        self->counterTimeRuns = self->unknown_7B = step;
        self->targetSpeed = self->moveCounter;
        self->counterTime = 0.0f;
        f32 time = 0.5f;
        self->cooldown = time;
        self->speed = self->moveCounter * 1.6f;
        self->pause = 0.1f;
        self->counterTimeMax = 10.0f;
        boss_bossBase_setState(base(self), BLUE_COUNTER, true);
        boss_Attachment_stop(&self->threatEffect);
        self->fade[DRIVE_SMOKE].target = 0.0f;
        self->fade[DRIVE_SMOKE].time = time;
        self->fade[DRIVE_SMOKE].rate = -self->fade[DRIVE_SMOKE].value / time;
        self->fade[DASH_SMOKE].time = self->fade[DASH_SMOKE].target = 1.0f;
        self->fade[DASH_SMOKE].rate = 1.0f - self->fade[DASH_SMOKE].value;
        u128 behind = sub(bits(self->origin), scaled(bits(self->direction), 5.0f));
        boss_Effect_setPosition(&self->counterStart, behind);
        boss_Attachment_start(&self->counterStart);
        startLast(&self->counterSound);
        break;
    }
    }
}

/*
 * State 7: chases the player with moveCounter for 10 seconds and turns when he has passed him. As soon as one attack is over he
 * draws the next one, with the chances of the rows "counter_camin" and "counter_camout"; the fourth result is a second without
 * an attack. After the 10 seconds he breaks away (state 8). If the player stands on a block, boss_Blue_attackPlayerOnBlock has
 * changed the state already: stateAfterAttack is then BLUE_DYNAMITE, so the counterattack does not go on after the attack.
 */
void boss_Blue_stateCounter(boss_Blue *self)
{
    self->goesToTarget = false;
    self->chasesPlayer = true;
    if (activeStep(self) == 0) {
        boss_Attachment_stop(&self->driveSound);
        boss_Attachment_start(&self->dashSound);
        if (self->counterTime > self->counterTimeMax) {
            boss_bossBase_setState(base(self), BLUE_ESCAPE, true);
            return;
        }
        if (boss_Blue_shouldTurn(self)) {
            self->stateAfterTurn = self->bossState;
            boss_bossBase_setState(base(self), BLUE_TURN, true);
            return;
        }
        boss_Blue_attackPlayerOnBlock(self);
        boss_HitReaction_setAddsUp(&self->damage, 1);
        boss_HitReaction_setFlinches(&self->damage, 0);
        s32 attack;
        if (boss_isInView(bits(self->origin), 0.5f))
            attack = boss_pickModeByName("counter_camin");
        else
            attack = boss_pickModeByName("counter_camout");
        boss_bossBase *object = base(self);
        self->stateAfterAttack = self->bossState;
        self->attacks = Random_int(gameRandom, 1, 3);
        switch (attack) {
        case 0:
            boss_bossBase_setState(object, BLUE_SHOTGUN, true);
            break;
        case 1:
            boss_bossBase_setState(object, BLUE_SHORT_SHOTGUN, true);
            break;
        case 2:
            boss_bossBase_setState(object, BLUE_DYNAMITE, true);
            break;
        case 3:
            self->stepDelay = 1.0f;
            break;
        }
    }
    boss_Blue_drive(self);
}

/* matching device: calls of abs, where the compiler would write its own code */
s32 distanceOf(s32) asm("abs");

/* State 8: drives at the speed moveTurbo, for 5 seconds at least, to that one of the crossings (2, 0), (0, 2) and (2, 2) that
 * has most cells between it and the player, brakes there and is tired. The list has (2, 0) two times and neither (4, 2) nor
 * (2, 4). */
void boss_Blue_stateEscape(boss_Blue *self)
{
    self->chasesPlayer = false;
    self->goesToTarget = true;
    switch (activeStep(self)) {
    case -1:
        break;
    case 0: {
        boss_Attachment_stop(&self->driveSound);
        boss_Attachment_start(&self->dashSound);
        self->cooldown = 2.0f;
        playAll(self, "Dash");
        /* matching device: hold the half second in f4, so that the division stays, and read the size into f2 first */
        register f32 time asm("$f4") = 0.5f;
        asm("" : "+f"(time));
        register f32 size asm("$f2") = self->fade[DRIVE_SMOKE].value;
        asm("" : "+f"(size));
        (volatile f32 &)self->fade[DRIVE_SMOKE].target = 0.0f;
        self->fade[DRIVE_SMOKE].time = time;
        self->fade[DRIVE_SMOKE].rate = -size / time;
        self->fade[DASH_SMOKE].target = 1.0f;
        self->fade[DASH_SMOKE].time = 1.0f;
        self->fade[DASH_SMOKE].rate = 1.0f - self->fade[DASH_SMOKE].value;
        /* matching device: read the speed into f3 after that */
        register f32 speed asm("$f3") = (volatile f32 &)self->moveTurbo;
        self->targetSpeed = speed;
        f32 farthest;
        /* matching device: the 0 at the beginning is copied from the target after both stores */
        asm("mov.s %0,%1" : "=f"(farthest)
            : "f"((volatile f32 &)self->fade[DRIVE_SMOKE].target), "m"(self->targetSpeed), "m"(self->fade[DRIVE_SMOKE].time));
        Point player = boss_getPlayerPosition();
        s32 x = boss_FloatTable_findLevel(boss_BlueField_getTable(), 0, player[0]);
        s32 z = boss_FloatTable_findLevel(boss_BlueField_getTable(), 1, player[2]);
        s32 index = 0;
        const s32 xs[] = { 2, 0, 2, 2 };
        const s32 zs[] = { 0, 2, 0, 2 };
        for (s32 i = 0; i < 4; ++i) {
            f32 distance = distanceOf(x - xs[i]) + distanceOf(z - zs[i]);
            if (distance > farthest) {
                farthest = distance;
                index = i;
            }
        }
        self->targetCell.x = xs[index];
        self->targetCell.z = zs[index];
        boss_bossBase_advance(base(self), BOSS_STEP);
        self->stepDelay = 5.0f;
        boss_HitReaction_setAddsUp(&self->damage, 1);
        boss_HitReaction_setFlinches(&self->damage, 1);
        break;
    }
    case 1:
        if (!DIFFERENT(self->cell, self->targetCell))
            boss_bossBase_advance(base(self), BOSS_STEP);
        break;
    case 2: {   /* brakes as in state 4 */
        boss_bossBase *object = base(self);
        f32 rate = (self->speed * 0.0062499996f + 0.2f) <? 1.0f;
        setMotionRate(self, rate);
        self->speed -= self->frameTime * 10.0f;
        self->targetSpeed = 0.0f;
        if (self->speed <= 10.0f) {
            setMotionRate(self, 1.0f);
            boss_bossBase_setStep(object, 3);
        }
        self->unknown_2148 = 1.0f;
        break;
    }
    case 3:
        self->speed = 0.0f;
        boss_bossBase_setState(base(self), BLUE_WAIT, true);
        break;
    }
    boss_Blue_drive(self);
}

/* State 16 and 17: he falls 15 units forward in 1.5 seconds, the smoke ends, no more enemies are created.
 * matching device: a macro, because an inline function moves the numbers at the beginning of the step. */
#define FALL_FROM_MOTORCYCLE(self, damage, duration, voiceDelay) do {                                      \
    f32 time = 0.5f, zero = 0.0f;                                                                          \
    /* matching device: volatile keeps the order of these three stores */                                  \
    (volatile f32 &)self->fade[DRIVE_SMOKE].time = time;                                                   \
    self->fade[DRIVE_SMOKE].target = zero;                                                                 \
    (volatile f32 &)self->fade[DASH_SMOKE].target = zero;                                                  \
    self->fade[DRIVE_SMOKE].rate = -self->fade[DRIVE_SMOKE].value / time;                                  \
    self->fade[DASH_SMOKE].time = time;                                                                    \
    self->fade[DASH_SMOKE].rate = -self->fade[DASH_SMOKE].value / time;                                    \
    boss_HitReaction_setAddsUp(damage, 0);                                                                              \
    boss_HitReaction_setFlinches(damage, 0);                                                                              \
    boss_Attachment_startAfter(&self->voiceGecchu, voiceDelay);                                                         \
    u128 target = scaled(bits(self->direction), 15.0f);                                                    \
    self->fall.time = duration;                                                                            \
    u128 way = sub(target, bits(self->fall.value));                                                        \
    bits(self->fall.target) = target;                                                                      \
    bits(self->fall.rate) = scaled(way, 0.66666662693f);                                                   \
    boss_setEnemiesAllowed(0);                                                                                      \
} while (0)

/* State 16, without energy: he falls, the picture becomes white, all enemies disappear. He lies there until the net gets him. */
void boss_Blue_stateDefeated(boss_Blue *self)
{
    switch (activeStep(self)) {
    case -1:
        break;
    case 0: {
        if (!boss_isPlayerAlive()) {
            boss_bossBase_setState(base(self), BLUE_PREPARING, true);
            break;
        }
        f32 duration = 1.5f;
        boss_DamageMeter *damage = &self->damage;
        boss_Attachment_stop(&self->driveSound);
        boss_Attachment_stop(&self->dashSound);
        boss_Attachment_start(&self->unnamedEffect);
        boss_Attachment_start(&self->defeatEffect);
        boss_Attachment_startAfter(&self->voiceZyukka, 2.0f);
        self->speed = 0.0f;
        boss_bossBase_advance(base(self), BOSS_STEP);
        playAll(self, "KO");
        FALL_FROM_MOTORCYCLE(self, damage, duration, 8.0f);
        boss_beginFlagEvent();
        screenFade_toWhite(1.3f);
        boss_holdPlayer();
        self->stepDelay = duration;
        break;
    }
    case 1: {
        s32 kinds[4];
        self->fall.time = 0.0f;
        bits(self->fall.value) = scaled(bits(self->direction), 15.0f);
        screenFade_fromWhite(0.5f);
        boss_releasePlayer();
        EntityKinds_constructFromFour(kinds, ENTITY_ENEMY, 0, 0, 0);
        entities_killKinds(kinds[0]);
        boss_bossBase_advance(base(self), BOSS_STEP);
        break;
    }
    case 2:
        boss_endFlagEvent();
        break;
    }
}

/* State 17, below the threshold: he falls like in state 16, after 1.5 seconds the demo begins. */
s32 boss_Blue_stateBeforeDemo(boss_Blue *self)
{
    switch (activeStep(self)) {
    case -1:
        break;
    case 0: {
        f32 duration = 1.5f;
        boss_DamageMeter *damage = &self->damage;
        boss_Attachment_stop(&self->driveSound);
        boss_Attachment_stop(&self->dashSound);
        boss_Attachment_start(&self->unnamedEffect);
        boss_Attachment_start(&self->defeatEffect);
        self->speed = 0.0f;
        boss_bossBase_advance(base(self), BOSS_STEP);
        playAll(self, "KO");
        FALL_FROM_MOTORCYCLE(self, damage, duration, 5.0f);
        self->stepDelay = duration;
        self->cooldown = 3.0f;
        break;
    }
    case 1:
        boss_bossBase_setState(base(self), BLUE_DEMO, true);
        break;
    }
}

}

/* ---- Blue on his motorcycle: driving and attacks ---- */

/* matching device: the curve with the matrices as quadwords, and with a constructor */
struct NewCurve {
    struct Rows {
        s128 row[4];
    } basis[2];
    s128 point, tangent;
    void *coefficients;
    f32 t;
    s32 flags, closed;

    NewCurve(s128 start, s128 middle, s128 end)
    {
        Matrix_construct(&basis[0]);
        Matrix_construct(&basis[1]);
        Curve_setThreePoints((boss_Curve *)this, start, middle, end, 0);
    }
};

/* The border number i between the cells, in units of length. */
static inline f32 cellBorder(s32 i)
{
    return boss_readFloat(Exdbboss_float_tbl_getRow(boss_BlueField_getTable(), 2) + 0x24, i);
}

/* A curve through the present cell: from the edge where he came in, around the middle, to the edge where he leaves. For the
 * way back both ends change places.
 * matching device: always_inline, two uses in one function share their places on the stack */
static inline void makeWay(boss_Blue *self, u8 from, u8 to) __attribute__((always_inline));
static inline void makeWay(boss_Blue *self, u8 from, u8 to)
{
    NewCurve *way = (NewCurve *)&self->way;
    s128 start = boss_Blue_getCellEdge(self, from);
    f32 x = cellBorder(self->cell.x);
    x = (x + cellBorder(self->cell.x + 1)) * 0.5f;
    f32 z = cellBorder(self->cell.z);
    z = (z + cellBorder(self->cell.z + 1)) * 0.5f;
    s128 middle = simd_Vector_make(x, 0, z, 0);
    s128 end = boss_Blue_getCellEdge(self, to);
    *way = NewCurve(start, middle, end);
}

static inline f32 absolute(f32 v)
{
    /* matching device: the absolute value before the conversion to an integer */
    asm("abs.s %0,%1" : "=f"(v) : "f"(v));
    return v;
}

/* The point of the curve that he has reached. */
static inline s128 wayPoint(boss_Blue *self)
{
    return bool(self->way.flags & 1) ? (s128 &)self->way.point : Curve_calculatePoint(&self->way);
}

/* matching device: the directions as points with components */
static inline Point &direction(s32 i) { return ((Point *)boss_BlueField_directions)[i]; }

extern "C" {

/*
 * Moves him on by one frame. He follows a curve through the present cell of the streets and sways around it, 10 to 30 units
 * away and the faster the faster he drives. When he comes into a crossing he makes the curve around the corner. When he
 * comes into a street, he chooses the way that he takes at its end: by chance with the weights of the table, or, while he
 * chases the player or goes to a cell, the open way that brings him nearest to it. The speed goes to targetSpeed in about a
 * second. Each second costs staminaTurbo of the stamina.
 */
void boss_Blue_drive(boss_Blue *self)
{
    Point position, target;
    if (isPaused(self))
        return;

    self->moves = 1;
    f32 speed = (self->targetSpeed - self->speed) * self->frameTime + self->speed;
    self->speed = speed;

    f32 sx = fastSin(self->swayAngle);
    f32 sz = fastCos(self->swayAngle);
    s128 first = scaled(m2c_ee_vec4_bits(sx, 0, sz, 0), 20.0f);
    (s128 &)self->sway = first;

    f32 cx = fastCos(self->swayAngle * 1.3f);
    f32 cz = fastSin(self->swayAngle * 1.3f);
    s128 second = scaled(vector(cx, 0.0f, cz, 0.0f), 10.0f);
    bits(self->sway) = add(first, second);
    self->swayAngle += self->speed * self->frameTime * 0.01f;

    s32 atEnd = Curve_move(&self->way, speed * self->frameTime);
    s128 point = wayPoint(self);
    s128 old = (s128 &)self->roadPosition;
    VuFloats from = (VuFloats)old;
#ifdef VERSION_SCPS_15096
    /* matching device: load the position before the point is moved */
    asm("" : "+r"(point) : "j"(from));
#endif
    VuFloats to = (VuFloats)point;
    VuFloats way = __builtin_mips5900_vsub(15, to, from, to);
    /* matching device: calculate the difference again after its length was tested */
    asm("" : "+j"(to));
    if (length((u128)way) > 0.1f) {
        VuFloats again = __builtin_mips5900_vsub(15, to, from, to);
        self->direction = (simd::Vector)normalized((u128)again);
    }
#ifndef VERSION_SCPS_15096
    (s128 &)self->olderPosition = (s128 &)self->lastPosition;
    (s128 &)self->lastPosition = old;
#endif
    if (atEnd)
        (s128 &)self->roadPosition = add(old, scaled(scaled(bits(self->direction), speed), self->frameTime));
    else
        (s128 &)self->roadPosition = point;

    self->stamina -= self->staminaTurbo * self->frameTime;
    position.q = bits(self->roadPosition);
    f32 px = position[0];
    s32 x = boss_FloatTable_findLevel(boss_BlueField_getTable(), 2, px);
    f32 pz = position[2];
    s32 z = boss_FloatTable_findLevel(boss_BlueField_getTable(), 3, pz);
    self->previousCell.x = self->cell.x;
    self->previousCell.z = self->cell.z;
    self->cell.x = x;
    self->cell.z = z;
    if (DIFFERENT(self->previousCell, self->cell)) {
        u8 oddX = bool(x & 1);
        u8 oddZ = bool(z & 1);
        if (!oddX && !oddZ) {
            wayInOf(self) = wayOutOf(self);
            wayOutOf(self) = nextWayOf(self);
            makeWay(self, 0, 1);
        }
        if (oddX != oddZ) {
            boss_BlueCrossing *crossing = boss_BlueField_findCrossing(self->cell.x, self->cell.z,
                                                                     self->previousCell.x, self->previousCell.z);
            if (crossing) {
                s32 drawn = boss_pickWeighted(crossing->weight, 4);
                wayInOf(self) = wayOutOf(self);
                nextWayOf(self) = direction(drawn);
                s32 targetX, targetZ;
                s32 best = -1, distance = 100;
                if (!self->chasesPlayer) {
                    if (!self->goesToTarget)
                        goto makeCurve;
                    targetX = self->targetCell.x;
                    targetZ = self->targetCell.z;
                } else {
                    target.q = boss_getPlayerPosition();
                    f32 tx = target[0];
                    targetX = boss_FloatTable_findLevel(boss_BlueField_getTable(), 0, tx);
                    f32 tz = target[2];
                    targetZ = boss_FloatTable_findLevel(boss_BlueField_getTable(), 1, tz);
                }
                for (s32 i = 0; i < 4; i++) {
                    s32 dx = x - (s32)wayOutOf(self)[0] - (s32)direction(i)[0] - targetX;
                    s32 dz = z - (s32)wayOutOf(self)[2] - (s32)direction(i)[2] - targetZ;
                    s32 d = (s32)absolute(dx) + (s32)absolute(dz);
                    if (crossing->weight[i] && d < distance) {
                        distance = d;
                        best = i;
                    }
                }
                if (best != -1)
                    nextWayOf(self) = direction(best);
            }
        makeCurve:
            makeWay(self, 0, 1);
        }
    }

#ifndef VERSION_SCPS_15096
    /* At the end of a curve he goes to the middle between the last position and the first point of the next curve. */
    if (atEnd) {
        Curve_move(&self->way, speed * self->frameTime);
        VuFloats end = (VuFloats)wayPoint(self);
        u128 sum = add(scaled((u128)self->lastPosition, 1.0f), scaled((u128)end, 1.0f));
        (s128 &)self->roadPosition = scaled(sum, 0.5f);
        self->way.t = 0.0f;
        self->way.flags = 0;
    }
#endif
}

}

/* The size of a monkey that is caught: trembles for 0.3 seconds, is sucked into the net from 0.9 to 1.3 seconds, thin and up to
 * 4 times as high. After that the object is removed. */
template <class Boss> static inline void shrinkIntoNet(Boss *self)
{
    f32 time = boss_bossBase_getTime(base(self), BOSS_STATE);
    if (time < 0.3f) {
        f32 angle = fastSin(time * 5.235987f) * 6.2831855f;
        f32 x = 1.25f - fastCos(angle) * 0.25f;
        f32 y = fastCos(angle) * 0.25f + 0.75f;
        bits(self->scale) = vectorQuadZw(x, y, x, 1.0f);
    } else if (time < 0.9f) {
        bits(self->scale) = splat(1.0f);
    } else if (time < 1.3f) {
        Puppet_setContext(body(self), 11);
        f32 angle = (time - 0.9f) * 3.9269905f;
        f32 side = fastCos(angle);
        f32 x = side * side * 0.5f;
        f32 vertical = fastCos(angle);
        f32 y = 4.0f - vertical * vertical * 3.0f;
        bits(self->scale) = vectorQuadZw(x, y, x, 1.0f);
    } else {
        Entity_kill(base(self));
    }
}

extern "C" {

/* State 18. */
s32 boss_Blue_stateCaught(boss_Blue *self)
{
    shrinkIntoNet(self);
}

/* A shot at the player with shotGunBullet bullets. A vector of the length shotGunDiffusion in a random direction is added to the
 * direction (length 1) of each one. If the player
 * is more than 60 degrees away from where the gun points, he shoots where it points. */
void boss_Blue_fireShotgun(boss_Blue *self)
{
    ShotMatrix muzzle = shotMatrix(self->gun, "mark_blu_gun_top");
    s128 position = (s128)muzzle.row[3];
    VuFloats along = transformed(&muzzle, (VuFloats)vector(-1.0f, 0.0f, 0.0f, 0.0f));
    s128 direction = boss_getDirectionToPlayer(position);
    if (boss_getCosine((s128)along, direction) < 0.5f)
        direction = (s128)along;
    boss_Effect_setPosition(&self->muzzleFlash, position);
    boss_Attachment_start(&self->muzzleFlash);
    for (s32 i = 0; i < self->shotGunBullet; ++i) {
        VuFloats away = (VuFloats)randomDirectionInSpace();
        away = __builtin_mips5900_vmulf(15, away, self->shotGunDiffusion, away);
        VuFloats way = __builtin_mips5900_vadd(15, (VuFloats)direction, away, away);
        simd::Octaword name = Octaword_fromText("blue_shotgun");
        Bullet_create(&name, "blue_shotgun", position, (s128)way, base(self));
    }
    boss_Attachment_start(boss_pickSound(0, &self->voiceKurae, &self->voiceKurae, &self->voiceKurae, &self->voiceUgokuna, 0));
    boss_Attachment_start(&self->gunshotSound);
}

/* Launches dynamite from start to target: the greatest height and the gravity give the time and the speed.
 * matching device: always_inline, the body is above the limit of the compiler */
static inline void throwDynamite(boss_Dinamite *dynamite) __attribute__((always_inline));
static inline void throwDynamite(boss_Dinamite *dynamite)
{
    u128 start = bits(dynamite->start);
    bits(dynamite->origin) = start;
    boss_Throw *flight = &dynamite->flight;
    dynamite->flight.end = 0.0f;
    dynamite->flight.gravity = dynamite->gravity;
    dynamite->flight.peak = dynamite->peak;
    VectorElement source = { (u128 *)&dynamite->start, 1 };
    dynamite->flight.start = simd_Vector_get(start, source.index);
    dynamite->flight.time = dynamite->throwTime;
    boss_Throw_solve(flight, 2);
    bits(dynamite->velocity) = scaled(sub(bits(dynamite->target), bits(dynamite->start)), 1.0f / dynamite->flight.time);
    VectorElement upwards;
    simd_VectorElement_construct(&upwards, (u128 *)&dynamite->velocity, 1);
    s32 index = upwards.index;
    u128 *velocity = upwards.vector;
    *velocity = simd_Vector_with(*velocity, index, dynamite->flight.speed);
    boss_bossBase_setState(dynamite, DINAMITE_THROWN, true);
}

/* Whether the player stands on a block: more than 50 units high and in a cell with two odd numbers. */
static inline bool playerOnBlock()
{
    Point player = boss_getPlayerPosition();
    s32 x = boss_FloatTable_findLevel(boss_BlueField_getTable(), 0, player[0]);
    s32 z = boss_FloatTable_findLevel(boss_BlueField_getTable(), 1, player[2]);
    bool oddX = x & 1;
    bool oddZ = z & 1;
    if (player[1] > 50.0f && oddX && oddZ)
        return true;
    return false;
}

/*
 * Throws the dynamite in his hand. Where to, depends on the distance of the player, on whether he sees him and on whether
 * the player stands on a block:
 *   more than 600   200 units high; if he sees him, up to 30 units beside him; on a block exactly at him; else not at all
 *   200 to 600      on a block 100 high, at him; else 50 high, up to 30 beside him
 *   less than 200   on a block 100 high, at him; else 30 high, only if he sees him: at him, or, if the player is behind him, at
 *                   his own feet
 * Dynamite that splits flies 120 units high.
 */
void boss_Blue_throwDynamite(boss_Blue *self)
{
    simd::Octaword name;
    /* matching device: copy the first half of the name through t7 */
    register s128 first asm("t7") = self->dynamite.lo;
    s128 second = self->dynamite.hi;
    ((s128 *)&name)[0] = first;
    ((s128 *)&name)[1] = second;
    boss_Dinamite *dynamite = (boss_Dinamite *)entities_find(&name);
    if (!dynamite)
        return;
    bool seen = seesPlayer(self);
    s32 side = boss_Blue_getPlayerSide(self);
    Point player = boss_getPlayerPosition();
    s32 x = boss_FloatTable_findLevel(boss_BlueField_getTable(), 0, player[0]);
    s32 z = boss_FloatTable_findLevel(boss_BlueField_getTable(), 1, player[2]);
    f32 distance = boss_getDistanceToPlayer(bits(self->origin));
    bool oddX = x & 1;
    bool oddZ = z & 1;
    bool onBlock = player[1] > 50.0f && oddX && oddZ;
    f32 height = 100.0f;
    u128 target;
    if (distance > 600.0f) {
        height = 200.0f;
        if (seen)
            target = add(boss_getPlayerPosition(), scaled(randomDirectionInSpace(), 30.0f));
        else if (onBlock)
            target = boss_getPlayerPosition();
        else
            return;
    } else if (distance > 200.0f) {
        if (onBlock) {
            target = boss_getPlayerPosition();
        } else {
            height = 50.0f;
            target = add(boss_getPlayerPosition(), scaled(randomDirectionInSpace(), 30.0f));
        }
    } else if (onBlock) {
        target = boss_getPlayerPosition();
    } else {
        height = 30.0f;
        if (!seen)
            return;
        if (side == BLUE_BEHIND)
            target = add(bits(self->origin), scaled(randomDirectionInSpace(), 10.0f));
        else
            target = boss_getPlayerPosition();
    }
    if (dynamite->splits)
        height = 120.0f;
    bits(dynamite->target) = target;
    dynamite->peak = height;
    throwDynamite(dynamite);
    boss_Attachment_start(&self->throwSound);
}

/* If the player stands on a block, begins the dynamite attack with one or two throws. */
void boss_Blue_attackPlayerOnBlock(boss_Blue *self)
{
    if (playerOnBlock()) {
        s32 count = Random_int(gameRandom, 1, 3);
        self->stateAfterAttack = self->bossState;
        self->attacks = count;
        boss_bossBase_setState(base(self), BLUE_DYNAMITE, true);
    }
}

/*
 * Whether he shall turn round: the cosine between his direction and the one to the player is below turnAngleLimitPlayer, the
 * player is farther away than turnMinimumDistance, the camera looks at him (cosine above turnAngleLimitCamera) and nothing stands
 * between them. The first test should find a player behind him, but with the default 2.5 it is always true.
 */
s32 boss_Blue_shouldTurn(boss_Blue *self)
{
    if (!(boss_getCosine(bits(self->direction), boss_getDirectionToPlayer(bits(self->origin))) < self->turnAngleLimitPlayer))
        return 0;

    s32 far = boss_getDistanceToPlayer(bits(self->origin)) > self->turnMinimumDistance;
    /* matching device: keep the test as a byte, and a new value for the result after it */
    asm("" : "+r"(far));
    asm("" : : : "v0");
    if (!(u8)far)
        return 0;

    u128 camera = boss_getCameraPosition();
    u128 view = boss_getViewDirection();
    u128 toBoss = normalized(sub(bits(self->origin), camera));
    if (boss_getCosine(view, toBoss) > self->turnAngleLimitCamera) {
        if (seesPlayer(self))
            return 1;
    }
    return 0;
}

/* The middle of that edge of the present cell where he goes out, or where he came in. */
u128 boss_Blue_getCellEdge(boss_Blue *self, u8 out)
{
    s32 x, z;
    if (out) {
        x = (s32)wayOutOf(self)[0];
        z = (s32)wayOutOf(self)[2];
    } else {
        x = -(s32)wayInOf(self)[0];
        z = -(s32)wayInOf(self)[2];
    }
    f32 edgeX = 0.0f;
    f32 edgeZ = 0.0f;

    switch (x) {
    case -1:
        edgeX = cellBorder(self->cell.x + 1);
        break;
    case 1:
        edgeX = cellBorder(self->cell.x);
        break;
    case 0: {
        f32 first = cellBorder(self->cell.x);
        edgeX = (first + cellBorder(self->cell.x + 1)) * 0.5f;
        break;
    }
    }
    switch (z) {
    case -1:
        edgeZ = cellBorder(self->cell.z + 1);
        break;
    case 1:
        edgeZ = cellBorder(self->cell.z);
        break;
    case 0: {
        f32 first = cellBorder(self->cell.z);
        edgeZ = (first + cellBorder(self->cell.z + 1)) * 0.5f;
        break;
    }
    }
    return vector(edgeX, 0.0f, edgeZ, 0.0f);
}

/* The rest of a division, with the sign of a. matching device: cut off the fraction in the floating point registers. */
static inline f32 remainder(f32 a, f32 b)
{
    f32 count = a / b;
    asm("cvt.w.s %0,%0\n\tcvt.s.w %0,%0" : "+f"(count));
    return a - count * b;
}

/* Brings an angle between -pi and pi. */
static inline f32 wrapAngle(f32 angle)
{
    if (angle < 0.0f)
        return remainder(angle - 3.1415927f, 6.2831855f) + 3.1415927f;
    angle += 3.1415927f;
    angle = remainder(angle, 6.2831855f);
    return angle - 3.1415927f;
}

/* Where the player is, seen from him. The borders are at 0.76 and 2.3 radians, about 44 and 132 degrees. */
s32 boss_Blue_getPlayerSide(boss_Blue *self)
{
    LoosePoint toPlayer;
    toPlayer.q = boss_getDirectionToPlayer(bits(self->origin));
    LoosePoint &facing = (LoosePoint &)self->direction;
    f32 own = boss_Blue_atan2(facing[0], facing[2]);
    f32 angle = wrapAngle(boss_Blue_atan2(toPlayer[0], toPlayer[2]) - own);
    if (angle < -2.3f)
        return BLUE_BEHIND;
    if (angle < -0.76f)
        return BLUE_LEFT;
    if (angle < 0.76f)
        return BLUE_FRONT;
    if (angle < 2.3f)
        return BLUE_RIGHT;
    return BLUE_BEHIND;
}

static inline VuFloats opposite(VuFloats v)
{
    VuFloats zero = __builtin_mips5900_vsub(15, vuUnitW, vuUnitW, vuUnitW);
    return __builtin_mips5900_vsub(15, zero, v, zero);
}

/* Runs the present curve backwards: its ends change places, the way that he has made is now the rest, and both directions
 * are the opposite ones. */
static inline void reverseWay(boss_Blue *self)
{
    f32 t = self->way.t;
    makeWay(self, 1, 0);
    self->way.t = 1.0f - t;
    self->way.flags = 0;
    VuFloats in = (VuFloats)wayInOf(self).q;
    VuFloats out = (VuFloats)wayOutOf(self).q;
    VuFloats newIn = opposite(out);
    VuFloats newOut = opposite(in);
    wayInOf(self).q = (s128)newIn;
    wayOutOf(self).q = (s128)newOut;
}

/* matching device: a cell without the union, for the order of loads and stores */
struct PlainCell {
    s32 x, z;
};

static inline LoosePoint &looseWayOut(boss_Blue *self) { return (LoosePoint &)self->wayOut; }
static inline LoosePoint &looseDirection(s32 i) { return ((LoosePoint *)boss_BlueField_directions)[i]; }

/* He has turned round: drives back on the present curve. Between two crossings he chooses the open way that brings him
 * nearer to the player. */
void boss_Blue_turnRound(boss_Blue *self)
{
    LoosePoint position, target;
    position.q = bits(self->roadPosition);
    f32 px = position[0];
    s32 x = boss_FloatTable_findLevel(boss_BlueField_getTable(), 2, px);
    f32 pz = position[2];
    s32 z = boss_FloatTable_findLevel(boss_BlueField_getTable(), 3, pz);
    PlainCell &before = (PlainCell &)self->previousCell;
    PlainCell &now = (PlainCell &)self->cell;
    before.x = now.x - (s32)looseWayOut(self)[0];
    before.z = now.z - (s32)looseWayOut(self)[2];
    u8 oddX = bool(x & 1);
    u8 oddZ = bool(z & 1);
    if (!oddX && !oddZ)
        reverseWay(self);
    if (oddX != oddZ) {
        boss_BlueCrossing *crossing = boss_BlueField_findCrossing(self->cell.x, self->cell.z,
                                                                 self->previousCell.x, self->previousCell.z);
        if (crossing) {
            s32 drawn = boss_pickWeighted(crossing->weight, 4);
            wayInOf(self) = wayOutOf(self);
            nextWayOf(self) = direction(drawn);
            s32 best = -1, distance = 100;
            target.q = boss_getPlayerPosition();
            f32 tx = target[0];
            s32 targetX = boss_FloatTable_findLevel(boss_BlueField_getTable(), 0, tx);
            f32 tz = target[2];
            s32 targetZ = boss_FloatTable_findLevel(boss_BlueField_getTable(), 1, tz);
            for (s32 i = 0; i < 4; i++) {
                s32 dx = x - (s32)looseWayOut(self)[0] - (s32)looseDirection(i)[0] - targetX;
                s32 dz = z - (s32)looseWayOut(self)[2] - (s32)looseDirection(i)[2] - targetZ;
                s32 d = (s32)absolute(dx) + (s32)absolute(dz);
                if (crossing->weight[i] && d < distance) {
                    distance = d;
                    best = i;
                }
            }
            if (best != -1)
                nextWayOf(self) = direction(best);
        }
        reverseWay(self);
    }
}

}

/* ---- Blue on foot ---- */

/* As activeStep(boss_Blue *). */
static inline s32 activeStep(boss_Blue2 *self)
{
    s32 step = -1;
    if (!self->awaitsMotion && !(self->stepDelay > 0.0f))
        step = self->step;
    return step;
}

/* From a base class back to the object, for the functions named _thunk. */
#define FROM2(distance) ((boss_Blue2 *)((u8 *)self - (distance)))

extern "C" {

const char *boss_Blue2_getStateName(boss_Blue2 *, s32 state)
{
    if (state < 7)
        return boss_Blue2_stateNames[state];
    return 0;
}

static inline void destroyBlue2(boss_Blue2 *self) __attribute__((always_inline));
static inline void destroyBlue2(boss_Blue2 *self)
{
    setTables(self);
    self->damage.vtable = boss_Part_vtable;
    boss_Energy_destruct(&self->energy);
    boss_ColorFlash_destruct(&self->flash);
    boss_Sound_destruct(&self->gatlingEndSound);
    boss_Sound_destruct(&self->gatlingSound);
    boss_Sound_destruct(&self->voiceGecchu);
    boss_Sound_destruct(&self->voiceZikanda);
    boss_Sound_destruct(&self->voiceKurae);
    boss_Sound_destruct(&self->voiceZyukka);
    boss_Sound_destruct(&self->voiceKizuwo);
    boss_Sound_destruct(&self->voiceSaigo);
    boss_Sound_destruct(&self->voiceKiken);
    boss_Effect_destruct(&self->defeatEffect);
    boss_Effect_destruct(&self->muzzleFlash);
    boss_Effect_destruct(&self->lamp.light[2]);
    boss_Effect_destruct(&self->lamp.light[1]);
    boss_Effect_destruct(&self->lamp.light[0]);
    self->demoCamera.vtable = ModelEvent_vtable;
    destructBase(self);
}

void boss_Blue2_destruct(boss_Blue2 *self)
{
    destroyBlue2(self);
}

void boss_Blue2_delete(boss_Blue2 *self)
{
    destroyBlue2(self);
    _ZdlPv(self);
}

/* Removes the gatling gun and the sound of the demo, and switches the lamp off. */
void boss_Blue2_onKill(boss_Blue2 *self)
{
    boss_bossBase_releaseModels(self);
    boss_Puppet *gatling = self->gatling;
    if (gatling != 0) {
        Puppet_destruct_base(gatling);
        _ZdlPv(gatling);
    }
    boss_Stream *stream = self->stream;
    self->gatling = 0;
    if (stream != 0) {
        boss_Stream_stop(stream);
        _ZdlPv(stream);
    }
    self->stream = 0;
    boss_Lamp_remove(&self->lamp);
    boss_Attachment_stop(&self->gatlingSound);
}

void boss_Blue2_onPlayerHurt(boss_Blue2 *self) { boss_Attachment_start(&self->voiceKizuwo); }
void boss_Blue2_onPlayerHurt_thunk(boss_PlayerListener *self) { boss_Blue2_onPlayerHurt(FROM2(0x128)); }

/* The player is dead: Blue stops. */
void boss_Blue2_onPlayerDead(boss_Blue2 *self)
{
    boss_Attachment_start(&self->voiceSaigo);
    boss_bossBase_setState(self, BLUE2_PREPARING, true);
}

void boss_Blue2_onPlayerDead_thunk(boss_PlayerListener *self) { boss_Blue2_onPlayerDead(FROM2(0x128)); }

/* Flashes after a hit, more strongly from power 10 on. */
void boss_Blue2_onDamage(boss_Blue2 *self, f32 power)
{
    if (self->bossState == BLUE2_DOWN)
        return;
    if (power >= 10.0f)
        boss_ColorFlash_start(&self->flash, colorFlash_getDamageKeys(), 0.7f, 1.25f);
    else
        boss_ColorFlash_start(&self->flash, colorFlash_getDamageKeys(), 0.5f, 1.0f);
}

void boss_Blue2_onDamage_thunk(boss_DamageListener *self, f32 power) { boss_Blue2_onDamage(FROM2(0x12C), power); }

/* The states. For those with s32 and no return statement see the states of boss_Blue; boss_Blue2_doUpdate is of the same kind. */
void boss_Blue2_stateDemo(boss_Blue2 *self);
void boss_Blue2_stateShoot(boss_Blue2 *self);
s32 boss_Blue2_stateRest(boss_Blue2 *self);
void boss_Blue2_stateDown(boss_Blue2 *self);
s32 boss_Blue2_stateCaught(boss_Blue2 *self);
void boss_Blue2_stateReturn(boss_Blue2 *self);

/*
 * One frame: the state, then the point at which he aims goes on to the player (5 units above his feet) by 4 times the distance
 * and 20 units in a second. When duelTimeMax is over, he goes back to the motorcycle in the next rest.
 */
s32 boss_Blue2_doUpdate(boss_Blue2 *self)
{
    if (!paused(self) && self->gatling)
        boss_Puppet_update(self->gatling);
    boss_HitReaction_report(&self->damage, (boss_DamageListener *)((u8 *)self + 0x12C));
    switch (self->bossState) {
    case BLUE2_PREPARING:
        break;
    case BLUE2_DEMO:
        boss_Blue2_stateDemo(self);
        break;
    case BLUE2_SHOOT:
        boss_Blue2_stateShoot(self);
        break;
    case BLUE2_REST:
        boss_Blue2_stateRest(self);
        break;
    case BLUE2_DOWN:
        boss_Blue2_stateDown(self);
        break;
    case BLUE2_CAUGHT:
        boss_Blue2_stateCaught(self);
        break;
    case BLUE2_RETURN:
        boss_Blue2_stateReturn(self);
        break;
    }

    VuFloats goal = (VuFloats)boss_getPlayerPosition();
    VuFloats up = (VuFloats)vectorZwXy(0.0f, 5.0f, 0.0f, 0.0f);
    goal = __builtin_mips5900_vadd(15, goal, up, goal);
    VuFloats way = __builtin_mips5900_vsub(15, goal, self->aim, goal);
    way = __builtin_mips5900_vmulf(15, way, self->frameTime, way);
    way = __builtin_mips5900_vmulf(15, way, 4.0f, way);
    self->aim = __builtin_mips5900_vadd(15, self->aim, way, way);
    goal = __builtin_mips5900_vsub(15, goal, self->aim, goal);
    VuFloats step = unitVector(goal);
    step = __builtin_mips5900_vmulf(15, step, self->frameTime, step);
    step = __builtin_mips5900_vmulf(15, step, 20.0f, step);
    self->aim = __builtin_mips5900_vadd(15, self->aim, step, step);

    boss_PlayerEnergy_watch(&self->playerEnergy, (boss_PlayerListener *)((u8 *)self + 0x128));
    boss_ColorFlash_update(&self->flash);
    boss_Lamp_setEnergy(&self->lamp, energyRatio(self));
    if (body(self) && self->bossState != BLUE2_DOWN)
        Puppet_updateSimulations(body(self));
    self->duelTime += self->frameTime;
    if (self->duelTimeMax <= self->duelTime && self->bossState == BLUE2_REST)
        boss_bossBase_setState(self, BLUE2_RETURN, true);
}

/* Both models stand and look like the object; in the demo the motion of the model has the place in it. While he lies on the
 * ground the net finds him in a box of 20 units behind the gun. */
void boss_Blue2_doPreDraw(boss_Blue2 *self)
{
    Puppet_setDirection(body(self), bits(self->direction));
    Puppet_setDirection(self->gatling, bits(self->direction));
    u128 size = vector(1.8f, 1.8f, 1.8f, 0.0f);
    Placement matrix = placementOf(self);
    if (self->bossState == BLUE2_DEMO)
        matrix = noPlacement();
    place(self->gatling, matrix, (u128 *)&self->origin);
    self->gatling->scale = size;
    boss_Puppet_placeModel(self->gatling);
    place(body(self), matrix, (u128 *)&self->origin);
    if (self->bossState != BLUE2_DEMO) {
        body(self)->scale = size;
        boss_Puppet_placeModel(body(self));
    }
    if (self->bossState != BLUE2_DOWN)
        showOnRadar(add(bits(self->origin), vector(0.0f, 15.0f, 10.0f, 0.0f)));
    else
        showOnRadar(add(bits(self->origin), vector(0.0f, 10.0f, 0.0f, 0.0f)));
    boss_Puppet_placeModel(self->gatling);
    if (self->bossState == BLUE2_DOWN && !screenFade_isBusy()) {
        u128 box = vector(20.0f, 20.0f, 20.0f, 0.0f);
        enterPlacedBox(8, sub(bits(self->origin), scaled(bits(self->direction), 10.0f)), noPlacement(), box, self, 0);
    }
    boss_ColorFlash_apply(&self->flash);
}

/* The part "monkey", see boss_Blue_query. */
void *boss_Blue2_query(boss_Blue2 *self, u128 part)
{
    if (isName(part, monkeyPart.q))
        return boss_isMonkeyPartHidden() ? 0 : (u8 *)self + 0x124;
    return 0;
}

void *boss_Blue2_getProfile(boss_Blue2 *)
{
    static const union { char text[32]; simd::Octaword name; } profileName2 = { "ape_bs2_00" };
    simd::Octaword name = profileName2.name;
    return ExdbMonkeyProfile_findRow(configPool_findTable("monkeyprofile.exdb", ExdbMonkeyProfile_getTypeName()), &name);
}

void *boss_Blue2_getProfile_thunk(boss_MonkeyPart *self) { return boss_Blue2_getProfile(FROM2(0x124)); }

/* In the demo in the middle of the stage and 2.5 times as large, else at his place, 1.8 times as large. */
Placement boss_Blue2_getWorldMatrix(boss_Blue2 *self)
{
    if (self->bossState == BLUE2_DEMO)
        return translation(splat(0.0f)) * scaling(2.5f);
    return translation(bits(self->origin)) * lookAlong(bits(self->direction)) * scaling(1.8f) * scaling(bits(self->scale));
}

s32 boss_Blue2_getMonkeyValue04(boss_Blue2 *) { return 2; }
s32 boss_Blue2_getMonkeyValue04_thunk(boss_MonkeyPart *self) { return boss_Blue2_getMonkeyValue04(FROM2(0x124)); }
f32 boss_Blue2_getMonkeyValue08(boss_Blue2 *) { return -1.0f; }
f32 boss_Blue2_getMonkeyValue08_thunk(boss_MonkeyPart *self) { return boss_Blue2_getMonkeyValue08(FROM2(0x124)); }
f32 boss_Blue2_getMonkeyValue0C(boss_Blue2 *) { return -1.0f; }
f32 boss_Blue2_getMonkeyValue0C_thunk(boss_MonkeyPart *self) { return boss_Blue2_getMonkeyValue0C(FROM2(0x124)); }
void boss_Blue2_onMonkey14(boss_Blue2 *) {}
void boss_Blue2_onMonkey14_thunk(boss_MonkeyPart *self) { boss_Blue2_onMonkey14(FROM2(0x124)); }
s32 boss_Blue2_getMonkeyValue18(boss_Blue2 *) { return 0; }
s32 boss_Blue2_getMonkeyValue18_thunk(boss_MonkeyPart *self) { return boss_Blue2_getMonkeyValue18(FROM2(0x124)); }
void boss_Blue2_onMonkey1C(boss_Blue2 *) {}
void boss_Blue2_onMonkey1C_thunk(boss_MonkeyPart *self) { boss_Blue2_onMonkey1C(FROM2(0x124)); }

/* The net has caught him: the fight is won. */
void boss_Blue2_onCaught(boss_Blue2 *self)
{
    simd::Octaword name;
    boss_bossBase_setState(self, BLUE2_CAUGHT, true);
    Puppet_setContext(body(self), 13);
    Octaword_fromTextTo(&name, "ape_bs2_00");
    boss_markMonkey(&name);
}

void boss_Blue2_onCaught_thunk(boss_MonkeyPart *self) { boss_Blue2_onCaught(FROM2(0x124)); }

/* The net moves the caught monkey. */
void boss_Blue2_followNet(boss_Blue2 *self, u128, const WorldMatrix *net)
{
    bits(self->origin) = net->row[3].q;
}

void boss_Blue2_followNet_thunk(boss_MonkeyPart *self, u128 key, const WorldMatrix *net)
{
    boss_Blue2_followNet(FROM2(0x124), key, net);
}

/* The point "target0", at which the player aims: 20 units above the ground, on the ground 5. */
s32 boss_Blue2_getMatrix(boss_Blue2 *self, u128 point, PlainMatrix *out)
{
    static const Name16 target0OnFoot = { "target0" };
    if (equal(point, target0OnFoot.q)) {
        if (self->bossState != BLUE2_DOWN)
            *out = plainTranslation(add(bits(self->origin), vector(0.0f, 20.0f, 0.0f, 0.0f)));
        else
            *out = plainTranslation(add(bits(self->origin), vector(0.0f, 5.0f, 0.0f, 0.0f)));
        return 1;
    }
    return 0;
}

/* Another object hits him: each blow counts once, without energy he falls (state 4). There is no other reaction. */
s32 boss_Blue2_onHit(boss_Blue2 *self, Entity *, s32, const Hit *hit)
{
    if (!boss_isPlayerAlive())
        return 0;
    boss_HitHistory *hits = &self->hits;
    if (!boss_HitHistory_isNew(hits, hit))
        return 0;
    /* matching device: read the place before the number goes on */
    s32 next = self->hits.next;
    s32 slot = hits->next;
    self->hits.next = next == 7 ? 0 : next + 1;
    (HitWords2 &)hits->entry[slot] = (const HitWords2 &)*hit;

    if (energyRatio(self) < 0.0f)
        return 2;
    f32 power = hit->power;
    boss_HitReaction_hit(&self->damage, power);
    if (!reduceEnergy(self, power))
        return 1;
    if (energyRatio(self) < 0.0f)
        boss_bossBase_setState(self, BLUE2_DOWN, true);
    return 1;
}

/* The end of the demo: he stands at (0, 0, 800), the player at (0, 0, 450), and the shooting begins after 3 seconds.
 * matching device: always_inline, both ways out have the calls in another order */
static inline __attribute__((always_inline)) void beginDuel(boss_Blue2 *self, bool skipped)
{
    bits(self->direction) = vectorQuads(0, 0, -1, 0);
    bits(self->origin) = vectorQuads(0, 0, 800, 0);
    boss_Puppet_play(body(self), "WAIT");
    boss_Puppet_play(skipped ? body(self) : self->gatling, "WAIT");
    boss_Puppet_play(skipped ? self->gatling : body(self), "WAIT");
    boss_Puppet_play(self->gatling, "WAIT");
    boss_bossBase_setState(self, BLUE2_SHOOT, true);
    if (skipped && self->motionCamera)
        boss_Util_MotionCamera_remove(self->motionCamera);
    self->stepDelay = 3.0f;
    boss_DemoEvent_end(&self->demoCamera);
    boss_switchCamera("Duel", 0);
    self->duelTime = 0;
    boss_Attachment_startAfter(&self->voiceKiken, 4.0f);
    boss_Stream *stream = self->stream;
    if (stream) {
        boss_Stream_stop(stream);
        ::operator delete(stream);
    }
    if (!skipped && self->motionCamera)
        boss_Util_MotionCamera_remove(self->motionCamera);
    self->stream = 0;
    screenFade_fromWhite(0.2f);
    boss_placePlayerAt(vectorQuads(0, 0, 450, 0), 1);
    boss_enableAndRecallGenie();
}

/* State 1: the second half of the demo with four cameras. Between two of them the picture is white for a moment. Without a stream
 * (the first half was skipped) or with the button the duel begins at once. */
void boss_Blue2_stateDemo(boss_Blue2 *self)
{
    bool skip = false;
    switch (activeStep(self)) {
    case 0: {
        if (!self->stream) {
            self->motionCamera = 0;
            skip = true;
            break;
        }
        boss_Blue2_demoCuts = 0;
        bits(self->origin) = vectorQuads(0, 0, 0, 0);
        bits(self->direction) = vectorQuads(0, 0, 1, 0);
        boss_Util_MotionCamera *camera = (boss_Util_MotionCamera *)::operator new(sizeof(boss_Util_MotionCamera));
        boss_Util_MotionCamera_construct(camera, boss_Blue2_demoCameras, 4, "demo_bs2_CAM");
        self->motionCamera = camera;
        boss_Util_MotionCamera_setUsesZoom(camera, 1);
        boss_switchCamera("CtrlCam", 0);
        boss_Puppet_play(body(self), "DEMO");
        boss_Puppet_play(self->gatling, "DEMO");
        boss_Puppet_play(body(self), "DEMO");
        boss_Puppet_play(self->gatling, "DEMO");
        setCameraPlace(&self->demoCamera, demoPlace(vectorQuads(0, 0, 417, 0)));
        stageCommand_beginModelEvent(&self->demoCamera);
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    }
    case 1:
        screenFade_fromWhite(0.2f);
        boss_Blue2_flashFrames = 0;
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 2:
        if (boss_Blue2_flashFrames && --boss_Blue2_flashFrames <= 0) {
            screenFade_fromWhite(0.2f);
            boss_Blue2_flashFrames = 0;
        }
        if (self->motionCamera->advanced) {
            screenFade_toWhite(0.00001f);
            boss_Blue2_flashFrames = 4;
            boss_Blue2_demoCuts++;
        }
        if (self->motionCamera->ended)
            boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 3:
        beginDuel(self, false);
        break;
    }
    if (boss_isSkipPressed() || skip)
        beginDuel(self, true);
}

/*
 * State 2: a bullet at the point where he aims in each tenth of a second, up to 4 units away from it. It ends 5 seconds after its
 * beginning. After the demo 3 of them are the wait of beginDuel, so that the first burst lasts only 2 seconds. The motion is a
 * mixture of LEFT and RIGHT, weighted by the angle between his direction and the point.
 */
void boss_Blue2_stateShoot(boss_Blue2 *self)
{
    switch (activeStep(self)) {
    case 0:
        boss_bossBase_advance(self, BOSS_STEP);
        boss_Puppet_playPair(body(self), "LEFT", "RIGHT");
        boss_Puppet_playPair(self->gatling, "LEFT", "RIGHT");
        boss_Puppet_playPair(body(self), "LEFT", "RIGHT");
        boss_Puppet_playPair(self->gatling, "LEFT", "RIGHT");
        boss_Attachment_start(&self->gatlingSound);
        break;
    case 1: {
        /* matching device: an unused name fills the 32 bytes that retail leaves on the stack */
        Name unused[1];
        /* matching device: both offsets share the second half in t6 */
        register VuWords none asm("t6");
        asm("ppacw %0,%1,%2" : "=r"(none) : "r"(0.0f), "r"(0.0f));
        Triple muzzle = (Triple &)self->origin + Triple(halfVector(0.0f, 20.0f, none));
        Triple eye = (Triple &)self->origin + Triple(halfVector(0.0f, 15.0f, none));
        /* The number stands before the call, so that the target is read after the sum. */
        f32 spread = 4.0f;
        Triple from = eye + Triple(randomDirectionInSpace()) * spread;
        Triple way = Triple(simd_normalize((u128)((Triple &)self->aim - from).v));
        Triple start = muzzle + way * 10.0f;
        simd::Octaword name = Octaword_fromText("blue_shotgun");
        Bullet_create(&name, "blue_gutring", (u128)start.v, (u128)way.v, self);
        boss_Effect_setPosition(&self->muzzleFlash, (u128)(muzzle + way * 10.0f).v);
        boss_Attachment_start(&self->muzzleFlash);
        if (boss_bossBase_getTime(self, BOSS_STATE) > 5.0f) {
            boss_Attachment_stop(&self->gatlingSound);
            boss_Attachment_start(&self->gatlingEndSound);
            boss_bossBase_setState(self, BLUE2_REST, true);
        } else {
            self->stepDelay = 0.099999994f;
        }
        break;
    }
    case 2:
        break;
    }
    f32 angle = boss_getAngleBetween(bits(self->direction), normalizedCopy((u128)((Triple &)self->aim - (Triple &)self->origin).v));
    f32 weight = lower(higher(0.5f - angle, 0.0f), 1.0f);
    self->aimWeight = weight;
    body(self)->weight = weight;
    self->gatling->weight = self->aimWeight;
}

/* State 3: rests for the time of this duel, then shoots again. The point at which he aims begins in the middle of the stage. */
s32 boss_Blue2_stateRest(boss_Blue2 *self)
{
    switch (activeStep(self)) {
    case 2:
        break;
    case 0: {
        boss_Puppet *model = body(self);
        model->blendTime = 1.0f;
        self->gatling->blendTime = 1.0f;
        boss_Puppet_fadeTo(model, "WAIT");
        boss_Puppet_fadeTo(self->gatling, "WAIT");
        boss_bossBase_advance(self, BOSS_STEP);
        switch (boss_Blue_duelNumber) {
        case 0:
            self->stepDelay = self->duelInterval[0];
            break;
        case 2:
            self->stepDelay = self->duelInterval[2];
            break;
        case 1:
            self->stepDelay = self->duelInterval[1];
            break;
        }
        break;
    }
    case 1: {
        bits(self->aim) = splat(0.0f);
        boss_bossBase_setState(self, BLUE2_SHOOT, true);
        break;
    }
    }
}

/* State 4: he falls, the picture becomes white within 1.3 seconds and clear again. Then the net can catch him. */
void boss_Blue2_stateDown(boss_Blue2 *self)
{
    switch (activeStep(self)) {
    case 0:
        if (!boss_isPlayerAlive()) {
            boss_bossBase_setState(self, BLUE2_PREPARING, true);
            return;
        }
        boss_bossBase_advance(self, BOSS_STEP);
        body(self)->blendTime = 0.08f;
        boss_Puppet_play(body(self), "KO");
        boss_Puppet_play(self->gatling, "KO");
        boss_Attachment_stop(&self->gatlingSound);
        boss_Attachment_start(&self->defeatEffect);
        boss_Attachment_startAfter(&self->voiceZyukka, 4.0f);
        screenGhost_start(2.0f, 0.4f);
        boss_resetPlayCamera(0.2f);
        screenFade_toWhite(1.3f);
        boss_beginFlagEvent();
        boss_holdPlayer();
        self->stepDelay = 1.5f;
        break;
    case 1:
        screenFade_fromWhite(0.5f);
        boss_releasePlayer();
        boss_bossBase_advance(self, BOSS_STEP);
        boss_endFlagEvent();
        break;
    case 2:
        break;
    }
}

/* State 5. */
s32 boss_Blue2_stateCaught(boss_Blue2 *self)
{
    shrinkIntoNet(self);
}

/* State 6: the picture becomes black, the player stands in the middle again, all shots disappear, and the new boss_Blue goes on
 * with the stored energy. */
void boss_Blue2_stateReturn(boss_Blue2 *self)
{
    s32 kinds[4] __attribute__((aligned(16)));

    switch (activeStep(self)) {
    case 0:
        boss_bossBase_advance(self, BOSS_STEP);
        screenFade_toBlack(0.5f);
        boss_beginFlagEvent();
        boss_Attachment_start(&self->voiceZikanda);
        break;
    case 3:
        boss_Energy_save(&self->energy);
        boss_Blue_construct((boss_Blue *)::operator new(sizeof(boss_Blue)));
        screenFade_fromBlack(0.5f);
        boss_DebugMenus_release(&self->debugMenus);
        Entity_kill(self);
        boss_resetPlayCamera(0.0f);
        boss_enableAndRecallGenie();
        EntityKinds_constructFromFour(kinds, ENTITY_SHOT, 0, 0, 0);
        entities_killKinds(kinds[0]);
        boss_endFlagEvent();
        break;
    case 2: {
        boss_placePlayerAt(splat(0.0f), 1);
        boss_switchCamera("returnFix", 0.0f);
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    }
    case 1:
        boss_holdPlayer();
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 0.5f;
        break;
    }
}

/* The angle from the x axis to (x, z) in radians, -pi to pi. In the executable it lies before
 * boss_Blue_initTablesAtStart, but its constants lie here. */
f32 boss_Blue_atan2(f32 x, f32 z)
{
    f32 angle;
    if (x == 0.0f) {
        angle = -1.57079632679f;
        if (!(z < 0.0f))
            angle = 1.57079632679f;
    } else {
        angle = fastAtan(z / x);
        if (x < 0.0f) {
            if (z < 0.0f)
                angle += -3.14159265359f;
            else
                angle += 3.14159265359f;
        }
    }
    return angle;
}

}

/* ---- copies of inline functions ---- */

extern "C" {

/* The compiler wrote the inline functions for vectors once more as normal functions. Many files of the game call these copies. */

u128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w)
{
    VuWords xy, zw;
    /* matching device: the words of the numbers without a conversion */
    union { f32 f; s32 i; } a, b, c, d;
    a.f = x; b.f = y; c.f = z; d.f = w;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(b.i), "r"(a.i));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(d.i), "r"(c.i));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* Component i (0 to 3). */
f32 simd_Vector_get(u128 v, s32 index)
{
    u128 t;
    f32 f;
    /* matching device: turn the vector by index words, then read the low word */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(v));
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

/* The vector with another component i. */
u128 simd_Vector_with(u128 v, s32 index, f32 value)
{
    /* matching device: register pins */
    register VuDoublewords mask asm("t7");
    register VuDoublewords bits asm("t6");
    s32 shift;

    index *= 4;
    /* matching device: move the number before the shift is calculated, and that before the mask */
    asm("mfc1 %0,%1" : "=r"(bits) : "f"(value));
    asm volatile("" : "+r"(bits));
    shift = 16 - index;
    asm volatile("" : "+r"(shift), "+r"(bits));
    mask = (VuDoublewords)(u128)0xFFFFFFFF;
    bits = __builtin_mips5900_pand(bits, mask);
    /* matching device: turn number and mask to component i */
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1" : "+r"(bits), "+r"(mask) : "r"(shift));
    mask = __builtin_mips5900_pnor(mask, (VuDoublewords)(u128)0);
    return (u128)__builtin_mips5900_por(__builtin_mips5900_pand((VuDoublewords)v, mask), bits);
}

void simd_VectorElement_construct(VectorElement *self, u128 *vector, s32 index)
{
    self->vector = vector;
    self->index = index;
}

/* Compares 16 bytes of a name with a pattern; where the pattern has a 0 anything may stand. */
s32 simd_matchesPattern(u128 value, u128 pattern)
{
    VuBytes mask;
    s128 masked, used;
    register VuWords same asm("$5"); /* matching device: the result in the register of the pattern */
    s64 match;

    /* matching device: compare with the register that is always 0 */
    asm("pceqb %0,%1,$0\n\tpceqb %0,%0,$0" : "=r"(mask) : "r"(pattern));
    used = (s128)mask;
    masked = (s128)__builtin_mips5900_pand((m2c_ee_v2di)value, (m2c_ee_v2di)used);
    asm("pceqw %0,%1,%2" : "=r"(same) : "r"(masked), "0"(pattern));
    /* matching device: one flag from the four comparisons */
    asm("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(match) : "r"(same));
    return (s32)match;
}

u128 simd_normalize(u128 a)
{
    VuFloats v = (VuFloats)a;
    VuFloats d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vuUnitW, 8, d, 1));
    v = __builtin_mips5900_vmulf(15, v, inverse, v);
    return (u128)v;
}

void ModelEvent_destruct(boss_DemoCamera *self)
{
    self->vtable = ModelEvent_vtable;
}

void ModelEvent_delete(boss_DemoCamera *self)
{
    self->vtable = ModelEvent_vtable;
    _ZdlPv(self);
}

/* Whether none of the last eight hits has the serial number of this one. */
s32 boss_HitHistory_isNew(boss_HitHistory *self, const Hit *hit)
{
    s32 i = 0;
    s32 isNew;
again:
    isNew = 0;
    const Hit *old = &self->entry[i];
    i++;
    if (old->serial != hit->serial) {
        if (i >= 8)
            isNew = 1;
        else
            goto again;
    }
    return isNew;
}

void EntityHitList_destruct(EntityHitList *self)
{
    if (self->item != 0)
        _ZdaPv(self->item);
}

void SegmentHit_destruct(SegmentHit *) {}

void boss_ColorFlashBase_destruct(boss_ColorFlash *self)
{
    self->vtable = boss_ColorFlashBase_vtable;
}

void boss_ColorFlashBase_delete(boss_ColorFlash *self)
{
    self->vtable = boss_ColorFlashBase_vtable;
    _ZdlPv(self);
}

s32 boss_Part_getValue04(boss_Part *) { return 0; }

void boss_Part_destruct(const void **self)
{
    *self = boss_Part_vtable;
}

void boss_Part_delete(const void **self)
{
    *self = boss_Part_vtable;
    _ZdlPv(self);
}

}

/* ---- the dynamite ---- */

/* matching device: the matrices of the dynamite with their constructor, and a name with a copy constructor */
struct TurnMatrix {
    struct Row {
        VuWords q;
    } row[4];

    TurnMatrix() { Matrix_construct(this); }
};

struct SerialText {
    VuWords lo, hi;

    SerialText() {}
    SerialText(const SerialText &o) : lo(o.lo), hi(o.hi) {}
};

extern "C" {
SerialText textOfSerial(const char *text) throw() asm("Octaword_fromText");
void constructNamed(boss_bossBase *self, const SerialText &name, u128 origin, s32 kind) asm("boss_bossBase_construct_base");
TurnMatrix *Matrix_fromQuaternion(TurnMatrix *out, u128 quaternion);    /* the matrix of a rotation */
s32 createScenery(boss_bossBase *self, const char *scene, const char *object) asm("boss_bossBase_createScenery");
s32 enterShapes(void *shapes, const SerialText &name, s32 model) asm("ShapeFiles_applyTo");
void *getShapeFiles();
}

/* The name of the next dynamite: Dinamite00000 to Dinamite09999. */
static inline SerialText nextName(u128 origin)
{
    char text[32];
    const char *format = "Dinamite%05d";
    /* matching device: make the position before the text */
    asm("" : "+r"(format) : "r"(origin));
    sprintf(text, format, boss_Dinamite_serial);
    s32 next = boss_Dinamite_serial + 1;
    boss_Dinamite_serial = next < 10000 ? next : 0;
    return textOfSerial(text);
}

/* The quaternion of a rotation around an axis, from half the angle. */
static inline u128 axisRotation(u128 axis, f32 half)
{
    f32 sine = fastSin(half);
    VuFloats v = __builtin_mips5900_vmulf(15, floats(axis), sine, __builtin_mips5900_vpromotef(sine));
    return simd_withW((u128)v, fastCos(half));
}

/* The quaternion of three rotations around x, y and z. */
static inline u128 rotation(u128 angles)
{
    /* matching device: hold the first one in s4 */
    register u128 x asm("$20") = axisRotation(simd_Vector_make(1.0f, 0.0f, 0.0f, 0.0f), simd_getX(angles) * 0.5f);
    asm("" : "+r"(x));
    u128 y = axisRotation(simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f), simd_getY(angles) * 0.5f);
    u128 z = axisRotation(simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f), simd_getZ(angles) * 0.5f);
    return simd_multiplyQuaternions(simd_multiplyQuaternions(z, y), x);
}

static inline TurnMatrix rotationMatrix(u128 quaternion)
{
    TurnMatrix m;
    return TurnMatrix(*Matrix_fromQuaternion(&m, quaternion));
}

extern "C" {

/* Dynamite in the hand of Blue, or one of the five pieces of a big one. The numbers are the same as the defaults of the columns
 * din_gravity, din_time, din_radius, exp_radius and exp_wait of the table. */
void boss_Dinamite_construct(boss_Dinamite *self)
{
    f32 zero = 0.0f;
    /* matching device: hold the two zeros in s0 for both vectors */
    register VuWords zeros asm("$16");
    asm("ppacw %0,%1,%1" : "=r"(zeros) : "r"(zero));
    u128 origin = (u128)__builtin_mips5900_ppacw(zeros, zeros);
    constructNamed(self, nextName(origin), origin, ENTITY_BOSS);
    *(const void ***)self = boss_Dinamite_vtable;
    Matrix_construct(&self->rotation);
    Matrix_construct(&self->spin);
    self->fuseEffect[0] = -1;
    self->fuseEffect[1] = -1;
    boss_Attachment_construct_base(&self->explosionShake);
    self->explosionShake.vtable = boss_CameraShake_vtable;
    boss_Sound_construct(&self->sound);
    boss_HitHistory_construct(&self->hits);
    self->flight.start = zero;
    self->flight.end = zero;
    self->flight.time = zero;
    self->flight.peak = zero;
    self->flight.gravity = zero;
    self->flight.speed = zero;
    self->radius = 2.5f;
    self->gravity = 400.0f;
    self->throwTime = 5.0f;
    self->explosionRadius = 30.0f;
    self->fuseTime = 0.5f;
    self->scenery = boss_bossBase_createScenery(self, "default", "obj_blu_dynamite");
    enterShapes(getShapeFiles(), textOfSerial("mark_dynamite"), (s32)self->scenery);
    VuWords xy;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(-100.0f), "r"(zero));
    bits(self->origin) = (u128)__builtin_mips5900_ppacw(zeros, xy);
    boss_bossBase_setState(self, DINAMITE_HELD, true);
    self->explosionShake.runsWithoutOwner = 1;
    self->explosionShake.unknown_3C = 5.0f;
    self->explosionShake.unknown_40 = 5.0f;
    self->explosionShake.unknown_44 = 0.2f;
    self->explosionShake.unknown_48 = zero;
    f32 turn = Random_float(gameRandom, 0.05f, 0.2f);
    {
        /* matching device: two matrices on the stack, and z stored before x */
        struct {
            VuWords row[4];
        } copy;
        TurnMatrix m;
        VuDoublewords none = (VuDoublewords)(__int128_t)0;
        VuDoublewords r3 = __builtin_mips5900_pcpyud(none, (VuDoublewords)__builtin_mips5900_prot3w((VuWords)vuUnitW));
        VuDoublewords r1 = __builtin_mips5900_pcpyud(r3, none);
        VuWords r0 = __builtin_mips5900_prot3w((VuWords)r1);
        VuWords r2 = __builtin_mips5900_prot3w(r0);
        m.row[1].q = (VuWords)r1;
        m.row[3].q = (VuWords)r3;
        m.row[0].q = (VuWords)r0;
        m.row[2].q = (VuWords)r2;
        copy.row[0] = m.row[0].q;
        copy.row[1] = m.row[1].q;
        copy.row[2] = m.row[2].q;
        copy.row[3] = m.row[3].q;
        ((TurnMatrix &)self->rotation).row[1].q = copy.row[1];
        ((TurnMatrix &)self->rotation).row[3].q = copy.row[3];
        *(volatile VuWords *)&self->rotation.row[2].q = copy.row[2];
        *(volatile VuWords *)&self->rotation.row[0].q = copy.row[0];
    }
    VuFloats axis = floats(randomDirectionInSpace());
    VuFloats angles = __builtin_mips5900_vmulf(15, axis, turn, axis);
    (TurnMatrix &)self->spin = rotationMatrix(rotation((u128)angles));
    boss_Sound_init(&self->sound, self, "MonBomb", 1);
    self->heldTime = zero;
    bits(self->fusePosition) = origin;
    self->splits = 0;
}

/* The generator that has made an enemy rests for a while. */
void boss_EnemyManagerBlue_setDelay(boss_EnemyManagerBlue *self, Entity *generator, f32 seconds)
{
    for (s32 i = 0; i < 8; i++) {
        if (self->generator[i].entity == generator)
            self->generatorDelay[i] = seconds;
    }
}

/* matching device: the functions for x, y and z get a vector of floats */
f32 simd_getXOf(VuFloats v) asm("simd_getX");
f32 simd_getXOf(VuFloats v)
{
    f32 f;
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

f32 simd_getYOf(VuFloats v) asm("simd_getY");
f32 simd_getYOf(VuFloats v)
{
    f32 f;
    v = (VuFloats)__builtin_mips5900_prot3w((VuWords)v);
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

f32 simd_getZOf(VuFloats v) asm("simd_getZ");
f32 simd_getZOf(VuFloats v)
{
    f32 f;
    v = (VuFloats)__builtin_mips5900_pcpyud((VuDoublewords)v, (VuDoublewords)(__int128_t)0);
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

u128 simd_withW(u128 v, f32 w)
{
    return (u128)m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), (s128)v);
}

/* The rotation b followed by the rotation a. */
u128 simd_multiplyQuaternions(u128 first, u128 second)
{
    /* matching device: the registers of the vector unit as in retail */
    register VuFloats a asm("vf2") = (VuFloats)first;
    register VuFloats b asm("vf1") = (VuFloats)second;
    register VuFloats m asm("vf3");
    register VuFloats r asm("vf4");
    VuFloats t;

    r = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    m = __builtin_mips5900_vmul(15, a, b, m);
    t = __builtin_mips5900_vmulbc(15, b, a, 8, t);
    t = __builtin_mips5900_vmaddbc(15, t, a, b, 8, t);
    r = __builtin_mips5900_vmaddbc(15, t, r, vuUnitW, 8, r);
    t = __builtin_mips5900_vsubbc(15, m, m, 1, t);
    t = __builtin_mips5900_vmsubbc(15, t, vuUnitW, m, 2, t);
    r = __builtin_mips5900_vmsubbc(8, t, vuUnitW, m, 4, r);
    return (u128)r;
}

const char *boss_Dinamite_getStateName(boss_Dinamite *, s32 state)
{
    if (state < 5)
        return boss_Dinamite_stateNames[state];
    return 0;
}

/* The burning fuse ends. */
void boss_Dinamite_onKill(boss_Dinamite *self)
{
    boss_bossBase_releaseModels(self);
    s16 *fuse = self->fuseEffect;
    if (EffectHandle_isAlive(fuse))
        EffectHandle_remove(fuse);
}

static inline void destroyDinamite(boss_Dinamite *self)
{
    *(const void ***)self = boss_Dinamite_vtable;
    boss_Sound_destruct(&self->sound);
    self->explosionShake.vtable = boss_CameraShake_vtable;
    boss_Attachment_destruct_base(&self->explosionShake);
    destructBase(self);
}

void boss_Dinamite_destruct(boss_Dinamite *self)
{
    destroyDinamite(self);
}

void boss_Dinamite_delete(boss_Dinamite *self)
{
    destroyDinamite(self);
    _ZdlPv(self);
}

/* matching device: a point with w = 1 */
static inline s128 pointOf(s128 v)
{
    VuWords zw;
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(1.0f), "r"(v));
    zw = __builtin_mips5900_prot3w(zw);
    return (s128)__builtin_mips5900_pcpyld((VuDoublewords)zw, (VuDoublewords)v);
}

/* Where the fuse burns: the point "mark_doukasen" of the model. */
static inline s128 fusePoint(boss_Dinamite *self)
{
    return !self->scenery ? (s128)vector(0.0f, 0.0f, 0.0f, 0.0f)
                          : pointOfScenery(self->scenery, "mark_doukasen").row[3];
}

void boss_Dinamite_stateHeld(boss_Dinamite *self);
void boss_Dinamite_stateThrown(boss_Dinamite *self);
void boss_Dinamite_stateLanded(boss_Dinamite *self);

/* One frame: the state, then the burning fuse goes to its place. */
void boss_Dinamite_doUpdate(boss_Dinamite *self)
{
    switch (self->bossState) {
    case DINAMITE_PREPARING:
        break;
    case DINAMITE_HELD:
        boss_Dinamite_stateHeld(self);
        break;
    case DINAMITE_THROWN:
        boss_Dinamite_stateThrown(self);
        break;
    case DINAMITE_LANDED:
        boss_Dinamite_stateLanded(self);
        break;
    }
    if (EffectHandle_isAlive(self->fuseEffect)) {
        s128 *position = (s128 *)&self->fusePosition;
        *position = fusePoint(self);
        ((s128 *)EffectHandle_placement(self->fuseEffect))[3] = pointOf((s128 &)self->fusePosition);
    }
}

/* matching device: handle and name of an effect together on the stack */
struct FuseStart {
    s16 handle[2];
    simd::Octaword name;
};

struct FuseHandle {
    u8 data[4];
};

/* Starts the effect of the burning fuse. matching device: a macro, an inline function takes the address of local too early. */
#define LIGHT_FUSE(self, fuse, local) do {                        \
    local.name = Octaword_fromText("fx_bs2_douka_m");             \
    s128 position = fusePoint(self);                              \
    effects_playAt(local.handle, &local.name, position);           \
    *(FuseHandle *)(fuse) = *(FuseHandle *)local.handle;          \
} while (0)

/*
 * State 1: in the hand. After 0.7 seconds the fuse burns. Blue sets heldTime to 0 in each frame; if he does no longer (he was hit
 * and dropped it), it falls to the ground after half a second.
 */
void boss_Dinamite_stateHeld(boss_Dinamite *self)
{
    FuseStart local;
    if (boss_bossBase_getTime(self, BOSS_STEP) > 0.7f) {
        s16 *fuse = self->fuseEffect;
        if (!EffectHandle_isAlive(fuse))
            LIGHT_FUSE(self, fuse, local);
    }
    self->heldTime += self->frameTime;
    if (self->heldTime >= 0.5f) {
        bits(self->target) = sub(bits(self->origin), vectorT7(0.0f, 10.0f, 0.0f, 0.0f));
        throwDynamite(self);
    }
}

/* matching device: one word of a vector in memory. The const fields let the compiler use the address again after a call. */
struct VectorWord {
    s128 *const vector;
    const s32 index;

    VectorWord(s128 *v, s32 i) : vector(v), index(i) {}
    void operator=(f32 f)
    {
        s128 &q = *vector;
        q = simd_Vector_with(q, index, f);
    }
    operator f32() const
    {
        s128 t;
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(*vector));
        return lowWord(t);
    }
};

/* matching device: sums and products of float vectors, without a way through 128-bit integers */
static inline VuFloats plus(VuFloats a, VuFloats b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline VuFloats times(VuFloats v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }
static inline s128 asBits(VuFloats v) { return (s128)v; }

/* matching device: a reference, so that y is read after the store */
static inline f32 heightOf(const s128 &v) { return lowWord((u128)__builtin_mips5900_prot3w((VuWords)v)); }

/* A big one becomes five normal ones: one lands up to 10 units beside the player, the others up to 80.
 * matching device: always_inline, the body is above the limit of the compiler */
static inline void split(boss_Dinamite *self) __attribute__((always_inline));
static inline void split(boss_Dinamite *self)
{
    for (s32 i = 0; i < 5; i++) {
        boss_Dinamite *piece = (boss_Dinamite *)::operator new(sizeof(boss_Dinamite));
        boss_Dinamite_construct(piece);
        piece->heldTime = 0.0f;
        (s128 &)piece->start = (s128 &)piece->origin = (s128 &)self->origin;
        VuFloats player;
        if (i == 0) {
            player = (VuFloats)boss_getPlayerPosition();
            bits(piece->target) = add((u128)player, scaled(randomDirectionInSpace(), 10.0f));
        } else {
            player = (VuFloats)boss_getPlayerPosition();
            bits(piece->target) = add((u128)player, scaled(randomDirectionInSpace(), 80.0f));
        }
        piece->peak = heightOf((s128 &)self->origin) + 10.0f;
        throwDynamite(piece);
    }
    Entity_kill(self);
}

/*
 * State 2: flies. A big one splits after a second. Where it hits something it bounces with 40 percent of its speed; slower than
 * 10 units per second it lies still (state 3).
 */
void boss_Dinamite_stateThrown(boss_Dinamite *self)
{
    FuseStart local;
    s16 *fuse = self->fuseEffect;
    if (!EffectHandle_isAlive(fuse))
        LIGHT_FUSE(self, fuse, local);
    if (self->splits && boss_bossBase_getTime(self, BOSS_STEP) >= 1.0f) {
        split(self);
        return;
    }

    s128 velocity = (s128 &)self->velocity;
    VectorWord((s128 *)&self->origin, 3) = 1.0f;
    VectorWord(&velocity, 3) = 0.0f;
    VuFloats position = (VuFloats)(s128 &)self->origin;
    s128 way = velocity;
    VuFloats end = plus(position, times((VuFloats)way, self->frameTime));
    SegmentHit hit;
    LineHit_constructAnyRadius(&hit, (s128)position, (s128)end, 0, self->radius, 0, 0);
    if (hit.hit) {
        s128 point = hit.point;
        f32 before = 1.0f - VectorWord(&point, 3);  /* w of the point is the part of the way that is left */
        f32 after = 1.0f - before;
        position = plus((VuFloats)(s128 &)self->origin, times(times((VuFloats)velocity, before), self->frameTime));
        (s128 &)self->origin = (s128)position;
        f32 bounce = lowWord(asBits(dot((VuFloats)hit.normal, (VuFloats)velocity))) * -2.0f;
        VuFloats next = times(plus((VuFloats)velocity, times((VuFloats)hit.normal, bounce)), 0.4f);
        velocity = (s128)next;
        (s128 &)self->velocity = (s128)next;
        position = plus(position, times(times(next, after), self->frameTime));
        (s128 &)self->origin = (s128)position;
        if (__builtin_sqrtf(lowWord(asBits(dot(next, next)))) < 10.0f) {
            boss_bossBase_setState(self, DINAMITE_LANDED, true);
            return;
        }
    } else {
        f32 time = self->frameTime;
        (s128 &)self->origin = asBits(plus((VuFloats)(s128 &)self->origin, times((VuFloats)(s128 &)self->velocity, time)));
    }
    VectorWord((s128 *)&self->velocity, 1) = VectorWord((s128 *)&self->velocity, 1) - self->gravity * self->frameTime;
    (PlainRows &)self->rotation = (PlainRows &)self->rotation * (PlainRows &)self->spin;
}

/* The explosion hurts everybody near it, with the kind "blue_dinamite". */
static inline void explode(boss_Dinamite *self, simd::Octaword *name)
{
    /* matching device: the words of the numbers without a conversion */
    s128 xy = m2c_ee_ppacw_bits(0x3F800000, 0);
    s128 zw = m2c_ee_ppacw_bits(0, 0);
    s128 up = m2c_ee_ppacw(zw, xy);
    Octaword_fromTextTo(name, "Dinamite");
    Exploade_create(name, "blue_dinamite", bits(self->origin), up, self);
    Entity_kill(self);
}

/* State 3: the fuse ends a quarter of a second before the explosion, which comes after fuseTime. */
void boss_Dinamite_stateLanded(boss_Dinamite *self)
{
    /* matching device: 32 bytes of the stack that retail leaves empty */
    u128 unused[2];
    simd::Octaword name;
    s16 *fuse = self->fuseEffect;

    if (boss_bossBase_getTime(self, BOSS_STEP) > self->fuseTime - 0.25f) {
        if (EffectHandle_isAlive(fuse))
            EffectHandle_remove(fuse);
    }
    if (self->fuseTime < boss_bossBase_getTime(self, BOSS_STEP))
        explode(self, &name);
}

/* While it flies, a ball of 5 units hits others. A second ball of 5 with 40 is probably what the enemies and the player's
 * gadgets avoid. */
void boss_Dinamite_doPreDraw(boss_Dinamite *self)
{
    if (self->bossState == DINAMITE_THROWN)
        collision_addSphere(4, bits(self->origin), 5.0f, self, 0);
    shadow_addBelow(bits(self->origin), self, 5.0f, 40.0f);
}

/* matching device: the comparison as a function */
static inline bool isAlive(boss_Dinamite *self)
{
    return (u32)self->state < ENTITY_DEAD;
}

/* Every hit makes it explode. */
s32 boss_Dinamite_onHit(boss_Dinamite *self, Entity *, s32, const Hit *hit)
{
    /* matching device: 32 bytes of the stack that retail leaves empty */
    u128 unused[2];
    simd::Octaword name;
    boss_HitHistory *hits = &self->hits;
    if (!isAlive(self))
        return 0;
    if (!boss_HitHistory_isNew(hits, hit))
        return 0;
    s32 next = self->hits.next;
    /* matching device: the address as a sum in this order */
    FiveQuads *entry = (FiveQuads *)(hits->next * sizeof(Hit) + (s32)hits);
    self->hits.next = next == 7 ? 0 : next + 1;
    *entry = *(const FiveQuads *)hit;
    explode(self, &name);
    return 1;
}

/* Its place, 2.5 times as large, with its rotation. */
TurnPlacement boss_Dinamite_getWorldMatrix(boss_Dinamite *self)
{
    return translationRows(bits(self->origin)) * scaleRows(vectorQuadZw(2.5f, 2.5f, 2.5f, 0.0f)) * (TurnPlacement &)self->rotation;
}

/* ---- the camera part of boss_Cutin ---- */

/* The base class that stageCommand_beginModelEvent gets begins at 0x58 of a boss_Cutin. */
void boss_Cutin_destruct_thunk(u8 *part) { boss_Cutin_destruct((boss_Cutin *)(part - 0x58)); }
void boss_Cutin_delete_thunk(u8 *part) { boss_Cutin_delete((boss_Cutin *)(part - 0x58)); }
void boss_Cutin_virtual_2C_thunk(u8 *part) { boss_Cutin_begin((boss_Cutin *)(part - 0x58)); }

s32 boss_Cutin_virtual_30_thunk(u8 *part, s32 a, s32 b, s32 c)
{
    /* matching device: the result stands in a variable, so that the call does not become a jump */
    s32 (*call)(boss_Cutin *, s32, s32, s32) = boss_Cutin_isRunning;
    return call((boss_Cutin *)(part - 0x58), a, b, c);
}

}
