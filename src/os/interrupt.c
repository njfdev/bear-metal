#include "os/interrupt.h"

void set_idt(idt_t *idt, void handler_entry(void)) {
	*idt = (idt_t) {
		.offset_low = (uint32_t)handler_entry & 0xffff,
		.selector = 0x10,	// points to GDP entry 2 (the text section)
		.attributes = 0x8e,	// interrupt gate type
		.offset_high = (uint32_t)handler_entry >> 16,
	};
}