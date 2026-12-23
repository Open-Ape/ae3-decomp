#pragma interface

extern "C" void Entity_kill(void *);
extern "C" void func_0010CE28(void *);
extern "C" void boss_bossBase_destruct_base(void *);

struct boss_Laser_006A48B8 {
    virtual ~boss_Laser_006A48B8();

    unsigned char reserved_4[0x5CC];
    unsigned char member_5D0;
    unsigned char reserved_5D1[0xDF];
    unsigned char member_6B0;
    unsigned char reserved_6B1[0xDF];
    unsigned char member_790;
    unsigned char reserved_791[0xDF];
    unsigned char member_870;
};

boss_Laser_006A48B8::~boss_Laser_006A48B8() {
    Entity_kill(this);
    func_0010CE28(&member_870);
    func_0010CE28(&member_790);
    func_0010CE28(&member_6B0);
    func_0010CE28(&member_5D0);
    boss_bossBase_destruct_base(this);
}
