/* 
 * File:   LCD_16x2.h
 * Author: Punith B
 *
 * Created on 23 January, 2025, 2:49 PM
 */

#ifndef LCD_16X2_H
#define	LCD_16X2_H

#include "config.h"

#define USE_LCD_BUSY_FLAG       FALSE               /**< Use Busy Bit instead of Delay.*/
#define USER_DEFINED_DELAY      FALSE               /**< User Defined delay through for Loop.*/
#define LCD_ROWS                2u                  /**< Total Number of Row in LCD.*/
#define LCD_COLS                16u                 /**< Total Number of Column in LCD.*/
#define LCD_BUFFER_LEN          (LCD_COLS + 1)      /**< No of characters in a row buffer.*/


#ifdef	__cplusplus
extern "C" {
#endif

#define LCD_DATA                LATD                  /**< LCD Data Lines.*/
#define LCD_DATA_DIR            TRISD                 /**< LCD Data Lines Direction.*/
#define LCD_RS                  PORTCbits.RC0         /**< LCD RS Pin.*/
#define LCD_RW                  PORTCbits.RC1         /**< LCD RW Pin.*/
#define LCD_EN                  PORTCbits.RC2         /**< LCD EN Pin.*/
#define LCD_RS_DIR              TRISCbits.TRISC0      /**< LCD RS Pin Direction.*/
#define LCD_RW_DIR              TRISCbits.TRISC1      /**< LCD RW Pin Direction.*/
#define LCD_EN_DIR              TRISCbits.TRISC2      /**< LCD EN Pin Direction.*/

/* LCD Commands */
#define LCD_16x2_INIT_8_1                   0x30    /**< Initialize 16x2 Lcd in 8-bit, 1 Line Mode.*/
#define LCD_16x2_INIT_8_2                   0x38    /**< Initialize 16x2 Lcd in 8-bit, 2 Line Mode.*/
#define LCD_16x2_INIT_4_1                   0x20    /**< Initialize 16x2 Lcd in 8-bit, 2 Line Mode.*/
#define LCD_16x2_INIT_4_2                   0x28    /**< Initialize 16x2 Lcd in 8-bit, 2 Line Mode.*/
#define LCD_16x2_4_bit_mode                 0x02
#define LCD_DISP_ON_CUR_ON                  0x0E    /**< LCD Display On Cursor On.*/
#define LCD_DISP_ON_CUR_OFF                 0x0C    /**< LCD Display On Cursor Off.*/
#define LCD_DISP_ON_CUR_BLNK                0x0F    /**< LCD Display On Cursor Blink.*/
#define LCD_ENTRY_MODE                      0x06    /**< LCD Entry Mode. */
#define LCD_FIRST_ROW                       0x80    /**< Move Pointer to First Row.*/
#define LCD_SECOND_ROW                      0xC0    /**< Move Pointer to Second Row.*/
#define LCD_CLEAR                           0x01    /**< Clear LCD Display.*/
#define LCD_SHIFT_ENTIRE_DISP_LEFT          0x18    /**< Shift Entire Display Left. */
#define LCD_SHIFT_ENTIRE_DISP_RIGHT         0x1C    /**< Shift Entire Display Right.*/
#define LCD_MOV_CURS_LEFT_ONE_CHAR          0x10    /**< Move Pointer to Second Row.*/
#define LCD_MOV_CURS_RIGHT_ONE_CHAR         0x14    /**< Clear LCD Display.*/
#define LCD_DISPLAY_OFF_CURS_OFF            0x08    /**< Display OFF Cursor OFF.*/
 
/* LCD Function Prototypes */
void LCD_Init(void);
void LCD_Cmd(u8_t command);
void LCD_Write(u8_t Data);
void LCD_WriteText( char *msg);
void LCD_SetCursor(u8_t, u8_t);
void LCD_EnablePulse(void);
void LCD_Clear(void);          // Clears the LCD display
void LCD_WriteChar(u8_t ch); // Writes a single character to the LCD

#ifdef	__cplusplus
}
#endif

#endif	/* LCD_16X2_H */

