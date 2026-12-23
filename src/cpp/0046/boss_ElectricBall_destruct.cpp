#pragma interface

extern "C" void func_00165220(void *);
extern "C" void func_0010CE28(void *);
extern "C" void boss_bossBase_destruct_base(void *);

struct boss_ElectricBall {
    virtual ~boss_ElectricBall();

    unsigned char reserved_4[0x128];
    unsigned char member_12C;
    unsigned char reserved_12D[0x423];
    unsigned char member_550;
};

boss_ElectricBall::~boss_ElectricBall() {
    func_00165220(&member_12C);
    func_0010CE28(&member_550);
    boss_bossBase_destruct_base(this);
}
