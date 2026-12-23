#pragma interface

extern "C" void func_0010D608(void *);
extern "C" void func_0010CE28(void *);
extern "C" void boss_bossBase_destruct_base(void *);

struct boss_JanetWeapon {
    virtual ~boss_JanetWeapon();

    unsigned char reserved_4[0x2AC];
    unsigned char member_2B0;
    unsigned char reserved_2B1[0xDF];
    unsigned char member_390;
};

boss_JanetWeapon::~boss_JanetWeapon() {
    func_0010D608(&member_390);
    func_0010CE28(&member_2B0);
    boss_bossBase_destruct_base(this);
}
