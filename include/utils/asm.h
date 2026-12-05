#ifndef _ASM_H_
#define _ASM_H_

#include <stdint.h>

/*
 * Call `outb` x86 instruction (write a single byte to a hardware IO port)
 *
 * @param value byte to write
 * @param port hardware IO port
*/
__attribute__((__no_caller_saved_registers__))
void outb(uint8_t value, uint16_t port);

/*
 * Call `inb` x86 instruction (read a single byte from a hardware IO port)
 *
 * @param port hardware IO port
 * @return byte from IO port
*/
__attribute__((__no_caller_saved_registers__))
uint8_t inb(uint16_t port);

/*
 * Call `cli` x86 instruction (clear interrupt flag)
*/
void cli();

/*
 * Call `sti` x86 instruction (set interrupt flag)
*/
void sti();

#endif