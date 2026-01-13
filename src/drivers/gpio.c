/*=========================================================================
 * firmware project
 * file: gpio.c
 * Author: Abd allah Khateeb
 * Description: Implementation of GPIO control functions for STM32F103.
 * =======================================================================*/

#include "gpio.h"
#include "rcc.h"
#include "stdint.h"

// ----------------------------------------------------------------------
// 1. دالة تهيئة الدبوس (Pin Initialization Function)
// ----------------------------------------------------------------------
void CompleteIniPin(GPIO_TypeDef *GPIOx, uint8_t pin, uint8_t mode_cnf_value, uint8_t odr_value) {
    
    uint8_t shift = (pin % 8) * 4;
    
    // 1. Configure CRL (Pins 0-7) or CRH (Pins 8-15)
    if (pin < 8) {
        // Clear 4 bits and write new value
        GPIOx->GPIOx_CRL &= ~(0xFU << shift);
        GPIOx->GPIOx_CRL |= (mode_cnf_value << shift);
    } else {
        // Clear 4 bits and write new value
        GPIOx->GPIOx_CRH &= ~(0xFUL << shift);
        GPIOx->GPIOx_CRH |= (mode_cnf_value << shift);
    }

    // 2. Configure Pull-up/down in ODR if INPUT_PULL mode is selected
    if (mode_cnf_value == INPUT_PULL) {
        if (odr_value == INPUT_PULLUP_ODR) { 
            GPIOx->GPIOx_ODR |= (1U << pin); // Set ODR for Pull-up
        } else {
            GPIOx->GPIOx_ODR &= ~(1U << pin); // Reset ODR for Pull-down
        }
    }
}

// ----------------------------------------------------------------------
// 2. دالة كتابة قيمة على دبوس (Pin Write Function)
// ----------------------------------------------------------------------
void GPIO_WritePin(GPIO_TypeDef *GPIOx, uint8_t pin, uint8_t value) {
    
    if (value) {
        // Set Pin (HIGH) using BSRR low half
        GPIOx->GPIOx_BSRR = (1U << pin);
    } else {
        // Reset Pin (LOW) using BRR
        GPIOx->GPIOx_BRR = (1U << pin); 
    }
}

// ----------------------------------------------------------------------
// 3. دالة قراءة حالة دبوس (Pin Read Function)
// ----------------------------------------------------------------------
uint8_t GPIO_ReadPin(GPIO_TypeDef *GPIOx, uint8_t pin) {
    
    // Read IDR, shift the bit to position 0, and mask
    return (uint8_t)((GPIOx->GPIOx_IDR >> pin) & 0x01U);
}
