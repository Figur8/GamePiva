#include "registers.h"
#include <stdint.h>

uint16_t get_af_register(const Registers* reg) {
    uint16_t virtual_register = (((uint16_t)reg->A) << 8) | reg->F;
    return virtual_register;
}

void set_af_register(Registers* reg, const uint8_t value_a, const uint8_t value_f) {
    reg->A = value_a;
    reg->F = value_f;
}

uint16_t get_bc_register(const Registers* reg) {
    uint16_t virtual_register = (((uint16_t)reg->B) << 8) | reg->C;
    return virtual_register;
}

void set_bc_register(Registers* reg, const uint8_t value_b, const uint8_t value_c) {
    reg->B = value_b;
    reg->C = value_c;
}

uint16_t get_de_register(const Registers* reg) {
    uint16_t virtual_register = (((uint16_t)reg->D) << 8) | reg->E;
    return virtual_register;
}

void set_de_register(Registers* reg, const uint8_t value_d, const uint8_t value_e) {
    reg->D = value_d;
    reg->E = value_e;
}

uint16_t get_hl_register(const Registers* reg) {
    const uint16_t virtual_register = (((uint16_t)reg->H) << 8) | reg->L;
    return virtual_register;
}

void set_hl_register(Registers* reg, const uint8_t value_h, const uint8_t value_l) {
    reg->H = value_h;
    reg->L = value_l;
}
