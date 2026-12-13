#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "stdconv.h"

void stdconv_doublewordtostring(const uint32_t doubleword, char* chars){
    uint32_t current;
    uint32_t double_left = doubleword;
    for(int8_t i=7; i>=0; i--){
        current = double_left & 0xF;
        double_left = double_left >> 4;
        if(current <= 9){
            chars[i] = '0' + current;
        } else {
            chars[i] = 'A' + (current - 10);
        }
    }
    chars[8] = '\0';
}