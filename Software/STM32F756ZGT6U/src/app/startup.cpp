#include "usart/usart.hpp"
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
  void WWDG_Handler(void)                    __attribute__((weak, alias("Default_Handler")));
  void PVD_Handler(void)                     __attribute__((weak, alias("Default_Handler")));
  void TAMP_STAMP_Handler(void)              __attribute__((weak, alias("Default_Handler")));
  void RTC_WKUP_Handler(void)                __attribute__((weak, alias("Default_Handler")));
  void FLASH_Handler(void)                   __attribute__((weak, alias("Default_Handler")));
  void RCC_Handler(void)                     __attribute__((weak, alias("Default_Handler")));
  void EXTI0_Handler(void)                   __attribute__((weak, alias("Default_Handler")));
  void EXTI1_Handler(void)                   __attribute__((weak, alias("Default_Handler")));
  void EXTI2_Handler(void)                   __attribute__((weak, alias("Default_Handler")));
  void EXTI3_Handler(void)                   __attribute__((weak, alias("Default_Handler")));
  void EXTI4_Handler(void)                   __attribute__((weak, alias("Default_Handler")));
  void DMA1_Stream0_Handler(void)            __attribute__((weak, alias("Default_Handler")));
  void DMA1_Stream1_Handler(void)            __attribute__((weak, alias("Default_Handler")));
  void DMA1_Stream2_Handler(void)            __attribute__((weak, alias("Default_Handler")));
  void DMA1_Stream3_Handler(void)            __attribute__((weak, alias("Default_Handler")));
  void DMA1_Stream4_Handler(void)            __attribute__((weak, alias("Default_Handler")));
  void DMA1_Stream5_Handler(void)            __attribute__((weak, alias("Default_Handler")));
  void DMA1_Stream6_Handler(void)            __attribute__((weak, alias("Default_Handler")));
  void ADC_Handler(void)                     __attribute__((weak, alias("Default_Handler")));
  void CAN1_TX_Handler(void)                 __attribute__((weak, alias("Default_Handler")));
  void CAN1_RX0_Handler(void)                __attribute__((weak, alias("Default_Handler")));
  void CAN1_RX1_Handler(void)                __attribute__((weak, alias("Default_Handler")));
  void CAN1_SCE_Handler(void)                __attribute__((weak, alias("Default_Handler")));
  void EXTI9_5_Handler(void)                 __attribute__((weak, alias("Default_Handler")));
  void TIM1_BRK_TIM9_Handler(void)           __attribute__((weak, alias("Default_Handler")));
  void TIM1_UP_TIM10_Handler(void)           __attribute__((weak, alias("Default_Handler")));
  void TIM1_TRG_COM_TIM11_Handler(void)      __attribute__((weak, alias("Default_Handler")));
  void TIM1_CC_Handler(void)                 __attribute__((weak, alias("Default_Handler")));
  void TIM2_Handler(void)                    __attribute__((weak, alias("Default_Handler")));
  void TIM3_Handler(void)                    __attribute__((weak, alias("Default_Handler")));
  void TIM4_Handler(void)                    __attribute__((weak, alias("Default_Handler")));
  void I2C1_EV_Handler(void)                 __attribute__((weak, alias("Default_Handler")));
  void I2C1_ER_Handler(void)                 __attribute__((weak, alias("Default_Handler")));
  void I2C2_EV_Handler(void)                 __attribute__((weak, alias("Default_Handler")));
  void I2C2_ER_Handler(void)                 __attribute__((weak, alias("Default_Handler")));
  void SPI1_Handler(void)                    __attribute__((weak, alias("Default_Handler")));
  void SPI2_Handler(void)                    __attribute__((weak, alias("Default_Handler")));
  void USART1_Handler(void);
  void USART2_Handler(void);
  void USART3_Handler(void);
  void EXTI15_10_Handler(void)               __attribute__((weak, alias("Default_Handler")));
  void RTC_Alarm_Handler(void)               __attribute__((weak, alias("Default_Handler")));
  void OTG_FS_WKUP_Handler(void)             __attribute__((weak, alias("Default_Handler")));
  void TIM8_BRK_TIM12_Handler(void)          __attribute__((weak, alias("Default_Handler")));
  void TIM8_UP_TIM13_Handler(void)           __attribute__((weak, alias("Default_Handler")));
  void TIM8_TRG_COM_TIM14_Handler(void)      __attribute__((weak, alias("Default_Handler")));
  void TIM8_CC_Handler(void)                 __attribute__((weak, alias("Default_Handler")));
  void DMA1_Stream7_Handler(void)            __attribute__((weak, alias("Default_Handler")));
  void FSMC_Handler(void)                    __attribute__((weak, alias("Default_Handler")));
  void SDMMC1_Handler(void)                  __attribute__((weak, alias("Default_Handler")));
  void TIM5_Handler(void)                    __attribute__((weak, alias("Default_Handler")));
  void SPI3_Handler(void)                    __attribute__((weak, alias("Default_Handler")));
  void UART4_Handler(void)                   __attribute__((weak, alias("Default_Handler")));
  void UART5_Handler(void)                   __attribute__((weak, alias("Default_Handler")));
  void TIM6_DAC_Handler(void)                __attribute__((weak, alias("Default_Handler")));
  void TIM7_Handler(void)                    __attribute__((weak, alias("Default_Handler")));
  void DMA2_Stream0_Handler(void)            __attribute__((weak, alias("Default_Handler")));
  void DMA2_Stream1_Handler(void)            __attribute__((weak, alias("Default_Handler")));
  void DMA2_Stream2_Handler(void)            __attribute__((weak, alias("Default_Handler")));
  void DMA2_Stream3_Handler(void)            __attribute__((weak, alias("Default_Handler")));
  void DMA2_Stream4_Handler(void)            __attribute__((weak, alias("Default_Handler")));
  void ETH_Handler(void)                     __attribute__((weak, alias("Default_Handler")));
  void ETH_WKUP_Handler(void)                __attribute__((weak, alias("Default_Handler")));
  void CAN2_TX_Handler(void)                 __attribute__((weak, alias("Default_Handler")));
  void CAN2_RX0_Handler(void)                __attribute__((weak, alias("Default_Handler")));
  void CAN2_RX1_Handler(void)                __attribute__((weak, alias("Default_Handler")));
  void CAN2_SCE_Handler(void)                __attribute__((weak, alias("Default_Handler")));
  void OTG_FS_Handler(void)                  __attribute__((weak, alias("Default_Handler")));
  void DMA2_Stream5_Handler(void)            __attribute__((weak, alias("Default_Handler")));
  void DMA2_Stream6_Handler(void)            __attribute__((weak, alias("Default_Handler")));
  void DMA2_Stream7_Handler(void)            __attribute__((weak, alias("Default_Handler")));
  void USART6_Handler(void)                  __attribute__((weak, alias("Default_Handler")));
  void I2C3_EV_Handler(void)                 __attribute__((weak, alias("Default_Handler")));
  void I2C3_ER_Handler(void)                 __attribute__((weak, alias("Default_Handler")));
  void OTG_HS_EP1_OUT_Handler(void)          __attribute__((weak, alias("Default_Handler")));
  void OTG_HS_EP1_IN_Handler(void)           __attribute__((weak, alias("Default_Handler")));
  void OTG_HS_WKUP_Handler(void)             __attribute__((weak, alias("Default_Handler")));
  void OTG_HS_Handler(void)                  __attribute__((weak, alias("Default_Handler")));
  void DCMI_Handler(void)                    __attribute__((weak, alias("Default_Handler")));
  void CRYP_Handler(void)                    __attribute__((weak, alias("Default_Handler")));
  void HASH_RNG_Handler(void)                __attribute__((weak, alias("Default_Handler")));
  void FPU_Handler(void)                     __attribute__((weak, alias("Default_Handler")));
  void UART7_Handler(void)                   __attribute__((weak, alias("Default_Handler")));
  void UART8_Handler(void)                   __attribute__((weak, alias("Default_Handler")));
  void SPI4_Handler(void)                    __attribute__((weak, alias("Default_Handler")));
  void SPI5_Handler(void)                    __attribute__((weak, alias("Default_Handler")));
  void SPI6_Handler(void)                    __attribute__((weak, alias("Default_Handler")));
  void SAI1_Handler(void)                    __attribute__((weak, alias("Default_Handler")));
  void LCD_TFT_Handler(void)                 __attribute__((weak, alias("Default_Handler")));
  void LCD_TFT_ER_Handler(void)              __attribute__((weak, alias("Default_Handler")));
  void DMA2D_Handler(void)                   __attribute__((weak, alias("Default_Handler")));
  void SAI2_Handler(void)                    __attribute__((weak, alias("Default_Handler")));
  void QuadSPI_Handler(void)                 __attribute__((weak, alias("Default_Handler")));
  void LP_Timer1_Handler(void)               __attribute__((weak, alias("Default_Handler")));
  void HDMI_CEC_Handler(void)                __attribute__((weak, alias("Default_Handler")));
  void I2C4_EV_Handler(void)                 __attribute__((weak, alias("Default_Handler")));
  void I2C4_ER_Handler(void)                 __attribute__((weak, alias("Default_Handler")));
  void SPDIFRX_Handler(void)                 __attribute__((weak, alias("Default_Handler")));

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
    (uint32_t)&WWDG_Handler,                     /* 0    WWDG */
    (uint32_t)&PVD_Handler,                      /* 1    PVD */
    (uint32_t)&TAMP_STAMP_Handler,               /* 2    TAMP_STAMP */
    (uint32_t)&RTC_WKUP_Handler,                 /* 3    RTC_WKUP */
    (uint32_t)&FLASH_Handler,                    /* 4    FLASH */
    (uint32_t)&RCC_Handler,                      /* 5    RCC */
    (uint32_t)&EXTI0_Handler,                    /* 6    EXTI0 */
    (uint32_t)&EXTI1_Handler,                    /* 7    EXTI1 */
    (uint32_t)&EXTI2_Handler,                    /* 8    EXTI2 */
    (uint32_t)&EXTI3_Handler,                    /* 9    EXTI3 */
    (uint32_t)&EXTI4_Handler,                    /* 10   EXTI4 */
    (uint32_t)&DMA1_Stream0_Handler,             /* 11   DMA1_Stream0 */
    (uint32_t)&DMA1_Stream1_Handler,             /* 12   DMA1_Stream1 */
    (uint32_t)&DMA1_Stream2_Handler,             /* 13   DMA1_Stream2 */
    (uint32_t)&DMA1_Stream3_Handler,             /* 14   DMA1_Stream3 */
    (uint32_t)&DMA1_Stream4_Handler,             /* 15   DMA1_Stream4 */
    (uint32_t)&DMA1_Stream5_Handler,             /* 16   DMA1_Stream5 */
    (uint32_t)&DMA1_Stream6_Handler,             /* 17   DMA1_Stream6 */
    (uint32_t)&ADC_Handler,                      /* 18   ADC */
    (uint32_t)&CAN1_TX_Handler,                  /* 19   CAN1_TX */
    (uint32_t)&CAN1_RX0_Handler,                 /* 20   CAN1_RX0 */
    (uint32_t)&CAN1_RX1_Handler,                 /* 21   CAN1_RX1 */
    (uint32_t)&CAN1_SCE_Handler,                 /* 22   CAN1_SCE */
    (uint32_t)&EXTI9_5_Handler,                  /* 23   EXTI9_5 */
    (uint32_t)&TIM1_BRK_TIM9_Handler,            /* 24   TIM1_BRK_TIM9 */
    (uint32_t)&TIM1_UP_TIM10_Handler,            /* 25   TIM1_UP_TIM10 */
    (uint32_t)&TIM1_TRG_COM_TIM11_Handler,       /* 26   TIM1_TRG_COM_TIM11 */
    (uint32_t)&TIM1_CC_Handler,                  /* 27   TIM1_CC */
    (uint32_t)&TIM2_Handler,                     /* 28   TIM2 */
    (uint32_t)&TIM3_Handler,                     /* 29   TIM3 */
    (uint32_t)&TIM4_Handler,                     /* 30   TIM4 */
    (uint32_t)&I2C1_EV_Handler,                  /* 31   I2C1_EV */
    (uint32_t)&I2C1_ER_Handler,                  /* 32   I2C1_ER */
    (uint32_t)&I2C2_EV_Handler,                  /* 33   I2C2_EV */
    (uint32_t)&I2C2_ER_Handler,                  /* 34   I2C2_ER */
    (uint32_t)&SPI1_Handler,                     /* 35   SPI1 */
    (uint32_t)&SPI2_Handler,                     /* 36   SPI2 */
    (uint32_t)&USART1_Handler,                   /* 37   USART1 */
    (uint32_t)&USART2_Handler,                   /* 38   USART2 */
    (uint32_t)&USART3_Handler,                   /* 39   USART3 */
    (uint32_t)&EXTI15_10_Handler,                /* 40   EXTI15_10 */
    (uint32_t)&RTC_Alarm_Handler,                /* 41   RTC_Alarm */
    (uint32_t)&OTG_FS_WKUP_Handler,              /* 42   OTG_FS_WKUP */
    (uint32_t)&TIM8_BRK_TIM12_Handler,           /* 43   TIM8_BRK_TIM12 */
    (uint32_t)&TIM8_UP_TIM13_Handler,            /* 44   TIM8_UP_TIM13 */
    (uint32_t)&TIM8_TRG_COM_TIM14_Handler,       /* 45   TIM8_TRG_COM_TIM14 */
    (uint32_t)&TIM8_CC_Handler,                  /* 46   TIM8_CC */
    (uint32_t)&DMA1_Stream7_Handler,             /* 47   DMA1_Stream7 */
    (uint32_t)&FSMC_Handler,                     /* 48   FSMC */
    (uint32_t)&SDMMC1_Handler,                   /* 49   SDMMC1 */
    (uint32_t)&TIM5_Handler,                     /* 50   TIM5 */
    (uint32_t)&SPI3_Handler,                     /* 51   SPI3 */
    (uint32_t)&UART4_Handler,                    /* 52   UART4 */
    (uint32_t)&UART5_Handler,                    /* 53   UART5 */
    (uint32_t)&TIM6_DAC_Handler,                 /* 54   TIM6_DAC */
    (uint32_t)&TIM7_Handler,                     /* 55   TIM7 */
    (uint32_t)&DMA2_Stream0_Handler,             /* 56   DMA2_Stream0 */
    (uint32_t)&DMA2_Stream1_Handler,             /* 57   DMA2_Stream1 */
    (uint32_t)&DMA2_Stream2_Handler,             /* 58   DMA2_Stream2 */
    (uint32_t)&DMA2_Stream3_Handler,             /* 59   DMA2_Stream3 */
    (uint32_t)&DMA2_Stream4_Handler,             /* 60   DMA2_Stream4 */
    (uint32_t)&ETH_Handler,                      /* 61   ETH */
    (uint32_t)&ETH_WKUP_Handler,                 /* 62   ETH_WKUP */
    (uint32_t)&CAN2_TX_Handler,                  /* 63   CAN2_TX */
    (uint32_t)&CAN2_RX0_Handler,                 /* 64   CAN2_RX0 */
    (uint32_t)&CAN2_RX1_Handler,                 /* 65   CAN2_RX1 */
    (uint32_t)&CAN2_SCE_Handler,                 /* 66   CAN2_SCE */
    (uint32_t)&OTG_FS_Handler,                   /* 67   OTG_FS */
    (uint32_t)&DMA2_Stream5_Handler,             /* 68   DMA2_Stream5 */
    (uint32_t)&DMA2_Stream6_Handler,             /* 69   DMA2_Stream6 */
    (uint32_t)&DMA2_Stream7_Handler,             /* 70   DMA2_Stream7 */
    (uint32_t)&USART6_Handler,                   /* 71   USART6 */
    (uint32_t)&I2C3_EV_Handler,                  /* 72   I2C3_EV */
    (uint32_t)&I2C3_ER_Handler,                  /* 73   I2C3_ER */
    (uint32_t)&OTG_HS_EP1_OUT_Handler,           /* 74   OTG_HS_EP1_OUT */
    (uint32_t)&OTG_HS_EP1_IN_Handler,            /* 75   OTG_HS_EP1_IN */
    (uint32_t)&OTG_HS_WKUP_Handler,              /* 76   OTG_HS_WKUP */
    (uint32_t)&OTG_HS_Handler,                   /* 77   OTG_HS */
    (uint32_t)&DCMI_Handler,                     /* 78   DCMI */
    (uint32_t)&CRYP_Handler,                     /* 79   CRYP */
    (uint32_t)&HASH_RNG_Handler,                 /* 80   HASH_RNG */
    (uint32_t)&FPU_Handler,                      /* 81   FPU */
    (uint32_t)&UART7_Handler,                    /* 82   UART7 */
    (uint32_t)&UART8_Handler,                    /* 83   UART8 */
    (uint32_t)&SPI4_Handler,                     /* 84   SPI4 */
    (uint32_t)&SPI5_Handler,                     /* 85   SPI5 */
    (uint32_t)&SPI6_Handler,                     /* 86   SPI6 */
    (uint32_t)&SAI1_Handler,                     /* 87   SAI1 */
    (uint32_t)&LCD_TFT_Handler,                  /* 88   LCD-TFT */
    (uint32_t)&LCD_TFT_ER_Handler,               /* 89   LCD-TFT Error */
    (uint32_t)&DMA2D_Handler,                    /* 90   DMA2D */
    (uint32_t)&SAI2_Handler,                     /* 91   SAI2 */
    (uint32_t)&QuadSPI_Handler,                  /* 92   QuadSPI */
    (uint32_t)&LP_Timer1_Handler,                /* 93   LP Timer1 */
    (uint32_t)&HDMI_CEC_Handler,                 /* 94   HDMI-CEC */
    (uint32_t)&I2C4_EV_Handler,                  /* 95   I2C4_EV */
    (uint32_t)&I2C4_ER_Handler,                  /* 96   I2C4_ER */
    (uint32_t)&SPDIFRX_Handler,                  /* 97   SPDIFRX */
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

  /**
   * @brief USART 1 interrupt handler
   * This writes a byte received upon an interrupt into the ring buffer that stores input data
   */
  void USART1_Handler(void)
  {
    usart::usart_1.read(input_buffer::ib);
  }

  /**
   * @brief USART 2 interrupt handler
   * This writes a byte received upon an interrupt into the ring buffer that stores input data
   */
  void USART2_Handler(void)
  {
    usart::usart_2.read(input_buffer::ib);
  }

  /**
   * @brief USART 3 interrupt handler
   * This writes a byte received upon an interrupt into the ring buffer that stores input data
   */
  void USART3_Handler(void)
  {
    usart::usart_3.read(input_buffer::ib);
  }
  
  /**
   * @brief Default interrupt handler.
   *
   * This handler is executed when an unimplemented interrupt occurs.
   * It enters an infinite loop to halt program execution.
   */
  void Default_Handler(void)
  {
    while (1);
  }

  /* required by newlib */
  void _init(void)
  {
  }

  /**
   * @brief Grow the newlib heap.
   *
   * malloc reaches this through _sbrk_r. The break starts at __heap_start
   * and must not pass __heap_end. Returning (void*)-1 tells malloc the
   * request failed.
   */
  void* _sbrk(int incr)
  {
    static uint8_t* brk = &__heap_start;
    uint8_t* prev = brk;

    if (brk + incr > &__heap_end)
      return (void*)-1;

    brk += incr;
    return prev;
  }

  /** abort() calls this. There is no OS to return to. */
  void _exit(int)
  {
    while (1);
  }

  int _kill(int, int)
  {
    return -1;
  }

  int _getpid(void)
  {
    return 1;
  }

}
