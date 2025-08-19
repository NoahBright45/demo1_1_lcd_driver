#ifndef __KEY_H_
#define __KEY_H_

#include "main.h"
#include "usart.h"

#define DIR_KEY_IO_NUM      4 // key number
#define DIR_KEY_QUEUE_SIZE  10 // queue size

#if (DIR_KEY_IO_NUM > 0)

/* Set scan time in 1ms */
#define KEY_DEBOUNCE_TIME   30 // debounce time
#define KEY_SHORT_TIME      20 // short press
#define KEY_LONG_TIME       500 // long press

typedef struct tagKeyInfo_T
{
    uint32_t key_temp; // key value
    uint32_t key_flag; // key flag
    uint32_t key_effect_temp; // key effect value
    uint32_t key_effect_flag; // key effect flag
    uint32_t key_timer[DIR_KEY_IO_NUM]; // key timer
} KeyInfo_T;

typedef struct tagKeyQueue_T
{
    uint32_t key_queue[DIR_KEY_QUEUE_SIZE]; // key queue
    uint8_t key_queue_head;
    uint8_t key_queue_tail;
} KeyQueue_T;

extern KeyInfo_T tKeyInfo;

typedef struct tagKeyIO_T
{
    GPIO_TypeDef *GPIOx; // key IO port
    uint16_t GPIO_Pin; // key pin
    GPIO_PinState PinState; // Key active status
} KeyIO_T;

enum KEY_NUM_E {
    KEY1_SHORT = 0,
    KEY2_SHORT,
    KEY3_SHORT,
    KEY4_SHORT,
    /* Add according to the number of keys */
    /*...*/
    KEY1_SHORT_UP = DIR_KEY_IO_NUM,
    KEY2_SHORT_UP,
    KEY3_SHORT_UP,
    KEY4_SHORT_UP,
    /* Add according to the number of keys */
    /*...*/
    KEY1_LONG = 2*DIR_KEY_IO_NUM,
    KEY2_LONG,
    KEY3_LONG,
    KEY4_LONG,
    /* Add according to the number of keys */
    /*...*/
    KEY1_LONG_UP = 3*DIR_KEY_IO_NUM,
    KEY2_LONG_UP,
    KEY3_LONG_UP,
    KEY4_LONG_UP,
    /* Add according to the number of keys */
    /*...*/
};

void user_key_read_scan_1ms(void);
uint8_t user_key_queue_get(uint8_t *key);
void user_key_queue_clear(void);

#endif

#endif
