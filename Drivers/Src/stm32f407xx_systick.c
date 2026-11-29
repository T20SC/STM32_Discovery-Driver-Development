#include "../../Drivers/Inc/stm32f407xx_systick.h" 

/**
 * @brief  Configures SysTick for a 1 ms period, without starting it.
 *
 * Uses the processor clock, with the SysTick interrupt disabled.
 * The reload value is (AHB clock / 1000) - 1, e.g. 15999 at 16 MHz,
 * because one period lasts (reload value + 1) ticks.
 *
 * @note   Call once before using delay_ms().
 * @note   Call again if the system or AHB clock changes.
 * @note   RCC_GetAHB_CLK() currently assumes HSI is the system clock.
 */
void SYSTICK_Init() { 
    // stop the timer while configuring it (also disables its interrupt)
    SYST->SYST_CSR = 0 ;

    // writing any value clears the current count and COUNTFLAG
    SYST->SYST_CVR = 0 ;
    
    // reload value for a 1 ms period
    SYST->SYST_RVR = (RCC_GetAHB_CLK() / 1000U) - 1U ;

    // no interrupt: COUNTFLAG is polled instead
    CLR_BIT(SYST->SYST_CSR , SYST_CSR_TICKINT) ; 

    // count processor clock ticks
    SET_BIT(SYST->SYST_CSR , SYST_CSR_CLKSOURCE) ; 
} 

/**
 * @brief  Blocking delay in milliseconds.
 *
 * Starts SysTick, waits for one COUNTFLAG per millisecond,
 * then stops the timer. Reading CSR clears COUNTFLAG,
 * so each flag is counted only once.
 *
 * @param  ms  Number of milliseconds to wait. 0 skips the wait loop.
 *
 * @note   SYSTICK_Init() must be called first.
 * @note   Assumes nothing else changes SysTick or reads CSR.
 * @note   Timing is approximate: it depends on the clock's accuracy,
 *         plus a small overhead. Interrupts can lengthen the delay.
 * @note   Don't single-step through the wait: debugging can
 *         disturb the flag and timing.
 */
void delay_ms(uint32_t ms) { 

    // start a fresh period and clear any old COUNTFLAG
    SYST->SYST_CVR = 0 ;

    // start counting
    SET_BIT(SYST->SYST_CSR , SYST_CSR_ENABLE) ;

    // one pass = one millisecond
    for (uint32_t i = 0 ; i < ms ; i++) {
        while (GET_BIT(SYST->SYST_CSR , SYST_CSR_COUNTFLAG) == 0U) {
            // wait for the current period to end
        }
    }

    // stop the timer
    CLR_BIT(SYST->SYST_CSR , SYST_CSR_ENABLE) ;
}