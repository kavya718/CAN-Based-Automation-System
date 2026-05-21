/*
 * File:   ECU3 (DISPLAY MODULE)
 * Author: kavya p
 *
 * 
 */

#include <string.h>
#include <xc.h>
#include "clcd.h"
#include "can.h"
#include "msg_id.h"
#include "main.h"

/* Function Prototypes */
void process_speed(char *data);
void process_rpm(char *data);
void process_gear(char *data);
void process_indicator(char *data, uint8_t len);

void main(void) 
{
    char data[5];
    unsigned int recv_msg_id = 0x00;
    uint8_t len = 0;

    /* Initialization */
    TRISB = 0x00;
    PORTB = 0x00;
    init_clcd();
    init_can();

    while (1)
    {
        clcd_print("SPD  RPM  G  IND", LINE1(0));

        /* Receive CAN data */
        can_receive(&recv_msg_id, data, &len);

        if (len > 0)
        {
            data[len] = '\0';
        }

        /* Process based on message ID */
        switch (recv_msg_id)
        {
            case SPEED_MSG_ID:
                process_speed(data);
                break;

            case RPM_MSG_ID:
                process_rpm(data);
                break;

            case GEAR_MSG_ID:
                process_gear(data);
                break;

            case INDICATOR_MSG_ID:
                process_indicator(data, len);
                break;

            default:
                break;
        }
    }
}

/* Handle Speed Display */
void process_speed(char *data)
{
    clcd_print(data, LINE2(0));

    if (strlen(data) < 2)
        clcd_print("  ", LINE2(1));

    if (strlen(data) < 3)
        clcd_print(" ", LINE2(2));
}

/* Handle RPM Display */
void process_rpm(char *data)
{
    clcd_print(data, LINE2(5));

    if (strlen(data) < 2)
        clcd_print("   ", LINE2(6));

    if (strlen(data) < 3)
        clcd_print("  ", LINE2(7));

    if (strlen(data) < 4)
        clcd_print(" ", LINE2(8));
}

/* Handle Gear Display */
void process_gear(char *data)
{
    clcd_print(data, LINE2(10));
}

/* Handle Indicator Logic */
void process_indicator(char *data, uint8_t len)
{
    if (len != 1)
        return;

    static unsigned char toggle = 0;
    uint8_t key = data[0];

    toggle = !toggle;

    switch (key)
    {
        case '1':   // Left Indicator
            clcd_print("<- ", LINE2(13));
            if (toggle)
                LEFT_IND_ON();
            else
                LEFT_IND_OFF();
            RIGHT_IND_OFF();
            break;

        case '2':   // Right Indicator
            clcd_print("-> ", LINE2(13));
            if (toggle)
                RIGHT_IND_ON();
            else
                RIGHT_IND_OFF();
            LEFT_IND_OFF();
            break;

        case '3':   // Both Indicators
            clcd_print("<->", LINE2(13));
            if (toggle)
            {
                LEFT_IND_ON();
                RIGHT_IND_ON();
            }
            else
            {
                LEFT_IND_OFF();
                RIGHT_IND_OFF();
            }
            break;

        case '4':   // OFF
        default:
            LEFT_IND_OFF();
            RIGHT_IND_OFF();
            clcd_print("OFF", LINE2(13));
            break;
    }
}