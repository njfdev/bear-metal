#include "utils/asm.h"
#include "os/interrupt.h"
#include "os/timer.h"

static volatile uint32_t total_millis = 0;

INTERRUPT_ENTRY(timer_int)
void timer_int() {
	total_millis+=1;
	
	// end of interrupt
	outb(PIC_COMMAND_PORT, PIC_COMMAND_EOI);
}

void timer_init(idt_t *idt) {
  // setup IRQ1 interrupt handler
  set_idt(idt+PIC_INTERRUPT_OFFSET, timer_int_entry);

  cli();

	// setup 1000 hz timer on channel 0 of PIT
  uint16_t pit_divisor = PIT_FREQ/1000;
	outb(PIT_COMMAND_PORT, 0b00000110); // channel 0 with square wave generator (mode 3)

  // send lower and upper bytes of pit_divisor
	outb(PIT_DATA_PORT, pit_divisor&0xff);
	outb(PIT_DATA_PORT, pit_divisor>>8);

  sti();
}

// accuracy can be off by a lot (1 ms error plus any if it misses a count)
void timer_sleep(unsigned int ms) {
  uint32_t ms_start = total_millis;

  while (ms > total_millis-ms_start) {
    __asm__ volatile ("hlt");
  }
}

uint32_t millis() {
  return total_millis;
}