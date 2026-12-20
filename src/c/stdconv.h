#ifndef STDCONV_H
#define STDCONV_H
#include <stdint.h>
void stdconv_doublewordtostring(const uint32_t doubleword, char* chars);
void stdconv_bytetostring(const uint8_t byte, char* chars);
#endif