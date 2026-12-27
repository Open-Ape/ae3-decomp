/* Parts of cowboy.cpp: how the upper body and the hat are drawn, and the end of the shooting. preDraw only matches with -fno-cse-skip-blocks. */
#define SIMD_VECTOR_AS_FLOATS   /* simd::Vector is the plain vector type of the compiler here */
#include "game/player/cowboy.h"

/* The part of the player's model that is used here. */
struct CowboyModel {
    u8 unknown_00[0x30];
    u8 drawn;                       /* 0x30: probably */
    u8 unknown_31[0xCB];
    Animator *animator;             /* 0xFC: as in ModelObject */
};

static inline CowboyModel *modelOf(PlayerBody *player) { return (CowboyModel *)player->model->node->model; }

extern const Name32 SPINE = {"jnt_spin1"};

/* While the player runs and shoots, the upper body turns by 12 degrees to one side, with the rifle by 18 to the other. The girl's hat
 * sits at the point "jnt_hatpoint" of her head and is seen when she is, or it lies where it has fallen. */
void CowboyCostume::preDraw()
{
    PlayerBody *player = this->player;
    if (PlayerBody_hasInput(player, INPUT_MOVE) && side >= 0) {
        f32 angle = 18.0f * DEGREE;
        Animator *animator = modelOf(player)->animator;
        Matrix *bones = Animator_getLocalMtxArray(animator);
        simd::Octaword name = SPINE.name;
        s32 number = Animator_findNode(animator, &name);
        const Matrix *before = &bones[number];
        u128 place = before->row[3];
        if (!theCowboyGuns->rifleInHand)
            angle = -12.0f * DEGREE;
        /* matching device: the scaled number is the first operand of this second address. */
        Matrix *bone = (Matrix *)(number * sizeof(Matrix) + (u32)bones);
        Matrix turn = rotationY(angle);
        bone->row[0] = turn.row[0];
        bone->row[1] = turn.row[1];
        bone->row[2] = turn.row[2];
        bone->row[3] = place;
        Animator_onLocalMtxChanged(animator);
        PlayerBody_readJoints(player);
    }
    if (player_getCharacter() == 1) {
        CowboyHat *hat = models.hat;
        GadgetModel *model = hat->model;
        if (!hat->body) {
            bool seen = modelOf(player)->drawn != 0;
            ModelNode_setShown(model, seen);
            if (seen) {
                ModelNode *node = player->model->node;
                const Matrix *point = (const Matrix *)ModelNode_getJoint(node, ModelNode_findJoint(node, "jnt_hatpoint"));
                Matrix world = *(const Matrix *)PlayerBody_getModelMatrix(player) * *point;
                world.row[3] = withW(world.row[3], 1.0f);
                ModelNode_setMatrix(model, &world);
            }
        } else {
            ModelNode_setShown(model, true);
            ModelHolder_runPreDraw(hat);
        }
    }
    AimList_preDraw(&targets);
}

/* The next shot comes from the right hand, 4.5 frames after the stick is pushed. The arms go back to the motion of the body. */
void CowboyCostume::stopShooting()
{
    ModelMotion *motions = PlayerBody_getMotion(player);
    hand = 0;
    updatesToShot = updatesOf(4.4999986f);
    if (side >= 0) {
        side = SIDE_NONE;
        direction = 0;
        (u8 &)motions->layers[1].active = false;
    }
}

/* matching device: behind the numbers of stopShooting the original has one of findTargets, which is in a file of its own here. */
extern const f32 coneAngle asm("D_0070A1B4") = 0.3141592145f;
