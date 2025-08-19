/**
 * @file key.c
 * @brief 按键驱动
 * @author wenc
 * @date 2025-03-16
 * @version v1.0.0
 * @attention
 * - Hardware dependence: STM32 series MCUs
 * - Modification log:
 *      2025-03-16: v1.0.0: 按键驱动
 */

#include "key.h"
#include "led.h"

#if (DIR_KEY_IO_NUM > 0)

/* key structure init */
KeyInfo_T tKeyInfo = {0};
/* key queue */
KeyQueue_T tKey_queue;

/* key io init */
static const KeyIO_T tKeyIO[DIR_KEY_IO_NUM] = {
    {KEY1_GPIO_Port, KEY1_Pin, GPIO_PIN_RESET},
    {KEY2_GPIO_Port, KEY2_Pin, GPIO_PIN_RESET},
    {KEY3_GPIO_Port, KEY3_Pin, GPIO_PIN_RESET},
    {KEY4_GPIO_Port, KEY4_Pin, GPIO_PIN_RESET},
    /* Add key IO here */
};

static volatile uint8_t low_debounce_timer = 0;
static void user_key_queue_put(uint8_t key);

/**
 * @brief key scan
 * @note Scan every 1ms
 * @warning Accurate 1ms scanning
 */
void user_key_read_scan_1ms(void) {
    uint32_t read_key_value = 0;
    for (uint8_t i = 0; i < DIR_KEY_IO_NUM; i++) {
        if (HAL_GPIO_ReadPin(tKeyIO[i].GPIOx, tKeyIO[i].GPIO_Pin) == tKeyIO[i].PinState) {
            read_key_value |= (1 << i);
        }
    }
    if (read_key_value != tKeyInfo.key_flag) {
        if (read_key_value == tKeyInfo.key_temp) {
            if (low_debounce_timer == 0) {
                tKeyInfo.key_flag = tKeyInfo.key_temp;
                tKeyInfo.key_effect_temp = tKeyInfo.key_temp;
            }
        } else {
            tKeyInfo.key_temp = read_key_value;
            low_debounce_timer = KEY_DEBOUNCE_TIME;
        }
    } else {
        tKeyInfo.key_temp = read_key_value;
    }
    if (low_debounce_timer > 0) {
        low_debounce_timer--;
    }
    /* key-value processing */
    for (uint8_t i = 0; i < DIR_KEY_IO_NUM; i++) {
        if ((tKeyInfo.key_effect_temp & (1 << i)) != (tKeyInfo.key_effect_flag & (1 << i))) {
            tKeyInfo.key_effect_flag &= ~(1 << i);
            tKeyInfo.key_effect_flag |= (tKeyInfo.key_effect_temp & (1 << i));
            if ((tKeyInfo.key_effect_flag & (1 << i)) == 0) {
                if ((tKeyInfo.key_timer[i] > KEY_SHORT_TIME) && (tKeyInfo.key_timer[i] < KEY_LONG_TIME)) {
                    /* KEY_SHORT_UP */
                    uint8_t key = i + DIR_KEY_IO_NUM;

                    // osStatus_t status = osMessageQueuePut(keyQueueHandle, &key, 0, pdMS_TO_TICKS(100));
                    // if (status != osOK) {
                    //     print_log("keyQueueHandle put failed\r\n");
                    // }

                    user_key_queue_put(key); // key put queue

                } else if (tKeyInfo.key_timer[i] >= KEY_LONG_TIME) {
                    /* KEY_LONG_UP */
                    uint8_t key = i + 3 * DIR_KEY_IO_NUM;

                    // osStatus_t status = osMessageQueuePut(keyQueueHandle, &key, 0, pdMS_TO_TICKS(100));
                    // if (status != osOK) {
                    //     print_log("keyQueueHandle put failed\r\n");
                    // }

                    user_key_queue_put(key); // key put queue
                }
            }
            tKeyInfo.key_timer[i] = 0;
        } else {
            if ((tKeyInfo.key_effect_flag & (1 << i)) != 0) {
                tKeyInfo.key_timer[i]++;
                if (tKeyInfo.key_timer[i] == KEY_SHORT_TIME) {
                    /* KEY_SHORT */
                    uint8_t key = i;

                    // osStatus_t status = osMessageQueuePut(keyQueueHandle, &key, 0, pdMS_TO_TICKS(100));
                    // if (status != osOK) {
                    //     print_log("keyQueueHandle put failed\r\n");
                    // }

                    user_key_queue_put(key); // key put queue

                } else if (tKeyInfo.key_timer[i] == KEY_LONG_TIME) {
                    /* KEY_LONG */
                    uint8_t key = i + 2 * DIR_KEY_IO_NUM;

                    // osStatus_t status = osMessageQueuePut(keyQueueHandle, &key, 0, pdMS_TO_TICKS(100));
                    // if (status != osOK) {
                    //     print_log("keyQueueHandle put failed\r\n");
                    // }

                    user_key_queue_put(key); // key put queue
                }
            }
        }
    }
}

/**
 * @brief  key queue put
 * @param  key: key number
 * @retval None
 */
void user_key_queue_put(uint8_t key)
{
    tKey_queue.key_queue[tKey_queue.key_queue_head] = key;
    tKey_queue.key_queue_head = (tKey_queue.key_queue_head + 1) % DIR_KEY_QUEUE_SIZE;
}

/**
 * @brief  Get key from queue
 * @param  key: key
 * @retval 0: no key, 1: get key
 */
uint8_t user_key_queue_get(uint8_t *key)
{
    if (tKey_queue.key_queue_head != tKey_queue.key_queue_tail)
    {
        *key = tKey_queue.key_queue[tKey_queue.key_queue_tail];
        tKey_queue.key_queue_tail = (tKey_queue.key_queue_tail + 1) % DIR_KEY_QUEUE_SIZE;
        return 1;
    }
    return 0;
}

/**
 * @brief  Clear key queue
 * @param  None
 * @retval None
 */
void user_key_queue_clear(void)
{
    if (tKey_queue.key_queue_head != tKey_queue.key_queue_tail)
    {
        tKey_queue.key_queue_head = tKey_queue.key_queue_tail;
    }
}

#endif
