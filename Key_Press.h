/* 
 * File:   keypress_led.h
 * Author: Punith B
 *
 * Created on 4 December, 2025, 8:37 AM
 */

#ifndef KEYPRESS_LED_H
#define	KEYPRESS_LED_H

#define KEYPRESS_LED_DIR TRISDbits.TRISD0
#define KEYPRESS_KEY_DIR TRISBbits.TRISB0

#define KEYPRESS_LED LATDbits.LATD0
#define KEYPRESS_KEY PORTBbits.RB0

#ifdef	__cplusplus
extern "C" {
#endif




#ifdef	__cplusplus
}
#endif

#endif	/* KEYPRESS_LED_H */

