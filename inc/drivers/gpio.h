/*=========================================================================
 * firmware project
 * file: gpio.h
 * Author: Abd allah Khateeb
 * Description: GPIO register definitions and function prototypes for STM32F103.
 * =======================================================================*/
#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>

// Base addresses (STM32F103)
#define PERIPH_BASE 0x40000000U
#define APB2_BASE   (PERIPH_BASE + 0x00010000U)

// 🏗️ GPIO Register Structure (Offset: 0x0000 to 0x0018)
typedef struct {
    volatile uint32_t GPIOx_CRL;    // Port configuration register low (0x00)
    volatile uint32_t GPIOx_CRH;    // Port configuration register high (0x04)
    volatile uint32_t GPIOx_IDR;    // Port input data register (0x08)
    volatile uint32_t GPIOx_ODR;    // Port output data register (0x0C)
    volatile uint32_t GPIOx_BSRR;   // Port bit set/reset register (0x10)
    volatile uint32_t GPIOx_BRR;    // Port bit reset register (0x14)
    volatile uint32_t GPIOx_LCKR;   // Port configuration lock register (0x18)
} GPIO_TypeDef;

// 📍 GPIO Port Base Addresses
#define GPIOA ((GPIO_TypeDef *) (APB2_BASE + 0x0800U))
#define GPIOB ((GPIO_TypeDef *) (APB2_BASE + 0x0C00U))
#define GPIOC ((GPIO_TypeDef *) (APB2_BASE + 0x1000U))

// ⚙️ Input Modes (CNF + MODE = 4 bits)
#define INPUT_ANALOG    0x0   // CNF=00, MODE=00
#define INPUT_FLOATING  0x4   // CNF=01, MODE=00 (Used for PB6)
#define INPUT_PULL      0x8   // CNF=10, MODE=00

// ⬇️⬆️ Pull-up/down ODR Configuration (Used only with INPUT_PULL)
#define INPUT_PULLDOWN_ODR 0 // Write 0 to ODR
#define INPUT_PULLUP_ODR   1 // Write 1 to ODR

// 🚀 Output Modes (MODE defines speed, combined CNF defines type)
#define OUTPUT_10MHZ_MODE 0x1 // MODE=01 (CNF 00 or 01)
#define OUTPUT_2MHZ_MODE  0x2 // MODE=10 (CNF 00 or 01)
#define OUTPUT_50MHZ_MODE 0x3 // MODE=11 (CNF 00 or 01 - Used for PA5)

// 🖋️ Function Prototypes
void CompleteIniPin(GPIO_TypeDef *GPIOx, uint8_t pin, uint8_t mode_cnf_value, uint8_t odr_value);
void GPIO_WritePin(GPIO_TypeDef *GPIOx, uint8_t pin, uint8_t value);
uint8_t GPIO_ReadPin(GPIO_TypeDef *GPIOx, uint8_t pin);

#endif /* GPIO_H */
