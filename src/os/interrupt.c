#include "os/interrupt.h"
#include "utils/asm.h"

void init_pic(uint8_t irqs) {
  // init PIC
  outb(PIC_COMMAND_PORT, PIC_COMMAND_INIT);

  // after init, the PIC expects 4 configuration bytes
  outb(PIC_DATA_PORT, PIC_INTERRUPT_OFFSET); // set master PIC interrupt offset
  outb(PIC_DATA_PORT, 0);
  outb(PIC_DATA_PORT, 1); // use 8086 mode

  // unmask all specified IRQs
  outb(PIC_DATA_PORT, ~irqs);
}

void set_idt(idt_t *idt, void handler_entry(void)) {
	*idt = (idt_t) {
		.offset_low = (uint32_t)handler_entry & 0xffff,
		.selector = 0x10,	// points to GDP entry 2 (the text section)
		.attributes = 0x8e,	// interrupt gate type
		.offset_high = (uint32_t)handler_entry >> 16,
	};
}