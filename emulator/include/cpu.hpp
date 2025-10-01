#ifndef CPU
#define CPU
#define MEMORY_SIZE 2048

#include <iostream>

class CPU {

public: 
    uint16_t pc;
    uint8_t A;
    uint8_t X;
    uint8_t Y;
    uint8_t sp;
    uint8_t p;
    uint8_t memory[0x10000];
};

#endif // !CPU
