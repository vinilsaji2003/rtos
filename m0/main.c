#include<stdint.h>

#define RCC_AHB1ENR ((volatile uint32_t *)0x40023830)
#define GPIOA_MODER ((volatile uint32_t *)0x40020000)
#define GPIOA_ODR	((volatile uint32_t *)0x40020014)

//For UART
#define RCC_APB1ENR  ((volatile uint32_t *)0x40023840)   /* RCC base + 0x40 */
#define GPIOA_AFRL   ((volatile uint32_t *)0x40020020)   /* GPIOA base + 0x20 */
#define USART2_BRR   ((volatile uint32_t *)0x40004408)
#define USART2_CR1    ((volatile uint32_t *)0x4000440C)
#define USART2_SR    ((volatile uint32_t *)0x40004400)  
#define USART2_DR    ((volatile uint32_t *)0x40004404)


void uart2_init(void)
{
    *RCC_AHB1ENR |= (1u << 0);
    *RCC_APB1ENR |= (1u << 17);

    *GPIOA_MODER = (*GPIOA_MODER & ~((3u << 4) | (3u << 6)))
                 | (2u << 4) | (2u << 6);

    *GPIOA_AFRL  = (*GPIOA_AFRL & ~((0xFu << 8) | (0xFu << 12)))
                 | (7u << 8) | (7u << 12);
	*USART2_BRR = 0x8B;

	*USART2_CR1 |= (1u << 3); 
	*USART2_CR1 |= (1u << 13); 

}
void uart2_putc(char c)
{
    while ((*USART2_SR & (1u << 7)) == 0) {
        /* wait until TXE = 1: DR is free for the next character */
    }
    *USART2_DR = (uint32_t)c;
}
void uart_puts(char *s){
	while(*s != '\0'){
		uart2_putc(*s);
		s++;
	}
}


int main(void){
	volatile uint32_t *rcc = RCC_AHB1ENR;
	*rcc = *rcc | 1u;
	volatile uint32_t *gamod = GPIOA_MODER;

	*gamod = (*gamod & ~(3u << 10)) | (1u << 10);

	volatile uint32_t *gaodr = GPIOA_ODR;
	volatile uint32_t counter = 0;

	uart2_init();
	char s[] = "Hello\n";
	uart_puts(s);
	while (1){
		if (counter % 500000 == 0){
			*gaodr = *gaodr ^ (1u << 5);
		}
		counter = counter + 1;
	}

}
