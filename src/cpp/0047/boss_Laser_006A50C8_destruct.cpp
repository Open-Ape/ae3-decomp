#pragma interface

extern "C" void Entity_kill(void *);
extern "C" void func_0010CE28(void *);
extern "C" void boss_bossBase_destruct_base(void *);

struct boss_Laser_006A50C8 {
    virtual ~boss_Laser_006A50C8();

    unsigned char reserved_4[0x1BC];
    unsigned char member_1C0;
    unsigned char reserved_1C1[0xDF];
    unsigned char member_2A0;
    unsigned char reserved_2A1[0xDF];
    unsigned char member_380;
    unsigned char reserved_381[0xDF];
    unsigned char member_460;
};

boss_Laser_006A50C8::~boss_Laser_006A50C8() {
    Entity_kill(this);
    func_0010CE28(&member_460);
    func_0010CE28(&member_380);
    func_0010CE28(&member_2A0);
    func_0010CE28(&member_1C0);
    boss_bossBase_destruct_base(this);
}
