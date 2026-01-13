/*=========================================================================
 * firmware project
 * file: main.c
 * Author: Abd allah Khateeb
 * Description: Main application file (Input PB6 controls Output PA5).
 * =======================================================================*/

#include "stdint.h"
#include "rcc.h"
#include "gpio.h"//system_stm32f1xx

// 💡 Simple Blocking Delay Function
/*void Delay_ms(uint32_t ms) {
    // This value is approximate for a noticeable delay (adjust based on CPU clock)
    volatile uint32_t i, j;
    for (i = 0; i < ms; i++) {
        for (j = 0; j < 2000; j++); 
    }
}*/

int main(void) {
    
    // ---------------------------------------------
    // 1. Clock Initialization
    // ---------------------------------------------
    RCC_InitSysClock(); 
    
    // Enable clock for GPIOA (for PA5/LED)
    RCC_EnableClock(RCC_GPIOA_EN); 
    
    // Enable clock for GPIOB (for PB6/Input)
    RCC_EnableClock(RCC_GPIOB_EN); 

    // ---------------------------------------------
    // 2. GPIO Pin Initialization
    // ---------------------------------------------
    
    // 💡 PA5: Output, 50MHz (e.g., controlling an LED)
    CompleteIniPin(GPIOA, 7, OUTPUT_50MHZ_MODE, 0); 

    // 🔘 PB6: Floating Input (connected to a button or external signal)
    CompleteIniPin(GPIOB, 6, INPUT_PULL, 1); 
    
    // ---------------------------------------------
    // 3. Main Application Loop
    // ---------------------------------------------
    
    while (1) {
        
        // Read the current state of PB6
        uint8_t pb6_state = GPIO_ReadPin(GPIOB, 6);
        
        // Use the input state to control the output pin PA5
        // If PB6 is HIGH, PA5 is set HIGH (LED ON)
        // If PB6 is LOW, PA5 is set LOW (LED OFF)
        GPIO_WritePin(GPIOA, 7, pb6_state);
        
        // Debounce/Polling delay
       // Delay_ms(10); 
    }
}
