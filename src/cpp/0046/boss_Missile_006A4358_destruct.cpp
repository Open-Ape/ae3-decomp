#pragma interface

extern "C" void func_0010D608(void *);
extern "C" void func_0010CE28(void *);
extern "C" void boss_bossBase_destruct_base(void *);

struct boss_Missile_006A4358 {
    virtual ~boss_Missile_006A4358();

    unsigned char reserved_4[0x1AC];
    unsigned char member_1B0;
    unsigned char reserved_1B1[0xDF];
    unsigned char member_290;
    unsigned char reserved_291[0x7F];
    unsigned char member_310;
    unsigned char reserved_311[0x7F];
    unsigned char member_390;
};

boss_Missile_006A4358::~boss_Missile_006A4358() {
    func_0010D608(&member_390);
    func_0010D608(&member_310);
    func_0010D608(&member_290);
    func_0010CE28(&member_1B0);
    boss_bossBase_destruct_base(this);
}
