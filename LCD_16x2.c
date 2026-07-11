/* 
 * File:   main.h
 * Author: Punith B
 *
 * Created on 21 January, 2025, 2:23 PM
 */

#include "LCD_16x2.h"

static boolean lcd_initialized = FALSE;   /**< LCD Initializatin Status.*/

/* Private Function Prototype*/
#ifdef USE_LCD_BUSY_FLAG
static void lcd_busy( void );
#else
static void lcd_delay_ms( u32_t ms );
#endif


/**
 * @brief Initialize 16x2 LCD Module.
 *
 * Initialize 16x2 LCD Module in 8-bit mode.
 * 
 */
void LCD_Init(void)
{
#if(USE_LCD_BUSY_FLAG == TRUE)
  lcd_initialized = TRUE;     // Set to True if using delay mode
#endif
  LCD_DATA_DIR  = 0x00;
  LCD_RS_DIR    = 0;
  LCD_RW_DIR    = 0;
  LCD_EN_DIR    = 0;
#if(USE_LCD_BUSY_FLAG == TRUE)
  lcd_busy();
#elif(USER_DEFINED_DELAY == TRUE)
  lcd_delay_ms(2);
#else
  __delay_ms(2);
#endif
  LCD_Cmd(LCD_16x2_INIT_8_2);
  LCD_Cmd(LCD_DISP_ON_CUR_ON);
  LCD_Cmd(LCD_DISP_ON_CUR_OFF);
  LCD_Cmd(LCD_CLEAR);
  LCD_Cmd(LCD_ENTRY_MODE);
  LCD_Cmd(LCD_FIRST_ROW);
  lcd_initialized = TRUE; 
}

/**
 * @brief Send Command to LCD.
 *
 * Send Command to LCD, use the following commands.
 * <b>LCD_16x2_INIT,LCD_DISP_ON_CUR_ON,LCD_DISP_ON_CUR_OFF,LCD_DISP_ON_CUR_BLNK,
 * LCD_FIRST_ROW,LCD_SECOND_ROW,LCD_CLEAR</b>.
 * @param command Command to Send to the LCD.
 */
void LCD_Cmd(u8_t command)
{
  LCD_DATA = command;
  LCD_RS = 0;
  LCD_RW = 0;
  LCD_EnablePulse();
}

/**
 * @brief Write Data on LCD.
 *
 * Write Data on LCD, specified as arguments.
 * @param Data Data to Write on LCD.
 */
void LCD_Write(u8_t Data)
{
  if( !lcd_initialized )
  {
    LCD_Init();   // Re-Initialize LCD
  }
  else
  {
      /* Do Nothing */
  }
  
  if( lcd_initialized )
  {
    LCD_DATA = Data;
    LCD_RS = 1;
    LCD_RW = 0;
    LCD_EnablePulse();
  }
  else
  {
      /* Do Nothing */
  }
}

/**
 * @brief Write String on LCD.
 *
 * Write String on LCD, specified as arguments.
 * @param *msg First Character Address of the String.
 * @note String Must be terminated by NULL Character.
 */
void LCD_WriteText(char *msg)
{
  while(*msg)
  {
    LCD_Write(*msg);
    msg++;
  }
}
void LCD_SetCursor(u8_t row, u8_t col) {
    u8_t pos;
    if (row == 1) {
        pos = 0x80 + (col - 1); // First row
    } else if (row == 2) {
        pos = 0xC0 + (col - 1); // Second row
    }
    LCD_Cmd(pos);
}
void LCD_WriteChar(u8_t ch)
{
    // Send data to LCD
    LCD_Write(ch);
}

void LCD_Clear(void)
{
    LCD_Cmd(0x01); // 0x01 is clear display command
    __delay_ms(2);     // Delay for LCD to clear
}

void LCD_EnablePulse(void)
{
    LCD_EN = 1;
    Nop();
    Nop();
    Nop();
    LCD_EN = 0;
    
#if(USE_LCD_BUSY_FLAG == TRUE)
    lcd_busy();
#elif(USER_DEFINED_DELAY == TRUE)
    lcd_delay_ms(2);
#else
    __delay_ms(2);
#endif
    
}
#if(USE_LCD_BUSY_FLAG == TRUE) 
/**
 * @brief Lcd Busy.
 *
 * Wait for LCD Controller to get Ready.
 * @note Timeout Counter is added to protect the system from hanging state. In 
 * most of the cases timeout counter value is < 50 but as clear command takes 
 * time, and at that point counter value is around < 1800. Things will change 
 * with operating frequency of micro. Please re-evaluate the optimum value for
 * your setup.
 */
static void lcd_busy( void )
{
  u32_t timeout = 0u;
  lcd_initialized = TRUE;               // Become False if, initialization fails
  TRISDbits.TRISD7 = 1;                 // Input Pin  
  LCD_EN = 1;
  LCD_RS = 0;
  LCD_RW = 1;
  while( PORTDbits.RD7 )
  {
    LCD_EN = 0;
    Nop();
    Nop();
    Nop();
    LCD_EN = 1;
    timeout++;
    if( timeout > 2500u)
    {
      lcd_initialized = FALSE;
      break;
    }
  }
  TRISDbits.TRISD7 = 0;    // Output Pin
  LCD_RW = 0;
}
#else
/**
 * @brief Delay For LCD.
 *
 * @warning Note Accurate, approximate.
 */
#if(USER_DEFINED_DELAY == TRUE)
static void lcd_delay_ms( u32_t ms )
{
  u32_t i,j = 0;
  for(i=0;i<=ms;i++)
  {
    for(j=0;j<150u;j++)
      ;
  }
}
#endif
#endif





//#include "LCD_16x2.h"
//
//static boolean lcd_initialized = FALSE;   /**< LCD Initializatin Status.*/
//
///* Private Function Prototype*/
//#ifdef USE_LCD_BUSY_FLAG
//static void lcd_busy( void );
//#else
//static void lcd_delay_ms( u32_t ms );
//#endif
//
//
///**
// * @brief Initialize 16x2 LCD Module.
// *
// * Initialize 16x2 LCD Module in 8-bit mode.
// * 
// */
//void LCD_Init(void)
//{
//#if(USE_LCD_BUSY_FLAG == TRUE)
//  lcd_initialized = TRUE;     // Set to True if using delay mode
//#endif
//  LCD_DATA_DIR  = 0x00;
//  LCD_RS_DIR    = 0x00;
//  LCD_RW_DIR    = 0x00;
//  LCD_EN_DIR    = 0x00;
//#if(USE_LCD_BUSY_FLAG == TRUE)
//  lcd_busy();
//#elif(USER_DEFINED_DELAY == TRUE)
//  lcd_delay_ms(2);
//#else
//  __delay_ms(2);
//#endif
//  LCD_Cmd(LCD_16x2_4_bit_mode);
// //LCD_Cmd(LCD_DISP_ON_CUR_ON);
//  LCD_Cmd(LCD_16x2_INIT_4_2);
//  LCD_Cmd(LCD_DISP_ON_CUR_OFF);
// // LCD_Cmd(LCD_CLEAR);
//  LCD_Cmd(LCD_ENTRY_MODE);
//   LCD_Cmd(LCD_CLEAR);
//  //LCD_Cmd(LCD_FIRST_ROW);
//  lcd_initialized = TRUE; 
//}
//
///**
// * @brief Send Command to LCD.
// *
// * Send Command to LCD, use the following commands.
// * <b>LCD_16x2_INIT,LCD_DISP_ON_CUR_ON,LCD_DISP_ON_CUR_OFF,LCD_DISP_ON_CUR_BLNK,
// * LCD_FIRST_ROW,LCD_SECOND_ROW,LCD_CLEAR</b>.
// * @param command Command to Send to the LCD.
// */
//void LCD_Cmd(u8_t command)
//{
//  LCD_DATA = (LCD_DATA & 0x0F) | (command & 0xF0); // upper nibble
//    LCD_RS = 0;
//    LCD_RW = 0;
//    LCD_EN = 1; __delay_ms(2); LCD_EN = 0;
//
//    __delay_ms(2);
//    LCD_DATA = (LCD_DATA & 0x0F) | ((command << 4) & 0xF0); // lower nibble
//    LCD_EN = 1; __delay_ms(2); LCD_EN = 0;
//    __delay_ms(2);
//}
//
///**
// * @brief Write Data on LCD.
// *
// * Write Data on LCD, specified as arguments.
//void LCD_Write
// * @param Data Data to Write on LCD.
// */
//void LCD_Write(u8_t Data)
//{
//  if( !lcd_initialized )
//  {
//    LCD_Init();   // Re-Initialize LCD
//  }
//  else
//  {
//      /* Do Nothing */
//  }
//  
//  if( lcd_initialized )
//  {
//   LCD_DATA = (LCD_DATA & 0x0F) | (Data & 0xF0);
//   LCD_RW = 0; 
//   LCD_RS = 1;
//    LCD_EN = 1; __delay_ms(2); LCD_EN = 0;
//
//    __delay_ms(2);
//    LCD_DATA = (LCD_DATA & 0x0F) | ((Data << 4) & 0xF0);
//    LCD_EN = 1; __delay_ms(2); LCD_EN = 0;
//    __delay_ms(2);
//  }
//  else
//  {
//      /* Do Nothing */
//  }
//}
//
///**
// * @brief Write String on LCD.
// *
// * Write String on LCD, specified as arguments.
// * @param *msg First Character Address of the String.
// * @note String Must be terminated by NULL Character.
// */
//void LCD_WriteText(char *msg)
//{
//  while(*msg)
//  {
//    LCD_Write(*msg);
//    msg++;
//  }
//}
//void LCD_SetCursor(u8_t row, u8_t col) {
//    u8_t pos;
//    if (row == 1) {
//        pos = 0x80 + (col - 1); // First row
//    } else if (row == 2) {
//        pos = 0xC0 + (col - 1); // Second row
//    }
//    LCD_Cmd(pos);
//}
////void LCD_WriteChar(u8_t ch)
////{
////    // Send data to LCD
////    LCD_Write(ch);
////}
////
//void LCD_Clear(void)
//{
//    LCD_Cmd(0x01); // 0x01 is clear display command
//    __delay_ms(2);     // Delay for LCD to clear
//}
//
//void LCD_EnablePulse(void)
//{
//    LCD_EN = 1;
//    Nop();
//    Nop();
//    Nop();
//    LCD_EN = 0;
//    
//#if(USE_LCD_BUSY_FLAG == TRUE)
//    lcd_busy();
//#elif(USER_DEFINED_DELAY == TRUE)
//    lcd_delay_ms(2);
//#else
//    __delay_ms(2);
//#endif
//    
//}
//#if(USE_LCD_BUSY_FLAG == TRUE) 
///**
// * @brief Lcd Busy.
// *
// * Wait for LCD Controller to get Ready.
// * @note Timeout Counter is added to protect the system from hanging state. In 
// * most of the cases timeout counter value is < 50 but as clear command takes 
// * time, and at that point counter value is around < 1800. Things will change 
// * with operating frequency of micro. Please re-evaluate the optimum value for
// * your setup.
// */
//static void lcd_busy( void )
//{
//  u32_t timeout = 0u;
//  lcd_initialized = TRUE;               // Become False if, initialization fails
//  TRISDbits.TRISD7 = 1;                 // Input Pin  
//  LCD_EN = 1;
//  LCD_RS = 0;
//  LCD_RW = 1;
//  while( PORTDbits.RD7 )
//  {
//    LCD_EN = 0;
//    Nop();
//    Nop();
//    Nop();
//    LCD_EN = 1;
//    timeout++;
//    if( timeout > 2500u)
//    {
//      lcd_initialized = FALSE;
//      break;
//    }
//  }
//  TRISDbits.TRISD7 = 0;    // Output Pin
//  LCD_RW = 0;
//}
//#else
///**
// * @brief Delay For LCD.
// *
// * @warning Note Accurate, approximate.
// */
//#if(USER_DEFINED_DELAY == TRUE)
//static void lcd_delay_ms( u32_t ms )
//{
//  u32_t i,j = 0;
//  for(i=0;i<=ms;i++)
//  {
//    for(j=0;j<150u;j++)
//      ;
//  }
//}
//#endif
//#endif
//
