#ifndef _KEYBOARD_H_
#define _KEYBOARD_H_

#include "os/interrupt.h"

#define PS2_DATA_PORT 0x60
#define PS2_CONTROL_PORT 0x64

#define PS2_COMMAND_CONFIG 0x60
#define PS2_COMMAND_DISABLE_PORT_2 0xa7
#define PS2_COMMAND_DISABLE_PORT_1 0xad
#define PS2_COMMAND_ENABLE_PORT_1 0xae

typedef enum {
  Up = 0,
  Down = 1,
  Left = 2,
  Right = 3,
  Enter = 4
} KeyCode;

/*
 * Configure the PS/2 keyboard hardware interface to handle
 * keyboard interrupts.
 * 
 * @param idt pointer to interrupt descriptor table
*/
void keyboard_init(idt_t *idt);

/*
 * Check if a particular key is currently being pressed.
 *
 * @param code keycode of key to check
 * @return 1 if pressed, 0 if not
*/
uint8_t check_pressed(KeyCode code);

#endif