#ifndef MAIN_H
#define MAIN_H

#define _XTAL_FREQ 20000000

#define SW1					0x0E
#define SW2					0x0D
#define SW3					0x0B
#define SW4					0x07

#define LED_OFF 0
#define LED_ON 1

#define RIGHT_IND_ON() (PORTB = PORTB | 0xC0)
#define RIGHT_IND_OFF() (PORTB = PORTB & ~0xC0)
#define LEFT_IND_ON() (PORTB = PORTB | 0x03)
#define LEFT_IND_OFF() (PORTB = PORTB & ~0x03)
#define HAZARD_ON() (PORTB = PORTB | 0xC3)
#define HAZARD_OFF() (PORTB = PORTB & ~0xC3)
extern volatile unsigned char led_state, status;
int count = 0;

#endif