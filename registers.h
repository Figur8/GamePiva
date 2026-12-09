#pragma once
#include <stdint.h>

typedef struct {
    uint16_t PC;
    uint16_t SP;
    uint8_t A;
    uint8_t B;
    uint8_t C;
    uint8_t D;
    uint8_t E;
    uint8_t F; //High byte are flags, Low byte are zero forever
    uint8_t H;
    uint8_t L;
} Registers;

#define FLAG_Z (1 << 7); // ZERO
#define FLAG_N (1 << 6); // NEGATIVE
#define FLAG_H (1 << 5); // HALF-CARRY
#define FLAG_C (1 << 4); // CARRY

uint16_t get_af_register(const Registers* reg);
void set_af_register(Registers* reg, const uint8_t value_a, const uint8_t value_f);

uint16_t get_bc_register(const Registers* reg);
void set_bc_register(Registers* reg, const uint8_t value_b, const uint8_t value_c);

uint16_t get_de_register(const Registers* reg);
void set_de_register(Registers* reg, const uint8_t value_d, const uint8_t value_e);

uint16_t get_hl_register(const Registers* reg);
void set_hl_register(Registers* reg, const uint8_t value_h, const uint8_t value_l);
