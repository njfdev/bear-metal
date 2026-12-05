#include "os/keyboard.h"
#include "utils/asm.h"
#include "os/interrupt.h"

// bit order: 0, 0, 0, enter, right, left, down, up
static volatile uint8_t key_mask = 0;
static volatile uint8_t last_byte = 0;

INTERRUPT_ENTRY(keyboard_int)
void keyboard_int() {
  // read byte
  uint8_t byte = inb(PS2_DATA_PORT);

  if (byte != 0xE0 && last_byte == 0xE0) {
    switch (byte) {
      case 0x48: // cursor up pressed
        key_mask |= 0b00000001;
        break;
      case 0x4b: // cursor left pressed
        key_mask |= 0b00000100;
        break;
      case 0x4d: // cursor right pressed
        key_mask |= 0b00001000;
        break;
      case 0x50: // cursor down pressed
        key_mask |= 0b00000010;
        break;


      case 0xc8: // cursor up released
        key_mask &= 0b11111110;
        break;
      case 0xcb: // cursor left released
        key_mask &= 0b11111011;
        break;
      case 0xcd: // cursor right released
        key_mask &= 0b11110111;
        break;
      case 0xd0: // cursor down released
        key_mask &= 0b11111101;
        break;
    }
  } else if (last_byte != 0xE0 && byte != 0xE0) {
    switch (byte) {
      case 0x1c: // enter pressed
        key_mask |= 0b00010000;
        break;
      case 0x9c: // enter released
        key_mask &= 0b11101111;
        break;
    }
  }

  last_byte = byte;

	// end of interrupt
	outb(PIC_COMMAND_PORT, PIC_COMMAND_EOI);
}

void keyboard_init(idt_t *idt) {
  cli();

  // setup IRQ2 interrupt handler
  set_idt(idt+PIC_INTERRUPT_OFFSET+1, keyboard_int_entry);

  // disable PS/2 device 1 and 2
  outb(PS2_CONTROL_PORT, PS2_COMMAND_DISABLE_PORT_1);
  outb(PS2_CONTROL_PORT, PS2_COMMAND_DISABLE_PORT_2);

  // from now on only device 1 is configured (keyboard)

  // flush buffer by reading from it
  inb(PS2_DATA_PORT);

  // update config byte to enable device 1
  uint8_t controller_config_byte = 0b01100101;
  outb(PS2_CONTROL_PORT, PS2_COMMAND_CONFIG);
  outb(PS2_CONTROL_PORT, controller_config_byte);

  // enable device 1
  outb(PS2_CONTROL_PORT, PS2_COMMAND_ENABLE_PORT_1);

  sti();
}

uint8_t check_pressed(KeyCode code) {
  return (key_mask >> code) & 1;
}