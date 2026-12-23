#pragma interface

extern "C" void func_0010CE28(void *);
extern "C" void boss_bossBase_destruct_base(void *);

struct boss_FireWave {
    virtual ~boss_FireWave();

    unsigned char reserved_4[0x15C];
    unsigned char member_160;
    unsigned char reserved_161[0xDF];
    unsigned char member_240;
    unsigned char reserved_241[0xDF];
    unsigned char member_320;
};

boss_FireWave::~boss_FireWave() {
    func_0010CE28(&member_320);
    func_0010CE28(&member_240);
    func_0010CE28(&member_160);
    boss_bossBase_destruct_base(this);
}
