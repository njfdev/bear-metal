#ifndef _TIMER_H_
#define _TIMER_H_

#include "os/interrupt.h"

#define PIT_DATA_PORT 0x40
#define PIT_COMMAND_PORT 0x43

#define PIT_FREQ 1193182

/*
 * Configure the programmable interrupt timer with consistent
 * interrupts every 1 millisecond and automatic handling.
 * 
 * @param idt pointer to interrupt descriptor table
*/
void timer_init(idt_t *idt);

/*
 * Halt program execution for a number of milliseconds.
 *
 * @param ms number of milliseconds to sleep
*/
void timer_sleep(unsigned int ms);

/*
 * Get the current number of milliseconds that have elapsed since
 * boot time.
 * 
 * @return number of elapsed milliseconds
*/
uint32_t millis();

#endif