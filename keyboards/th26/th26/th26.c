/* Copyright 2023 Finalkey
 * Copyright 2026 EPOMAKER (@Epomaker)
 * Copyright 2023 LiWenLiu <https://github.com/LiuLiuQMK>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include "../../lib/rdr_lib/rdr_common.h"

led_config_t g_led_config = { {
	{ NO_LED   , 1        , 2        , 3        , 4        , 5        , 0       },
    { 6        , 7        , 8        , 9        , 10       , NO_LED   , NO_LED  },
	{ 11       , 12       , 13       , 14       , 15       , NO_LED   , NO_LED  },
	{ 16       , 17       , 18       , 19       , NO_LED   , NO_LED   , NO_LED  },
	{ 20       , 21       , 22       , 23       , NO_LED   , NO_LED   , NO_LED  },
	{ 24       , 25       , 26       , 27       , NO_LED   , NO_LED   , NO_LED  }
},{
    { 72,  10},  { 92, 10},  { 112, 10},  { 132, 10}, { 142, 10}, { 152, 10},
    { 72,  20},  { 92, 20},  { 112, 20},  { 132, 20}, { 152, 20},
    { 72,  30},  { 92, 30},  { 112, 30},  { 132, 30}, { 152, 30},
    { 72,  40},  { 92, 40},  { 112, 40},  { 132, 40},
    { 72,  50},  { 92, 50},  { 112, 50},  { 132, 50},
    { 72,  60},  { 102,60},               { 132, 60}, { 152, 60}
}, {
    1,  1,  1,  1,  1,  1,
    1,  1,  1,  1,  1,
    1,  1,  1,  1,  1,
    1,  1,  1,  1,
    1,  1,  1,  1,
    1,      1,  1,  1,
} };

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    User_Led_Show();
    return false;
}

void notify_usb_device_state_change_user(enum usb_device_state usb_device_state)  {
    if (Keyboard_Info.Key_Mode == QMK_USB_MODE) {
        if(usb_device_state == USB_DEVICE_STATE_CONFIGURED) {
            Usb_If_Ok = true;//usb枚举完成
            Usb_If_Ok_Led = true;
            Usb_If_Ok_Delay = 0;
        } else {
            Usb_If_Ok = false;
		    Usb_If_Ok_Led = false;
        }
    } else {
        Usb_If_Ok = false;
	    Usb_If_Ok_Led = false;
    }
}

/**********************系统函数***************************/
/*  键盘扫描按键延时 */
void matrix_io_delay(void) {
}

void matrix_output_select_delay(void) {
}

void matrix_output_unselect_delay(uint8_t line, bool key_pressed) {
}

void housekeeping_task_user(void) {
	if (Systick_10ms_OK) {                  //10ms
        Systick_10ms_OK = false;

        if (Mode_Synchronization_Signal) {  //模式同步
            Mode_Synchronization_Signal = false;
            Mode_Synchronization();
        }

        if (Ble_Name_Spi_Send) {            //蓝牙名称同步
            Ble_Name_Synchronization();
        }

        if (User_Sleep_Time_Send) {         //一级休眠时间同步
            Sleep_Time_Synchronization();
        }

        if (User_DSleep_Time_Send) {        //二级休眠时间同步
            DSleep_Time_Synchronization();
        }
	}
    if(Key_Sys_Mode_Flag){
        Key_Sys_Mode_Flag = false;
        User_Keyboard_Reset();
    }

    if(Init_Spi_Power_Flag){
        Init_Spi_Power_Flag = false;
        Key_Switch_Mode_Scan(); //波动开关轮询
    }

    es_chibios_user_idle_loop_hook();
}
/*********************************************************/

void board_init(void) {
    User_Keyboard_Init();
}

void keyboard_post_init_user(void) {
    User_Keyboard_Post_Init();
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {   /*键盘只要有按键按下就会调用此函数*/
    Usb_Change_Mode_Delay = 0;                                      /*只要有按键就不会进入休眠*/
    Usb_Change_Mode_Wakeup = false;

    return Key_Value_Dispose(keycode, record);
}
