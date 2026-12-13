#include <stdint.h>
#include "io.h"
#include "ps2.h"
#include "terminalio.h"

#define PS2_DATA    0x60
#define PS2_STATUS  0x64
#define PS2_COMMAND 0x64

static void ps2_wait_write(void) { while (inb(PS2_STATUS) & 0x02); }
static void ps2_wait_read(void)  { while (!(inb(PS2_STATUS) & 0x01)); }


void ps2_setup(){
    // For future initialization
}

void ps2_controller_cmd(uint8_t cmd) {
    ps2_wait_write();
    outb(PS2_COMMAND, cmd);
}

// Send a byte to the keyboard (or a data byte following a controller command)
void ps2_write(uint8_t byte) {
    ps2_wait_write();
    outb(PS2_DATA, byte);
}

uint8_t ps2_read(void) {
    ps2_wait_read();
    return inb(PS2_DATA);
}

int kbd_send(uint8_t cmd) {
    for (int i = 0; i < 3; i++) {
        ps2_write(cmd);
        uint8_t r = ps2_read();
        if (r == 0xFA) return 0;     // ACK
        if (r != 0xFE) return -1;    // not a resend request: error
    }
    return -1;
}

void ps2_send_scancode(uint8_t scancode){
    static int extended = 0;

    if (scancode == 0xE0) {          // prefix for extended keys (arrows, right ctrl, ...)
        extended = 1;
        return;
    }
    if (extended) {                  // not handled yet; don't let arrows print as keypad digits
        extended = 0;
        return;
    }
    if (scancode & 0x80) return;     // key release (break code = make code | 0x80)

    char character = ps2_set1_to_ascii[scancode];
    if(character){
        terminal_putchar(character);
    }
}
