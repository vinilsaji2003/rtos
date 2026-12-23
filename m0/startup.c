#include<stdint.h>

extern uint32_t _e_stack;
extern uint32_t _sidata;
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;
volatile uint32_t Systick_Counter = 0;
int main(void);

void Reset_Handler(void){
	uint32_t *src = &_sidata;
	uint32_t *dst = &_sdata;

	while(dst < &_edata){
		*dst++ = *src++;
	}
	dst = &_sbss;
	while (dst < &_ebss){
		*dst++ = 0;
	}

	main();

	while(1){

	}
}


void Systick_Handler(void){
		Systick_Counter++;
}

void Default_Handler(void){
	while(1){
		//Just a forever loop
	}
}

const uint32_t vector_table[] __attribute__((section(".isr_vector"))) = {
	(uint32_t)(&_e_stack),
	(uint32_t)Reset_Handler,
	(uint32_t)Default_Handler,
	(uint32_t)Default_Handler,
	(uint32_t)Default_Handler,
	(uint32_t)Default_Handler,
	(uint32_t)Default_Handler,
	0,
	0,
	0,
	0,
	(uint32_t)Default_Handler,
	(uint32_t)Default_Handler,
	0,
	(uint32_t)Default_Handler,
	(uint32_t)Systick_Handler
};
