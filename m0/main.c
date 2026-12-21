#include<stdint.h>

#define RCC_AHB1ENR ((volatile uint32_t *)0x40023830)
#define GPIOA_MODER ((volatile uint32_t *)0x40020000)
#define GPIOA_ODR	((volatile uint32_t *)0x40020014)
int main(void){
	volatile uint32_t *rcc = RCC_AHB1ENR;
	*rcc = *rcc | 1u;
	volatile uint32_t *gamod = GPIOA_MODER;

	*gamod = (*gamod & ~(3u << 10)) | (1u << 10);

	volatile uint32_t *gaodr = GPIOA_ODR;
	volatile uint32_t counter = 0;
	while (1){
		if (counter % 500000 == 0){
			*gaodr = *gaodr ^ (1u << 5);
		}
		counter = counter + 1;
	}

}
