/*
 * File:   message_handler.c
 * Author: jvcjy
 *
 * Created on 3 April, 2026, 2:04 PM
 */


#include <xc.h>
#include <string.h>
#include "message_handler.h"
#include "msg_id.h"
#include "can.h"
#include "clcd.h"
#define _XTAL_FREQ 20000000


volatile unsigned char led_state = LED_OFF;
volatile unsigned char status = e_ind_off;


void handle_speed_data(uint8_t *data, uint8_t len)
{
    char speed[6];   
    uint8_t i;

    if(len > 5) 
    {
        len = 5; 
    }

    for(i = 0; i < len; i++)
    {
        speed[i] = data[i];
    }
    speed[len] = '\0';
    
    // Display speed on LCD
    clcd_print("SPD ", LINE1(0));
       
    clcd_print(speed, LINE2(0));
}


void handle_gear_data(uint8_t *data, uint8_t len) 
{
    char gear = data[0];
    
    // Display Gear on LCD
    clcd_print("GR ", LINE1(4));

    if(gear == '0')
    {
        clcd_print("N  ", LINE2(4));   // Neutral
    }
    else if(gear == '6')
    {
        clcd_print("R  ", LINE2(4));   // Reverse
    }
    else 
    {
        char g[2];                    // gears from 1 to 5
        g[0] = gear;
        g[1] = '\0';
        
        clcd_print(g , LINE2(4));
    }
}


void handle_rpm_data(uint8_t *data, uint8_t len) 
{
    char rpm[7];   

    if(len > 6)
    {
        len = 6;  
    }
   // Copy RPM data
    memcpy(rpm, data, len);
    rpm[len] = '\0';
    
    // Display RPM on LCD
    clcd_print("RPM  ", LINE1(7));
    clcd_print(rpm , LINE2(7));
    __delay_ms(100);
}


void handle_indicator_data(uint8_t *data, uint8_t len) 
{
    // Display Indicator on LCD
    clcd_print("IND ", LINE1(13));
    status = data[0];

    switch(status)
    {
        case e_ind_left:                    // Left indicator ON
            clcd_print("L ", LINE2(13));
            LEFT_IND_ON();
            RIGHT_IND_OFF();
            break;

        case e_ind_right:                  // Right indicator ON
            clcd_print("R ", LINE2(13));
            RIGHT_IND_ON();
            LEFT_IND_OFF();
            break;

        case e_ind_hazard:                 // Hazard ON -> both indicators
            clcd_print("H ", LINE2(13));
            LEFT_IND_ON();
            RIGHT_IND_ON();
            break;

        case e_ind_off:                   // Indicators OFF
            clcd_print("OF ", LINE2(13));
            LEFT_IND_OFF();
            RIGHT_IND_OFF();
            break;
    }
}


void process_canbus_data() 
{   
    uint16_t msg_id;
    uint8_t data[8];
    uint8_t len = 0;
    //Receive data based on message id 
    can_receive(&msg_id, data, &len);
   
    if(len > 0)
    {
        switch(msg_id)
        {
            //Speed
            case SPEED_MSG_ID:
                if(len >= 1)
                {
                    handle_speed_data(data, len);
                }
                break;
            //Gear
            case GEAR_MSG_ID:
                if(len >= 1)
                {
                    handle_gear_data(data, len);
                }
                break;
            //RPM
            case RPM_MSG_ID:
                if(len >= 1)
                {
                    handle_rpm_data(data, len);
                }
                break;
            //Indicator
            case INDICATOR_MSG_ID:
                if(len >= 1)
                {
                    handle_indicator_data(data, len);
                }
                break;

            default:
                break;
        }
    }
}