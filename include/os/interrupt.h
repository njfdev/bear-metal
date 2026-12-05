#ifndef _INTERRUPT_H_
#define _INTERRUPT_H_

#include <stdint.h>

#define IRQ_1 1 << 0
#define IRQ_2 1 << 1
#define IRQ_3 1 << 2
#define IRQ_4 1 << 3
#define IRQ_5 1 << 4
#define IRQ_6 1 << 5
#define IRQ_7 1 << 6
#define IRQ_8 1 << 7

#define PIC_COMMAND_PORT 0x20
#define PIC_DATA_PORT 0x21
#define PIC_INTERRUPT_OFFSET 0x20

#define PIC_COMMAND_INIT 0x11
#define PIC_COMMAND_EOI 0x20

typedef struct {
	uint16_t offset_low;
	uint16_t selector;
	uint8_t unused;
	uint8_t attributes;
	uint16_t offset_high;
} __attribute__((packed)) idt_t;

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

/*
 * Initializes the Programmable Interrupt Controller and
 * enables the given IRQs based on an irq mask.
 * 
 * @irqs bit mask for IRQs
*/
void init_pic(uint8_t irqs);

/*
 * Sets an IDT entry as an interrupt gate type (0x8e) pointing
 * to a given interrupt handler function.
 * 
 * @param idt Pointer to the IDT entry to set
 * @param handler Interrupt handler function
*/
void set_idt(idt_t *idt, void handler(void));

#endif