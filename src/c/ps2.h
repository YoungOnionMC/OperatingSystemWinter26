#ifndef PS2_H
#define PS2_H
#include <stdint.h>
void ps2_setup();
void ps2_controller_cmd(uint8_t cmd);
void ps2_write(uint8_t byte);
uint8_t ps2_read(void);
int kbd_send(uint8_t cmd);
void ps2_send_scancode(uint8_t scancode);
// Scan code set 2 (make code, no E0 prefix) -> printable byte, unshifted.
// Entries left at 0 have no writable byte (modifiers, F-keys, etc).
static const char ps2_set2_to_ascii[0x80] = {
    [0x0D] = '\t', [0x0E] = '`',
    [0x15] = 'q',  [0x16] = '1',
    [0x1A] = 'z',  [0x1B] = 's',  [0x1C] = 'a',  [0x1D] = 'w',  [0x1E] = '2',
    [0x21] = 'c',  [0x22] = 'x',  [0x23] = 'd',  [0x24] = 'e',  [0x25] = '4',  [0x26] = '3',
    [0x29] = ' ',  [0x2A] = 'v',  [0x2B] = 'f',  [0x2C] = 't',  [0x2D] = 'r',  [0x2E] = '5',
    [0x31] = 'n',  [0x32] = 'b',  [0x33] = 'h',  [0x34] = 'g',  [0x35] = 'y',  [0x36] = '6',
    [0x3A] = 'm',  [0x3B] = 'j',  [0x3C] = 'u',  [0x3D] = '7',  [0x3E] = '8',
    [0x41] = ',',  [0x42] = 'k',  [0x43] = 'i',  [0x44] = 'o',  [0x45] = '0',  [0x46] = '9',
    [0x49] = '.',  [0x4A] = '/',  [0x4B] = 'l',  [0x4C] = ';',  [0x4D] = 'p',  [0x4E] = '-',
    [0x52] = '\'', [0x54] = '[',  [0x55] = '=',
    [0x5A] = '\n', [0x5B] = ']',  [0x5D] = '\\',
    [0x66] = '\b', [0x76] = 0x1B, // backspace, escape
    // keypad
    [0x69] = '1',  [0x6B] = '4',  [0x6C] = '7',
    [0x70] = '0',  [0x71] = '.',  [0x72] = '2',  [0x73] = '5',  [0x74] = '6',  [0x75] = '8',
    [0x79] = '+',  [0x7A] = '3',  [0x7B] = '-',  [0x7C] = '*',  [0x7D] = '9',
};

#endif