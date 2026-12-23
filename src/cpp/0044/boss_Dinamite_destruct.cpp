#pragma interface

extern "C" void func_0010D608(void *);
extern char D_006A34F0[];
extern "C" void func_0010C83C(void *);
extern "C" void boss_bossBase_destruct_base(void *);

struct boss_Dinamite {
    virtual ~boss_Dinamite();

    unsigned char reserved_4[0x214];
    void *field_218;
    unsigned char reserved_21C[0x54];
    unsigned char member_270;
};

boss_Dinamite::~boss_Dinamite() {
    func_0010D608(&member_270);
    field_218 = D_006A34F0;
    func_0010C83C(&field_218);
    boss_bossBase_destruct_base(this);
}
