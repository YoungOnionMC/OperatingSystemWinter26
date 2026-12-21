#include "terminalio.h"
#include "stdconv.h"
#include <stdint.h>
#include <stdarg.h>


void printf(const char* fmt, ...){
    // TODO add file descriptor support, for now output to STDOUT
    va_list argp;
    // let argp be the vararg stuff after fmt
    // see https://en.cppreference.com/c/variadic/va_start
    va_start(argp, fmt);

    int i=0;
    char c = fmt[i];
    while(c != 0){
        if(c == '%') {
            i++;
            char fmtchar = fmt[i];
            switch (fmtchar) {
                case 0: 
                    va_end(argp);
                    return;
                case '%': 
                    terminal_putchar('%');
                    break;
                case 'c': 
                    // Despite being a char, the char argument will be promoted to an int when
                    // used in var args, so we pass int to va_arg
                    terminal_putchar(va_arg(argp, int));
                    break;  
                case 's':
                    terminal_writestring(va_arg(argp, char*));
                    break;
                case 'd':
                case 'i':
                    char int_chars[21];
	                ltoa(va_arg(argp, uint64_t), int_chars, 10);
                    terminal_writestring(int_chars);
                    break;
                case 'x':
                    char hex_chars[17];
	                ltoa(va_arg(argp, uint64_t), hex_chars, 16);
                    terminal_writestring(hex_chars);
                    break;
                case 'p':
                    terminal_writehexdoubleword(va_arg(argp, uint64_t));
                    break;
                default: 
                    terminal_writestring("Printf format string not supported");
                    break;
            }
        } else {
            terminal_putchar(c);
        }
        i++;
        c = fmt[i];
    }
    va_end(argp);
}