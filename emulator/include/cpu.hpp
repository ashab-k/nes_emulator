// Declaration of the cpu speicifications and instructions set of the Rioch 2A03 CPU (a variant of MOS 6502)
#ifndef nes_cpu
#define nes_cpu
#define MEMORY_SIZE 2048
#include <iostream>

enum Flags {
    C_FLAG = 1 << 0,
    Z_FLAG = 1 << 1,
    I_FLAG = 1 << 2,
    D_FLAG = 1 << 3,
    B_FLAG = 1 << 4,
    // bit 5 is unused or always set in some models
    V_FLAG = 1 << 6,
    N_FLAG = 1 << 7,
};


enum AddressingMode {
    IMP,    // implied
    ACC,    // accumulator
    IMM,    // immediate
    ZP,     // zero page
    ZPX,    // zero page + X
    ZPY,    // zero page + Y
    ABS,    // absolute
    ABSX,   // absolute + X
    ABSY,   // absolute + Y
    IND,    // indirect (for JMP)
    INDX,   // (zeropage, X) — preindexed indirect
    INDY,   // (zeropage), Y — postindexed indirect
    REL,    // relative branching
    // etc. (plus potential “illegal” / extension modes)
};


class nes_cpu {

public: 
    uint16_t pc;
    uint8_t A;
    uint8_t X;
    uint8_t Y;
    uint8_t sp;
    uint8_t status;
    //TODO: improve the implementation to a bus , since only 2kb of ram is actually addressable 
    std::function<uint8_t(uint16_t)> read_mem;
    std::function<void(uint16_t, uint8_t)> write_mem;
    uint64_t cycles;

    inline void set_flag(Flags f, bool cond) {
    if (cond) status |= f;
    else status &= ~f;
    }

    inline bool get_flag(Flags f) {
    return (status & f) != 0;
    }

    void OP_ADC(uint8_t operand , uint8_t mode);

};

#endif // !nes_cpu
