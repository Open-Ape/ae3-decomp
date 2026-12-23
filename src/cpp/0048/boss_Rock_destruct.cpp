#pragma interface

extern "C" void func_0010CE28(void *);
extern "C" void func_0010D608(void *);
extern "C" void boss_bossBase_destruct_base(void *);

struct boss_Rock {
    virtual ~boss_Rock();

    unsigned char reserved_4[0x14C];
    unsigned char member_150;
    unsigned char reserved_151[0x7F];
    unsigned char member_1D0;
    unsigned char reserved_1D1[0x7F];
    unsigned char member_250;
};

boss_Rock::~boss_Rock() {
    func_0010CE28(&member_250);
    func_0010D608(&member_1D0);
    func_0010D608(&member_150);
    boss_bossBase_destruct_base(this);
}
