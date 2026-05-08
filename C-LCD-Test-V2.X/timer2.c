#include <xc.h>
#include "timer2.h"

/* Config Timer2 */
void TIMER2_Initialize(void)
{
	/* Timer2 disabled; prescaler=1:128; postscaler=1:2 */
	T2CON = 0x71;
    
    /* HFINTOSC as source clock */
	T2CLKCON = 0x03;   
}

/* Timer2 Delay = 1 ms x Time */
void TIMER2_Delay_ms(unsigned short Time)
{
    /* Timer2 enabled */
	T2CON |= 0x80; 
    
    while (Time != 0x00)
    {
                     
        /* Wait for TMR2IF = 1 */
        while ((PIR3 & 0x08) != 0x08)
              ;
        
        /* Decrement Time variable */
        Time-=1;
        
        /* Clear TMR2IF bit */
        PIR3 &= 0xF7;
        
        /* Reload TMR2 value */
        T2TMR = 0x00;
    }
             
    /* Timer2 disabled */
    T2CON &= 0x7F;
}