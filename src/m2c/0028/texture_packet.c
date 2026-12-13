typedef unsigned long long u64;

static __inline__ __attribute__((always_inline)) void texture_packet(u64 *packet, u64 base, u64 width, u64 height) {
    packet[0] = (base << 5) | ((width >> 6) << 14) | (0x99ULL << 26);
    packet[4] = 10 | (width << 14) | (height << 34);
    packet[3] = 0x14;
    packet[2] = 0x60;
    packet[5] = 8;
    packet[1] = 6;
}

void func_0028A838(u64 *packet, u64 base, u64 width, u64 height) {
    texture_packet(packet, base, width, height);
}

void func_0028A890(u64 *packet, u64 base, u64 width, u64 height) {
    texture_packet(packet, base, width, height);
}
