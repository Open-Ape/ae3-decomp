#pragma interface

extern "C" void EnemyDebris_destruct(void *);
extern "C" void ClutAnimation_destruct(void *);
extern "C" void EntityHandle_destruct(void *);

struct GroundEnemy {
    virtual ~GroundEnemy();

    unsigned char reserved_4[0x15C];
    unsigned char member_160;
    unsigned char reserved_161[0x7];
    unsigned char member_168;
    unsigned char reserved_169[0x10F];
    unsigned char member_278;
    unsigned char reserved_279[0x57];
    unsigned char member_2D0;
    unsigned char reserved_2D1[0x5F7];
    unsigned char member_8C8;
};

GroundEnemy::~GroundEnemy() {
    EnemyDebris_destruct(&member_8C8);
    ClutAnimation_destruct(&member_2D0);
    ClutAnimation_destruct(&member_278);
    EntityHandle_destruct(&member_168);
    EntityHandle_destruct(&member_160);
}
