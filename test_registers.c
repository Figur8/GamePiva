#include <stdio.h>
#include <assert.h>
#include "registers.h"

void test_af_register() {
    printf("Testing virtual 16 btis registers \n");
    Registers reg = {
        .PC = 0x0000,
        .SP = 0x0000,
        .A = 0x00,
        .B = 0x00,
        .C = 0x00,
        .D = 0x00,
        .E = 0x00,
        .F = 0x00,
        .H = 0x00,
        .L = 0x00,
    };

    printf("    Getters and setters AF with normal values: ");
    set_af_register(&reg, 0xAA, 0x1A);
    uint16_t expected = 0xAA1A;
    uint16_t got = get_af_register(&reg);
    if (got == expected) {
        printf("    PASS\n");
    } else {
        printf("    FAIL\n");
    }

    printf("    Getters and setters AF with zero values: ");
    set_af_register(&reg, 0x00, 0x00);
    expected = 0x0000;
    got = get_af_register(&reg);
    if (got == expected) {
        printf("    PASS\n");
    } else {
        printf("    FAIL\n");
        printf("    expected: 0x%04X, got: 0x%04X\n", expected, got);
    }
    //
    // printf("    Getters and setters AF with values greater than 8 bits: ");
    // set_af_register(&reg, 0xAAAF, 0x00);
    // expected = 0x0000;
    // got = get_af_register(&reg);
    // if (got == expected) {
    //     printf("    PASS\n");
    // } else {
    //     printf("    FAIL\n");
    //     printf("    expected: 0x%04X, got: 0x%04X\n", expected, got);
    // }
}

void test_flag_flow() {
    printf("Testing register f flags dynamic \n");
    printf("    Verifying change only one flag");
    Registers reg = {
        .PC = 0x0000,
        .SP = 0x0000,
        .A = 0x00,
        .B = 0x00,
        .C = 0x00,
        .D = 0x00,
        .E = 0x00,
        .F = 0x00,
        .H = 0x00,
        .L = 0x00,
    };
    uint8_t expected = 0b10000000;
    reg.F |= FLAG_Z;
    uint8_t got = reg.F;
    if (got == expected) {
        printf("    PASS\n");
    } else {
        printf("    FAIL\n");
        printf("    expected: 0x%02X, got: 0x%02X\n", expected, got);
    }

    printf("    Verifying if a bit subscribe the previous");
    Registers reg_2 = {
        .PC = 0x0000,
        .SP = 0x0000,
        .A = 0x00,
        .B = 0x00,
        .C = 0x00,
        .D = 0x00,
        .E = 0x00,
        .F = 0x00,
        .H = 0x00,
        .L = 0x00,
    };
    expected = 0b10100000;
    reg_2.F |= FLAG_Z;
    reg_2.F |= FLAG_H;
    got = reg_2.F;
    if (got == expected) {
        printf("    PASS\n");
    } else {
        printf("    FAIL\n");
        printf("    expected: 0x%02X, got: 0x%02X\n", expected, got);
    }
    printf("    Reverse previous valition [BETTER NAMES IS NECESSARY]");
    Registers reg_3 = {
        .PC = 0x0000,
        .SP = 0x0000,
        .A = 0x00,
        .B = 0x00,
        .C = 0x00,
        .D = 0x00,
        .E = 0x00,
        .F = 0x00,
        .H = 0x00,
        .L = 0x00,
    };
    expected = 0b10100000;

    reg_3.F |= FLAG_H;
    reg_3.F |= FLAG_Z;

    got = reg_3.F;
    if (got == expected) {
        printf("    PASS\n");
    } else {
        printf("    FAIL\n");
        printf("    expected: 0x%02X, got: 0x%02X\n", expected, got);
    }

    printf("    Using all flags");
    Registers reg_4 = {
        .PC = 0x0000,
        .SP = 0x0000,
        .A = 0x00,
        .B = 0x00,
        .C = 0x00,
        .D = 0x00,
        .E = 0x00,
        .F = 0x00,
        .H = 0x00,
        .L = 0x00,
    };
    expected = 0b11110000;

    reg_4.F |= FLAG_Z;
    reg_4.F |= FLAG_N;
    reg_4.F |= FLAG_H;
    reg_4.F |= FLAG_C;

    got = reg_4.F;
    if (got == expected) {
        printf("    PASS\n");
    } else {
        printf("    FAIL\n");
        printf("    expected: 0x%02X, got: 0x%02X\n", expected, got);
    }

    printf("    Cleaning just one flag");
    Registers reg_5 = {
        .PC = 0x0000,
        .SP = 0x0000,
        .A = 0x00,
        .B = 0x00,
        .C = 0x00,
        .D = 0x00,
        .E = 0x00,
        .F = 0x00,
        .H = 0x00,
        .L = 0x00,
    };
    expected = 0b11010000;

    reg_5.F |= FLAG_Z;
    reg_5.F |= FLAG_N;
    reg_5.F |= FLAG_H;
    reg_5.F |= FLAG_C;

    //Cleaning
    reg_5.F &= ~FLAG_H;

    got = reg_5.F;
    if (got == expected) {
        printf("    PASS\n");
    } else {
        printf("    FAIL\n");
        printf("    expected: 0x%02X, got: 0x%02X\n", expected, got);
    }
}

int main() {
    printf("Init tests... \n");
    test_af_register();
    test_flag_flow();
    printf("Finish tests... \n");
    return 0;
}
