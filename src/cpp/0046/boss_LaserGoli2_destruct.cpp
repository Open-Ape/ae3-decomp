#pragma interface

extern "C" void func_0010CE28(void *);
extern "C" void boss_bossBase_destruct_base(void *);

struct boss_LaserGoli2 {
    virtual ~boss_LaserGoli2();

    unsigned char reserved_4[0x13C];
    unsigned char member_140;
    unsigned char reserved_141[0xDF];
    unsigned char member_220;
    unsigned char reserved_221[0xDF];
    unsigned char member_300;
    unsigned char reserved_301[0xDF];
    unsigned char member_3E0;
};

boss_LaserGoli2::~boss_LaserGoli2() {
    func_0010CE28(&member_3E0);
    func_0010CE28(&member_300);
    func_0010CE28(&member_220);
    func_0010CE28(&member_140);
    boss_bossBase_destruct_base(this);
}
