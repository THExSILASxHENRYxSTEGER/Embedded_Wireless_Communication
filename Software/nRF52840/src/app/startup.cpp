#include "uart/uart.hpp"
#include "input_buffer/input_buffer.hpp"

#include <stdint.h>

/** Ensure C linkage for vector table and handlers */
extern "C"
{

  /** Linker symbols */
  extern uint32_t _estack;    // End of stack address
  
  extern uint32_t _sidata;    // Start of initialized data in Flash memory
  extern uint32_t _sdata;     // Start of initialized data in RAM
  extern uint32_t _edata;     // End of initialized data in RAM
  
  extern uint32_t _sbss;      // Start of uninitialized data in RAM
  extern uint32_t _ebss;      // End of uninitialized data in RAM

  extern uint8_t __heap_start; // First byte newlib may hand out
  extern uint8_t __heap_end;   // One past the last byte of the heap
  
  /** libc constructor function */
  extern void __libc_init_array(void);

  /**
   * @brief Forward declarations of system relevant functions.
   */
  int main(void);    
  //void SystemInit(void);
  void Default_Handler(void);
  
  /**
   * @brief Exception and interrupt handler declarations.
   *
   * These handlers are placed in the interrupt vector table. Unless overridden
   * by the application, each handler is defined as a weak alias to
   * Default_Handler.
   */
   void Reset_Handler(void);
   void NMI_Handler(void)                     __attribute__((weak, alias("Default_Handler")));
   void HardFault_Handler(void)               __attribute__((weak, alias("Default_Handler")));
   void MemManage_Handler(void)               __attribute__((weak, alias("Default_Handler")));
   void BusFault_Handler(void)                __attribute__((weak, alias("Default_Handler")));
   void UsageFault_Handler(void)              __attribute__((weak, alias("Default_Handler")));
   void SVCall_Handler(void)                  __attribute__((weak, alias("Default_Handler")));
   void DebugMon_Handler(void)                __attribute__((weak, alias("Default_Handler")));
   void PendSV_Handler(void)                  __attribute__((weak, alias("Default_Handler")));
   void SysTick_Handler(void)                 __attribute__((weak, alias("Default_Handler")));
   void CLOCK_POWER_GPIO_Handler(void)        __attribute__((weak, alias("Default_Handler")));
   void RADIO_Handler(void)                   __attribute__((weak, alias("Default_Handler")));
   void UART_Handler(void);
   void SPI0_TWI0_Handler(void)               __attribute__((weak, alias("Default_Handler")));
   void SPI1_TWI1_Handler(void)               __attribute__((weak, alias("Default_Handler")));
   void NFCT_Handler(void)                    __attribute__((weak, alias("Default_Handler")));
   void GPIOTE_Handler(void)                  __attribute__((weak, alias("Default_Handler")));
   void SAADC_Handler(void)                   __attribute__((weak, alias("Default_Handler")));
   void TIMER0_Handler(void)                  __attribute__((weak, alias("Default_Handler")));
   void TIMER1_Handler(void)                  __attribute__((weak, alias("Default_Handler")));
   void TIMER2_Handler(void)                  __attribute__((weak, alias("Default_Handler")));
   void RTC0_Handler(void)                    __attribute__((weak, alias("Default_Handler")));
   void TEMP_Handler(void)                    __attribute__((weak, alias("Default_Handler")));
   void RNG_Handler(void)                     __attribute__((weak, alias("Default_Handler")));
   void ECB_Handler(void)                     __attribute__((weak, alias("Default_Handler")));
   void AAR_CCM_Handler(void)                 __attribute__((weak, alias("Default_Handler")));
   void WDT_Handler(void)                     __attribute__((weak, alias("Default_Handler")));
   void RTC1_Handler(void)                    __attribute__((weak, alias("Default_Handler")));
   void QDEC_Handler(void)                    __attribute__((weak, alias("Default_Handler")));
   void COMP_LPCOMP_Handler(void)             __attribute__((weak, alias("Default_Handler")));
   void EGU0_SWI0_Handler(void)               __attribute__((weak, alias("Default_Handler")));
   void EGU1_SWI1_Handler(void)               __attribute__((weak, alias("Default_Handler")));
   void EGU2_SWI2_Handler(void)               __attribute__((weak, alias("Default_Handler")));
   void EGU3_SWI3_Handler(void)               __attribute__((weak, alias("Default_Handler")));
   void EGU4_SWI4_Handler(void)               __attribute__((weak, alias("Default_Handler")));
   void EGU5_SWI5_Handler(void)               __attribute__((weak, alias("Default_Handler")));
   void TIMER3_Handler(void)                  __attribute__((weak, alias("Default_Handler")));
   void TIMER4_Handler(void)                  __attribute__((weak, alias("Default_Handler")));
   void PWM0_Handler(void)                    __attribute__((weak, alias("Default_Handler")));
   void PDM_Handler(void)                     __attribute__((weak, alias("Default_Handler")));
   void ACL_NVMC_Handler(void)                __attribute__((weak, alias("Default_Handler")));
   void PPI_Handler(void)                     __attribute__((weak, alias("Default_Handler")));
   void MWU_Handler(void)                     __attribute__((weak, alias("Default_Handler")));
   void PWM1_Handler(void)                    __attribute__((weak, alias("Default_Handler")));
   void PWM2_Handler(void)                    __attribute__((weak, alias("Default_Handler")));
   void SPI2_Handler(void)                    __attribute__((weak, alias("Default_Handler")));
   void RTC2_Handler(void)                    __attribute__((weak, alias("Default_Handler")));
   void I2S_Handler(void)                     __attribute__((weak, alias("Default_Handler")));
   void FPU_Handler(void)                     __attribute__((weak, alias("Default_Handler")));
   void USBD_Handler(void)                    __attribute__((weak, alias("Default_Handler")));
   void UARTE1_Handler(void)                  __attribute__((weak, alias("Default_Handler")));
   void QSPI_Handler(void)                    __attribute__((weak, alias("Default_Handler")));
   void CRYPTOCELL_Handler(void)              __attribute__((weak, alias("Default_Handler")));
   void PWM3_Handler(void)                    __attribute__((weak, alias("Default_Handler")));
   void SPIM3_Handler(void)                   __attribute__((weak, alias("Default_Handler")));


  /**
   * @brief Interrupt table in Memory.
   *
   * Layout matches RM0385 Table 44 (STM32F75xxx / STM32F74xxx vector table).
   * Upon any called interrupt, the function that is written to the corresponding
   * vector address is called and executed. These functions are the ones implemented above.
   * the actual table is written to memory in the linker file ls.ld.
   */
  __attribute__((section(".isr_vector"), aligned(512), used))
  const uint32_t vectors[] =
  {
    (uint32_t)&_estack,                          /* 0x0000 0000  Initial SP */
    (uint32_t)&Reset_Handler,                    /* 0x0000 0004  Reset */
    (uint32_t)&NMI_Handler,                      /* 0x0000 0008  NMI */
    (uint32_t)&HardFault_Handler,                /* 0x0000 000C  HardFault */
    (uint32_t)&MemManage_Handler,                /* 0x0000 0010  MemManage */
    (uint32_t)&BusFault_Handler,                 /* 0x0000 0014  BusFault */
    (uint32_t)&UsageFault_Handler,               /* 0x0000 0018  UsageFault */
    0,                                           /* 0x0000 001C  Reserved */
    0,                                           /* 0x0000 0020  Reserved */
    0,                                           /* 0x0000 0024  Reserved */
    0,                                           /* 0x0000 0028  Reserved */
    (uint32_t)&SVCall_Handler,                   /* 0x0000 002C  SVCall */
    (uint32_t)&DebugMon_Handler,                 /* 0x0000 0030  Debug Monitor */
    0,                                           /* 0x0000 0034  Reserved */
    (uint32_t)&PendSV_Handler,                   /* 0x0000 0038  PendSV */
    (uint32_t)&SysTick_Handler,                  /* 0x0000 003C  SysTick */
    (uint32_t)&CLOCK_POWER_GPIO_Handler,         
    (uint32_t)&RADIO_Handler,
    (uint32_t)&UART_Handler,
    (uint32_t)&SPI0_TWI0_Handler,                /* 0x0000 004C  SPI0_TWI0 */
    (uint32_t)&SPI1_TWI1_Handler,                /* 0x0000 0050  SPI1_TWI1 */
    (uint32_t)&NFCT_Handler,                     /* 0x0000 0054  NFCT */
    (uint32_t)&GPIOTE_Handler,                   /* 0x0000 0058  GPIOTE */
    (uint32_t)&SAADC_Handler,                    /* 0x0000 005C  SAADC */
    (uint32_t)&TIMER0_Handler,                   /* 0x0000 0060  TIMER0 */
    (uint32_t)&TIMER1_Handler,                   /* 0x0000 0064  TIMER1 */
    (uint32_t)&TIMER2_Handler,                   /* 0x0000 0068  TIMER2 */
    (uint32_t)&RTC0_Handler,                     /* 0x0000 006C  RTC0 */
    (uint32_t)&TEMP_Handler,                     /* 0x0000 0070  TEMP */
    (uint32_t)&RNG_Handler,                      /* 0x0000 0074  RNG */
    (uint32_t)&ECB_Handler,                      /* 0x0000 0078  ECB */
    (uint32_t)&AAR_CCM_Handler,                  /* 0x0000 007C  AAR_CCM */
    (uint32_t)&WDT_Handler,                      /* 0x0000 0080  WDT */
    (uint32_t)&RTC1_Handler,                     /* 0x0000 0084  RTC1 */
    (uint32_t)&QDEC_Handler,                     /* 0x0000 0088  QDEC */
    (uint32_t)&COMP_LPCOMP_Handler,              /* 0x0000 008C  COMP_LPCOMP */
    (uint32_t)&EGU0_SWI0_Handler,                /* 0x0000 0090  EGU0_SWI0 */
    (uint32_t)&EGU1_SWI1_Handler,                /* 0x0000 0094  EGU1_SWI1 */
    (uint32_t)&EGU2_SWI2_Handler,                /* 0x0000 0098  EGU2_SWI2 */
    (uint32_t)&EGU3_SWI3_Handler,                /* 0x0000 009C  EGU3_SWI3 */
    (uint32_t)&EGU4_SWI4_Handler,                /* 0x0000 00A0  EGU4_SWI4 */
    (uint32_t)&EGU5_SWI5_Handler,                /* 0x0000 00A4  EGU5_SWI5 */
    (uint32_t)&TIMER3_Handler,                   /* 0x0000 00A8  TIMER3 */
    (uint32_t)&TIMER4_Handler,                   /* 0x0000 00AC  TIMER4 */
    (uint32_t)&PWM0_Handler,                     /* 0x0000 00B0  PWM0 */
    (uint32_t)&PDM_Handler,                      /* 0x0000 00B4  PDM */
    (uint32_t)&ACL_NVMC_Handler,                 /* 0x0000 00B8  ACL_NVMC */
    (uint32_t)&PPI_Handler,                      /* 0x0000 00BC  PPI */
    (uint32_t)&MWU_Handler,                      /* 0x0000 00C0  MWU */
    (uint32_t)&PWM1_Handler,                     /* 0x0000 00C4  PWM1 */
    (uint32_t)&PWM2_Handler,                     /* 0x0000 00C8  PWM2 */
    (uint32_t)&SPI2_Handler,                     /* 0x0000 00CC  SPI2 */
    (uint32_t)&RTC2_Handler,                     /* 0x0000 00D0  RTC2 */
    (uint32_t)&I2S_Handler,                      /* 0x0000 00D4  I2S */
    (uint32_t)&FPU_Handler,                      /* 0x0000 00D8  FPU */
    (uint32_t)&USBD_Handler,                     /* 0x0000 00DC  USBD */
    (uint32_t)&UARTE1_Handler,                   /* 0x0000 00E0  UARTE1 */
    (uint32_t)&QSPI_Handler,                     /* 0x0000 00E4  QSPI */
    (uint32_t)&CRYPTOCELL_Handler,               /* 0x0000 00E8  CRYPTOCELL */
    0,                                           /* 0x0000 00EC  Reserved */
    0,                                           /* 0x0000 00F0  Reserved */
    (uint32_t)&PWM3_Handler,                     /* 0x0000 00F4  PWM3 */
    0,                                           /* 0x0000 00F8  Reserved */
    (uint32_t)&SPIM3_Handler,                    /* 0x0000 00FC  SPIM3 */
  };

  /**
   * @brief Reset interrupt handler to get to main.
   * 
   * First write all initialized variables from flash memory to RAM.
   * Then, zero initialize all uninitialized variables.
   * Call __libc_init_array to construct all global objects.
   * Finally, enter main.
   */
  void Reset_Handler(void)
  {
    uint32_t *src;
    uint32_t *dst;
 
    /** Copy initialized data from FLASH to RAM */
    src = &_sidata;
    dst = &_sdata;
    while (dst < &_edata)
      *dst++ = *src++;
 
    /** Zero initialize BSS */
    dst = &_sbss;
    while (dst < &_ebss)
      *dst++ = 0;
 
    /** Call all global C++ constructors */
    __libc_init_array();
 
    /* Enter main */
    main();
 
    /** Infinite loop if main returns */
    while (1);
  }

  void UART_Handler(void)
  {
    bool transfer_complete = uart::uart.recv_byte(input_buffer::ib);
    if (transfer_complete)
    {
      uart::uart.send_string(input_buffer::ib);
      input_buffer::ib.clear();
    }
  }

  void Default_Handler(void)
  {
    while(true);
  }

    /* required by newlib */
    void _init(void){}
}