#include "lcd.h"
#include "lcd_init.h"
#include "lcdfont.h"

/**
 * @brief 在指定区域填充颜色
 * @param xsta 起始列地址
 * @param ysta 起始行地址
 * @param xend 结束列地址
 * @param yend 结束行地址
 * @param color 要填充的颜色
 * @retval none
 */
void LCD_Fill(u16 xsta,u16 ysta,u16 xend,u16 yend,u16 color) {
    u16 i, j;
    LCD_Address_Set(xsta, ysta, xend - 1, yend - 1); //设置显示范围
    for (i = ysta; i < yend; i++) {
        for (j = xsta; j < xend; j++) {
            LCD_WR_DATA(color);
        }
    }
}

/**
 * @brief 在指定位置画一个点
 * @param x 点的列地址
 * @param y 点的行地址
 * @param color 点的颜色
 * @retval none
 */
void LCD_DrawPoint(u16 x,u16 y,u16 color) {
    LCD_Address_Set(x, y, x, y); //设置光标位置
    LCD_WR_DATA(color);
}

/**
 * @brief 在指定位置画一条线
 * @param x1 起始点列地址
 * @param y1 起始点行地址
 * @param x2 终止点列地址
 * @param y2 终止点行地址
 * @param color 线的颜色
 * @retval none
 */
void LCD_DrawLine(u16 x1,u16 y1,u16 x2,u16 y2,u16 color) {
    u16 t;
    int xerr = 0, yerr = 0, delta_x, delta_y, distance;
    int incx, incy, uRow, uCol;
    delta_x = x2 - x1; //计算坐标增量
    delta_y = y2 - y1;
    uRow = x1; //画线起点坐标
    uCol = y1;
    if (delta_x > 0)incx = 1; //设置单步方向
    else if (delta_x == 0)incx = 0; //垂直线
    else {
        incx = -1;
        delta_x = -delta_x;
    }
    if (delta_y > 0)incy = 1;
    else if (delta_y == 0)incy = 0; //水平线
    else {
        incy = -1;
        delta_y = -delta_y;
    }
    if (delta_x > delta_y)distance = delta_x; //选取基本增量坐标轴
    else distance = delta_y;
    for (t = 0; t < distance + 1; t++) {
        LCD_DrawPoint(uRow, uCol, color); //画点
        xerr += delta_x;
        yerr += delta_y;
        if (xerr > distance) {
            xerr -= distance;
            uRow += incx;
        }
        if (yerr > distance) {
            yerr -= distance;
            uCol += incy;
        }
    }
}

/**
 * @brief 在指定位置画一个矩形
 * @param x1 起始点列地址
 * @param y1 起始点行地址
 * @param x2 终止点列地址
 * @param y2 终止点行地址
 * @param color 矩形的颜色
 * @retval none
 */
void LCD_DrawRectangle(u16 x1, u16 y1, u16 x2, u16 y2,u16 color) {
    LCD_DrawLine(x1, y1, x2, y1, color);
    LCD_DrawLine(x1, y1, x1, y2, color);
    LCD_DrawLine(x1, y2, x2, y2, color);
    LCD_DrawLine(x2, y1, x2, y2, color);
}

/**
 * @brief 在指定位置画一个圆
 * @param x0 圆心的列地址
 * @param y0 圆心的行地址
 * @param r 圆的半径
 * @param color 圆的颜色
 * @retval none
 */
void Draw_Circle(u16 x0,u16 y0,u8 r,u16 color) {
    int a, b;
    a = 0;
    b = r;
    while (a <= b) {
        LCD_DrawPoint(x0 - b, y0 - a, color); //3
        LCD_DrawPoint(x0 + b, y0 - a, color); //0
        LCD_DrawPoint(x0 - a, y0 + b, color); //1
        LCD_DrawPoint(x0 - a, y0 - b, color); //2
        LCD_DrawPoint(x0 + b, y0 + a, color); //4
        LCD_DrawPoint(x0 + a, y0 - b, color); //5
        LCD_DrawPoint(x0 + a, y0 + b, color); //6
        LCD_DrawPoint(x0 - b, y0 + a, color); //7
        a++;
        if ((a * a + b * b) > (r * r)) //判断要画的点是否过远
        {
            b--;
        }
    }
}

/**
 * @brief 显示汉字串
 * @param x 起始列地址
 * @param y 起始行地址
 * @param s 要显示的汉字串
 * @param fc 字的颜色
 * @param bc 字的背景色
 * @param sizey 字号 可选 12 16 24 32
 * @param mode 显示模式 0非叠加模式 1叠加模式
 * @retval none
 */
void LCD_ShowChinese(u16 x,u16 y,u8 *s,u16 fc,u16 bc,u8 sizey,u8 mode) {
    while (*s != 0) {
        if (sizey == 12) LCD_ShowChinese12x12(x, y, s, fc, bc, sizey, mode);
        else if (sizey == 16) LCD_ShowChinese16x16(x, y, s, fc, bc, sizey, mode);
        else if (sizey == 24) LCD_ShowChinese24x24(x, y, s, fc, bc, sizey, mode);
        else if (sizey == 32) LCD_ShowChinese32x32(x, y, s, fc, bc, sizey, mode);
        else return;
        s += 2;
        x += sizey;
    }
}

/**
 * @brief 显示单个字符
 * @param x 起始列地址
 * @param y 起始行地址
 * @param num 要显示的字符
 * @param fc 字的颜色
 * @param bc 字的背景色
 * @param sizey 字号 可选 12 16 24 32
 * @param mode 显示模式 0非叠加模式 1叠加模式
 * @retval none
 */
void LCD_ShowChar(u16 x,u16 y,u8 num,u16 fc,u16 bc,u8 sizey,u8 mode) {
    u8 temp, sizex, t, m = 0;
    u16 i, TypefaceNum; //一个字符所占字节大小
    u16 x0 = x;
    sizex = sizey / 2;
    TypefaceNum = (sizex / 8 + ((sizex % 8) ? 1 : 0)) * sizey;
    num = num - ' '; //得到偏移后的值
    LCD_Address_Set(x, y, x + sizex - 1, y + sizey - 1); //设置光标位置
    for (i = 0; i < TypefaceNum; i++) {
        if (sizey == 12)temp = ascii_1206[num][i]; //调用6x12字体
        else if (sizey == 16)temp = ascii_1608[num][i]; //调用8x16字体
        else if (sizey == 24)temp = ascii_2412[num][i]; //调用12x24字体
        else if (sizey == 32)temp = ascii_3216[num][i]; //调用16x32字体
        else return;
        for (t = 0; t < 8; t++) {
            if (!mode) //非叠加模式
            {
                if (temp & (0x01 << t))LCD_WR_DATA(fc);
                else LCD_WR_DATA(bc);
                m++;
                if (m % sizex == 0) {
                    m = 0;
                    break;
                }
            } else //叠加模式
            {
                if (temp & (0x01 << t))LCD_DrawPoint(x, y, fc); //画一个点
                x++;
                if ((x - x0) == sizex) {
                    x = x0;
                    y++;
                    break;
                }
            }
        }
    }
}

/**
 * @brief 显示字符串
 * @param x 起始列地址
 * @param y 起始行地址
 * @param p 要显示的字符串
 * @param fc 字的颜色
 * @param bc 字的背景色
 * @param sizey 字号 可选 12 16 24 32
 * @param mode 显示模式 0非叠加模式 1叠加模式
 * @retval none
 */
void LCD_ShowString(u16 x,u16 y, const u8 *p,u16 fc,u16 bc,u8 sizey,u8 mode) {
    while (*p != '\0') {
        LCD_ShowChar(x, y, *p, fc, bc, sizey, mode);
        x += sizey / 2;
        p++;
    }
}

/**
 * @brief 求幂
 * @param m 底数
 * @param n 指数
 * @retval 计算结果
 */
u32 mypow(u8 m,u8 n) {
    u32 result = 1;
    while (n--)result *= m;
    return result;
}

/**
 * @brief 显示整数变量
 * @param x 起始列地址
 * @param y 起始行地址
 * @param num 要显示的整数变量
 * @param len 要显示的位数
 * @param fc 字的颜色
 * @param bc 字的背景色
 * @param sizey 字号 可选 12 16 24 32
 * @retval none
 */
void LCD_ShowIntNum(u16 x,u16 y,u16 num,u8 len,u16 fc,u16 bc,u8 sizey) {
    u8 t, temp;
    u8 enshow = 0;
    u8 sizex = sizey / 2;
    for (t = 0; t < len; t++) {
        temp = (num / mypow(10, len - t - 1)) % 10;
        if (enshow == 0 && t < (len - 1)) {
            if (temp == 0) {
                LCD_ShowChar(x + t * sizex, y, ' ', fc, bc, sizey, 0);
                continue;
            } else enshow = 1;
        }
        LCD_ShowChar(x + t * sizex, y, temp + 48, fc, bc, sizey, 0);
    }
}

/**
 * @brief 显示两位小数变量
 * @param x 起始列地址
 * @param y 起始行地址
 * @param num 要显示的小数变量
 * @param len 要显示的位数
 * @param fc 字的颜色
 * @param bc 字的背景色
 * @param sizey 字号 可选 12 16 24 32
 * @retval none
 */
void LCD_ShowFloatNum1(u16 x,u16 y, float num,u8 len,u16 fc,u16 bc,u8 sizey) {
    u8 t, temp, sizex;
    u16 num1;
    sizex = sizey / 2;
    num1 = num * 100;
    for (t = 0; t < len; t++) {
        temp = (num1 / mypow(10, len - t - 1)) % 10;
        if (t == (len - 2)) {
            LCD_ShowChar(x + (len - 2) * sizex, y, '.', fc, bc, sizey, 0);
            t++;
            len += 1;
        }
        LCD_ShowChar(x + t * sizex, y, temp + 48, fc, bc, sizey, 0);
    }
}

/**
 * @brief 显示图片
 * @param x 起始列地址
 * @param y 起始行地址
 * @param length 图片长度
 * @param width 图片宽度
 * @param pic[] 图片数组
 * @retval none
 */
void LCD_ShowPicture(u16 x,u16 y,u16 length,u16 width, const u8 pic[]) {
    u16 i, j;
    u32 k = 0;
    LCD_Address_Set(x, y, x + length - 1, y + width - 1);
    for (i = 0; i < length; i++) {
        for (j = 0; j < width; j++) {
            LCD_WR_DATA8(pic[k * 2]);
            LCD_WR_DATA8(pic[k * 2 + 1]);
            k++;
        }
    }
}
