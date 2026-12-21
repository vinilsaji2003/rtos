ENTRY(Reset_Handler)                     /* first code to run: the reset handler        */

MEMORY
{
  FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 512K
  RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 128K
}

_e_stack = ORIGIN(RAM) + LENGTH(RAM);    /* top of RAM = 0x20020000, initial SP         */

SECTIONS
{
  .isr_vector :                          /* vector table: first in flash, 0x08000000    */
  {
    KEEP(*(.isr_vector))                 /* never discard it, nothing "calls" it        */
  } > FLASH

  .text :                                /* code and read-only data, in flash           */
  {
    *(.text)    *(.text.*)               /* functions from every .o file                */
    *(.rodata)  *(.rodata.*)             /* constants, string literals                  */
    . = ALIGN(4);
  } > FLASH

  .data :                                /* initialised globals: run in RAM...          */
  {
    . = ALIGN(4);
    _sdata = .;                          /* start of .data in RAM                       */
    *(.data)    *(.data.*)
    . = ALIGN(4);
    _edata = .;                          /* end of .data in RAM                         */
  } > RAM AT > FLASH                     /* ...but their initial values stored in flash */

  _sidata = LOADADDR(.data);             /* where those initial values sit in flash     */

  .bss (NOLOAD) :                        /* zero-initialised globals, RAM only          */
  {
    . = ALIGN(4);
    _sbss = .;                           /* start of .bss                               */
    *(.bss)     *(.bss.*)    *(COMMON)
    . = ALIGN(4);
    _ebss = .;                           /* end of .bss                                 */
  } > RAM
}
