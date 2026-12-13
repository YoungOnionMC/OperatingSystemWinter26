#ifndef PS2_H
#define PS2_H
#include <stdint.h>
void ps2_setup();
void ps2_controller_cmd(uint8_t cmd);
void ps2_write(uint8_t byte);
uint8_t ps2_read(void);
int kbd_send(uint8_t cmd);

#endif