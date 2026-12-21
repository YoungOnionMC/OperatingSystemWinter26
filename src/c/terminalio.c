#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "stdconv.h"
#include "io.h"

#include "terminalio.h"


#define VGA_WIDTH   80
#define VGA_HEIGHT  25
#define VGA_CTRL    0x3D4
#define VGA_DATA    0x3D5
#define VGA_MEMORY  0xB8000 

size_t terminal_row;
size_t terminal_column;
uint8_t terminal_color;
uint16_t* terminal_buffer = (uint16_t*)VGA_MEMORY;

static void update_cursor() {
    uint16_t pos = terminal_row * VGA_WIDTH + terminal_column;
    outb(VGA_CTRL, 0x0F);
    outb(VGA_DATA, (uint8_t)(pos & 0xFF));
    outb(VGA_CTRL, 0x0E);
    outb(VGA_DATA, (uint8_t)((pos >> 8) & 0xFF));
}

void terminal_initialize(void) {
	terminal_row = 0;
	terminal_column = 0;
	terminal_color = vga_entry_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK);
	
	for (size_t y = 0; y < VGA_HEIGHT; y++) {
		for (size_t x = 0; x < VGA_WIDTH; x++) {
			const size_t index = y * VGA_WIDTH + x;
			terminal_buffer[index] = vga_entry(' ', terminal_color);
		}
	}
}

void terminal_setcolor(uint8_t color) {
	terminal_color = color;
}

void terminal_setrow(size_t row){
    terminal_row = row;
    update_cursor();
}

void terminal_setcol(size_t col){
    terminal_column = col;
    update_cursor();
}

size_t terminal_getrow(){
    return terminal_row;
}

size_t terminal_getcol(){
    return terminal_column;
}

uint8_t termianl_getcolor(){
    return terminal_color;
}

void hide_cursor() {
    outb(VGA_CTRL, 0x0A);
    outb(VGA_DATA, 0x20);
}

/*
• Underline cursor: show_cursor(14, 15)
• Full block cursor: show_cursor(0, 15)
• Half-block cursor: show_cursor(8, 15)
*/
void show_cursor(uint8_t start_scanline, uint8_t end_scanline) {
    outb(VGA_CTRL, 0x0A);
    outb(VGA_DATA, (inb(VGA_DATA) & 0xC0) | (start_scanline & 0x1F));

    outb(VGA_CTRL, 0x0B);
    outb(VGA_DATA, (inb(VGA_DATA) & 0xE0) | (end_scanline & 0x1F));
}


void terminal_putentryat(char c, uint8_t color, size_t x, size_t y) {
	const size_t index = y * VGA_WIDTH + x;
	terminal_buffer[index] = vga_entry(c, color);
}

void terminal_putchar(char c) {
	if (c == '\n') {
		terminal_column = 0;
		terminal_row++;
		if (terminal_row == VGA_HEIGHT) {
			terminal_row = 0;
		}
        update_cursor();
		return;
	}
	terminal_putentryat(c, terminal_color, terminal_column, terminal_row);
	terminal_column++;
	if (terminal_column == VGA_WIDTH) {
		terminal_column = 0;
		terminal_row++;
	}
	if (terminal_row == VGA_HEIGHT) {
		terminal_row = 0;
	}
    update_cursor();
}

void terminal_write(const char* data, size_t size) {
	for (size_t i = 0; i < size; i++)
		terminal_putchar(data[i]);
}

void terminal_writestring(const char* data) {
	terminal_write(data, strlen(data));
}

void terminal_writehexbyte(const uint8_t byte){
	const char* digits = "0123456789ABCDEF";
	terminal_putchar(digits[byte >> 4]);
	terminal_putchar(digits[byte & 0xF]);
}

void terminal_writehexdoubleword(const uint32_t doubleword){
	char chars[9];
	ltoa(doubleword, chars, 16);
	terminal_writestring(chars);
}

void terminal_dumphex(void* data, uint32_t size){
	for(uint32_t i=0; i<size; i++){
		terminal_writehexbyte(((uint8_t*)data)[i]);
		terminal_putchar(' ');
	}
}