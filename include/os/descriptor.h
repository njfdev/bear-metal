#ifndef _DESCRIPTOR_H_
#define _DESCRIPTOR_H_

#include "os/interrupt.h"
#include <stdint.h>

typedef struct {
	uint16_t limit;
	uint32_t base;
} __attribute__((packed)) segment_info_t;

typedef struct {
	uint16_t limit_lower;
	uint16_t base_lower;
	uint8_t base_middle;
	uint8_t access;
	uint8_t limit_upper_and_flags;
	uint8_t base_upper;
} __attribute__((packed)) gdt_t;


/* 
 * Prepares the Global and Interrupt Descriptor Tables with
 * the necessary descriptors for operation (text and data
 * GDT descriptors). Also loads the corresponding registers
 * for the CPU to locate the tables.
 * 
 * @param gdt Location of static 256 element long gdt_t array
 * @param idt Location of static 256 element long idt_t array
*/
void init_descriptors(gdt_t gdt[256], idt_t idt[256]);

/*
 * Sets a GDT entry applying to the entire ram with a certain
 * access configuration.
 * 
 * @param gdt Pointer to the GDT entry to set
 * @param access Access byte as described by https://wiki.osdev.org/Global_Descriptor_Table#Segment_Descriptor
*/
void set_gdt(gdt_t *gdt, uint8_t access);

#endif