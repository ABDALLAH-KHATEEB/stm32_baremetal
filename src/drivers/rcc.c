/*=========================================================================
 * firmware project
 * file: rcc.c
 * Author: Your Name
 * Description: Implementation of Reset and Clock Control (RCC) functions.
 * =======================================================================*/

#include "rcc.h"
#include "stdint.h"

// ----------------------------------------------------------------------
// 1. دالة تهيئة ساعة النظام (System Clock Initialization)
// ----------------------------------------------------------------------
void RCC_InitSysClock(void) {
    // Set HSI as System Clock Source (SYSCLK) by clearing bits 1:0 in CFGR
    // HSI (0x0) is the default, but clearing ensures configuration.
    RCC->RCC_CFGR &= ~(0x3U << 0);
}


// ----------------------------------------------------------------------
// 2. دالة تفعيل ساعة الطرفية (Peripheral Clock Enable)
// ----------------------------------------------------------------------
void RCC_EnableClock(uint32_t PeriphClockMask) {
    
    // Enable peripheral clock in the APB2ENR register
    RCC->RCC_APB2ENR |= PeriphClockMask;

    // Dummy read for clock synchronization
    (void)RCC->RCC_APB2ENR; 
}
