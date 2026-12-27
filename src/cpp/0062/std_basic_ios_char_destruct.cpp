#pragma interface

extern "C" void std_ios_base_destruct_base(void *);

struct std_basic_ios_char {
    virtual ~std_basic_ios_char();

    unsigned char reserved_4[0x4];
    unsigned char member_8;
};

std_basic_ios_char::~std_basic_ios_char() {
    std_ios_base_destruct_base(&member_8);
}
