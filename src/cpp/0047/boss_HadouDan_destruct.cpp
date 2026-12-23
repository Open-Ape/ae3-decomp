#pragma interface

extern "C" void func_0010CE28(void *);
extern "C" void boss_bossBase_destruct_base(void *);

struct boss_HadouDan {
    virtual ~boss_HadouDan();

    unsigned char reserved_4[0x13C];
    unsigned char member_140;
    unsigned char reserved_141[0xDF];
    unsigned char member_220;
};

boss_HadouDan::~boss_HadouDan() {
    func_0010CE28(&member_220);
    func_0010CE28(&member_140);
    boss_bossBase_destruct_base(this);
}
