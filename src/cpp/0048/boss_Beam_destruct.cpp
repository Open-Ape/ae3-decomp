#pragma interface

extern "C" void func_0010CE28(void *);
extern "C" void boss_bossBase_destruct_base(void *);

struct boss_Beam {
    virtual ~boss_Beam();

    unsigned char reserved_4[0x13C];
    unsigned char member_140;
    unsigned char reserved_141[0xDF];
    unsigned char member_220;
    unsigned char reserved_221[0xDF];
    unsigned char member_300;
    unsigned char reserved_301[0xDF];
    unsigned char member_3E0;
    unsigned char reserved_3E1[0xDF];
    unsigned char member_4C0;
};

boss_Beam::~boss_Beam() {
    func_0010CE28(&member_4C0);
    func_0010CE28(&member_3E0);
    func_0010CE28(&member_300);
    func_0010CE28(&member_220);
    func_0010CE28(&member_140);
    boss_bossBase_destruct_base(this);
}
