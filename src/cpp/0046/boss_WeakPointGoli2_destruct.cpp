#pragma interface

extern "C" void func_0010D608(void *);
extern "C" void func_0010CE28(void *);
extern "C" void func_0023F9A0(void *);
extern "C" void boss_bossBase_destruct_base(void *);

struct boss_WeakPointGoli2 {
    virtual ~boss_WeakPointGoli2();

    unsigned char reserved_4[0x148];
    unsigned char member_14C;
    unsigned char reserved_14D[0x43];
    unsigned char member_190;
    unsigned char reserved_191[0xDF];
    unsigned char member_270;
    unsigned char reserved_271[0xDF];
    unsigned char member_350;
    unsigned char reserved_351[0xDF];
    unsigned char member_430;
    unsigned char reserved_431[0xDF];
    unsigned char member_510;
    unsigned char reserved_511[0x7F];
    unsigned char member_590;
};

boss_WeakPointGoli2::~boss_WeakPointGoli2() {
    func_0010D608(&member_590);
    func_0010D608(&member_510);
    func_0010CE28(&member_430);
    func_0010CE28(&member_350);
    func_0010CE28(&member_270);
    func_0010CE28(&member_190);
    func_0023F9A0(&member_14C);
    boss_bossBase_destruct_base(this);
}
