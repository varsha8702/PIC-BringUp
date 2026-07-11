/* 
 * File:   16x2_LCD.h
 * Author: Punith B
 *
 * Created on 20 January, 2025, 7:28 PM
 */

#ifndef _16X2_LCD_H
#define	_16X2_LCD_H

#include <xc.h>
#include "main.h"

/* External Declarations */
extern void LCD_Init(void);
extern void LCD_Command(unsigned char);
extern void LCD_Char(char);
extern void LCD_SetCursor(unsigned char, unsigned char);
extern void LCD_String(const char*);
extern void LCD_EnablePulse(void);

#ifdef	__cplusplus
extern "C" {
#endif




#ifdef	__cplusplus
}
#endif

#endif	/* 16X2_LCD_H */

