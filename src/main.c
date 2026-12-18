#include "main.h"
#include "milis.h"
#include <stdbool.h>
#include <stm8s.h>
// #include "delay.h"
// #include "uart1.h"
// #include <stdio.h>


void init(void)
{
    CLK_HSIPrescalerConfig(CLK_PRESCALER_HSIDIV1); // taktovani MCU na 16MHz
    init_milis();
    // init_uart1();

    GPIOINIT(L1, GPIO_MODE_OUT_PP_LOW_SLOW);
    GPIOINIT(L2, GPIO_MODE_OUT_PP_LOW_SLOW);
    GPIOINIT(L3, GPIO_MODE_OUT_PP_LOW_SLOW);
    GPIOINIT(BTN_SW, GPIO_MODE_IN_PU_NO_IT);
    GPIOINIT(BTN_PLUS, GPIO_MODE_IN_PU_NO_IT);
    GPIOINIT(BTN_MINUS, GPIO_MODE_IN_PU_NO_IT);
}


int main(void)
{

    uint32_t time1 = 0;
    uint32_t time2 = 0;
    uint32_t time3 = 0;
    uint16_t l1_period = 400;
    uint16_t l2_period = 500;
    uint16_t l3_period = 600;
    uint16_t time_switches = 0;
    bool btn_sw_status = false;
    bool btn_plus_status = false;
    bool btn_minus_status = false;
    uint16_t *led_pointer = &l1_period;

    init();

    while (1) {
        if (milis() - time1 > l1_period) {
            time1 = milis();
            REVERSE(L1);
            // printf("%ld\n", time);
        }
        if (milis() - time2 > l2_period) {
            time2 = milis();
            REVERSE(L2);
            // printf("%ld\n", time);
        }
        if (milis() - time3 > l3_period) {
            time3 = milis();
            REVERSE(L3);
            // printf("%ld\n", time);
        }
        if (milis() - time_switches > 30) {
            time_switches = milis();

            if (btn_sw_status && !PUSH(BTN_SW)) {
                if (led_pointer == &l1_period)
                    led_pointer = &l2_period;
                else if (led_pointer == &l2_period)
                    led_pointer = &l3_period;
                else if (led_pointer == &l3_period)
                    led_pointer = &l1_period;
            }
            btn_sw_status = PUSH(BTN_SW);
            if (btn_plus_status && !PUSH(BTN_PLUS)) {
                // zrychlím
                if (*led_pointer >= 150)
                    *led_pointer -= 100;
            }
            btn_plus_status = PUSH(BTN_PLUS);
            if (btn_minus_status && !PUSH(BTN_MINUS)) {
                // zpomalím
                if (*led_pointer <= 2000)
                    *led_pointer += 100;
            }
            btn_minus_status = PUSH(BTN_MINUS);
        }
    }
}

/*-------------------------------  Assert -----------------------------------*/
#include "__assert__.h"
