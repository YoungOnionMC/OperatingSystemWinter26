#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "stdconv.h"


static void stdconv_datatostring(const uint64_t quad, char* chars, uint8_t nibbes){
    uint32_t current;
    uint32_t double_left = quad;
    for(int8_t i=nibbes-1; i>=0; i--){
        current = double_left & 0xF;
        double_left = double_left >> 4;
        if(current <= 9){
            chars[i] = '0' + current;
        } else {
            chars[i] = 'A' + (current - 10);
        }
    }
    chars[nibbes] = '\0';
}
void stdconv_doublewordtostring(const uint32_t doubleword, char* chars){
    stdconv_datatostring(doubleword, chars, 8);
}

void stdconv_bytetostring(const uint8_t byte, char* chars){
    stdconv_datatostring(byte, chars, 2);
}