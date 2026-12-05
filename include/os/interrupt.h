#ifndef _INTERRUPT_H_
#define _INTERRUPT_H_

#include <stdint.h>

/*
 * Macro to create an interrupt entry point named <name>_entry the will
 * call the <name> function when called. The <name> handler must come immediately
 * after this macro statement.
 * 
 * @param name interrupt handler function name
*/
#define INTERRUPT_ENTRY(name) \
__attribute__((naked)) void name##_entry() { \
  __asm__ volatile ("call " #name); \
  __asm__ volatile ("iret"); \
} \
__attribute__((no_caller_saved_registers)) // this prevents the following C handler from corrupting existing state

typedef struct {
	uint16_t offset_low;
	uint16_t selector;
	uint8_t unused;
	uint8_t attributes;
	uint16_t offset_high;
} __attribute__((packed)) idt_t;


/*
 * Sets an IDT entry as an interrupt gate type (0x8e) pointing
 * to a given interrupt handler function.
 * 
 * @param idt Pointer to the IDT entry to set
 * @param handler Interrupt handler function
*/
void set_idt(idt_t *idt, void handler(void));

#endif