/*=========================================================================
 * firmware project
 * file: rcc.h
 * Author: Your Name
 * Description: RCC register definitions and clock control macros.
 * =======================================================================*/
#ifndef RCC_H
#define RCC_H

#include <stdint.h>

// Base addresses (STM32F103)
#define PERIPH_BASE         0x40000000U
#define AHB_BASE            (PERIPH_BASE + 0x00020000U)
#define RCC_BASE            (AHB_BASE + 0x1000U)

// 🏗️ RCC Register Structure
typedef struct {
    volatile uint32_t RCC_CR;       
    volatile uint32_t RCC_CFGR;     
    volatile uint32_t RCC_CIR;      
    volatile uint32_t RCC_APB2RSTR; 
    volatile uint32_t RCC_APB1RSTR; 
    volatile uint32_t RCC_AHBENR;   
    volatile uint32_t RCC_APB2ENR;  // Peripheral clock enable register (GPIO clocks)
    volatile uint32_t RCC_APB1ENR;  
    volatile uint32_t RCC_BDCR;     
    volatile uint32_t RCC_CSR;      
} RCC_TypeDef;

// 📍 RCC Pointer (Ensures visibility in rcc.c)
#define RCC ((RCC_TypeDef *) RCC_BASE)

// ⚡ Peripheral Clock Enable Masks (in RCC_APB2ENR)
#define RCC_GPIOA_EN (1U << 2) // Bit 2: IO port A clock enable
#define RCC_GPIOB_EN (1U << 3) // Bit 3: IO port B clock enable
#define RCC_GPIOC_EN (1U << 4) // Bit 4: IO port C clock enable

// ⚙️ Function Prototypes
void RCC_InitSysClock(void);
void RCC_EnableClock(uint32_t PeriphClockMask);

#endif /* RCC_H */
