#ifndef __LCD_INIT_H
#define __LCD_INIT_H

#include"gpio.h"

#define USE_HORIZONTAL 1  //设置横屏或者竖屏显示 0或1为竖屏 2或3为横屏


#if USE_HORIZONTAL==0||USE_HORIZONTAL==1
#define LCD_W 128
#define LCD_H 160

#else
#define LCD_W 160
#define LCD_H 128
#endif

/*LCD端口定义*/
#define LCD_RES_Clr()  HAL_GPIO_WritePin(TFT_RES_PD10_GPIO_Port,TFT_RES_PD10_Pin,GPIO_PIN_RESET)//RES
#define LCD_RES_Set()  HAL_GPIO_WritePin(TFT_RES_PD10_GPIO_Port,TFT_RES_PD10_Pin,GPIO_PIN_SET)

#define LCD_DC_Clr()   HAL_GPIO_WritePin(TFT_DC_PD9_GPIO_Port,TFT_DC_PD9_Pin,GPIO_PIN_RESET)//DC
#define LCD_DC_Set()   HAL_GPIO_WritePin(TFT_DC_PD9_GPIO_Port,TFT_DC_PD9_Pin,GPIO_PIN_SET)

#define LCD_CS_Clr()   HAL_GPIO_WritePin(SPI2_NSS_PB12_GPIO_Port,SPI2_NSS_PB12_Pin,GPIO_PIN_RESET)//CS
#define LCD_CS_Set()   HAL_GPIO_WritePin(SPI2_NSS_PB12_GPIO_Port,SPI2_NSS_PB12_Pin,GPIO_PIN_SET)

#define LCD_BLK_Clr()  HAL_GPIO_WritePin(TFT_BL_PD8_GPIO_Port,TFT_BL_PD8_Pin,GPIO_PIN_RESET)//BLK
#define LCD_BLK_Set()  HAL_GPIO_WritePin(TFT_BL_PD8_GPIO_Port,TFT_BL_PD8_Pin,GPIO_PIN_SET)

void LCD_GPIO_Init(void); /*初始化GPIO*/
void LCD_Writ_Bus(uint8_t dat); //模拟SPI时序
void LCD_WR_DATA8(uint8_t dat); /*写入一个字节*/
void LCD_WR_DATA(uint16_t dat); /*写入两个字节*/
void LCD_WR_REG(uint8_t dat); /*写入一个指令*/
void LCD_Address_Set(uint16_t x1,uint16_t y1,uint16_t x2,uint16_t y2); /*设置坐标函数*/
void LCD_Init(void); /*LCD初始化*/

#endif // __LCD_INIT_H