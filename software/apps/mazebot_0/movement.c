#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include <string.h> 

#include "app_timer.h"
#include "nrf_delay.h"
#include "nrfx_saadc.h"

#include "microbit_v2.h"
#include "addresses.h"

// include the cutebot drivers
#include "motor_driver.h"
#include "sensor_tracking.h"
#include "movement.h"
#include "nrf.h"
#include "nrf_802154.h"
#define FCS_LENGTH (2) // Length of the Frame Control Sequence

// Direction = 0 -> turn left
// Direction = 1 -> turn right
uint8_t msg_no = 0;
uint8_t id = 0; // TODO change the id
uint8_t reply_recvd = 10;
int command = 3; // 0 = left, 1 = straight, 2 = right, 3 = invalid
uint8_t src_pan_id[] = {0xcd, 0xab};

bool turn(int direction)
{
    char* dir = "";
    if (direction == 0) {
        dir = "left";
    }
    else if (direction == 1) {
        dir = "right";
    }
    printf("Attempting to turn %s\n", dir);
    if (direction == 0)
    {
        set_motor_speeds(-TURN_SPEED, TURN_SPEED);
    }
    else if (direction == 1)
    {
        set_motor_speeds(TURN_SPEED, -TURN_SPEED);
    }
    else
    {
        printf("!!! ILLEGAL TURN INSTRUCTION !!!\n");
        return false;
    }

    volatile ir_values sensors = get_ir_values();
    while (true)
    {
        sensors = get_ir_values();
        if (sensors.left_middle == 1 && sensors.right_middle == 1)
        {
            set_motor_speeds(0, 0);
            break;
        }
    }

    if (direction == 0)
    {
        set_motor_speeds(-TURN_SPEED, TURN_SPEED);
    }
    else if (direction == 1)
    {
        set_motor_speeds(TURN_SPEED, -TURN_SPEED);
    }
    else
    {
        printf("!!! ILLEGAL TURN INSTRUCTION !!!\n");
        return false;
    }

    while (true)
    {
        sensors = get_ir_values();
        if (sensors.left_middle == 0 && sensors.right_middle == 0)
        {
            set_motor_speeds(0, 0);
            break;
        }
    }
    
    return true;
}

void go_straight_from_intersection()
{
    volatile ir_values sensors = get_ir_values();
    while (sensors.left == 0 || sensors.right == 0) {
        sensors = get_ir_values();
        go_straight();
        if (sensors.left_middle == 1 && sensors.right_middle == 1) {
            break;
            return; 
        }
    }
}

void go_straight()
{
    volatile ir_values sensors = get_ir_values();
    if (sensors.left_middle == 0 && sensors.right_middle == 0)
    {
        set_motor_speeds(STRAIGHT_SPEED, STRAIGHT_SPEED);
    }
    else if (sensors.left_middle == 0)
    {
        set_motor_speeds(0, TURN_SPEED);
    }
    else if (sensors.right_middle == 0)
    {
        set_motor_speeds(TURN_SPEED, 0);
    }
    else
    {
        stop();
        printf("both middle sensors on white \n");
    }
}

// callback fn for successful rx
void nrf_802154_received_raw(uint8_t *p_data, int8_t power, uint8_t lqi)
{
    // Get back a 0 to go in that direction
    // 24 = turn left
    // 25 = straight turn
    // 26 = turn right

    reply_recvd = p_data[3];
    // logic
    if (p_data[24] == 0)
    {
        command = 0; 
    }
    else if (p_data[25] == 0)
    {
        command = 1; 
    }
    else if (p_data[26] == 0)
    {
        command = 2; 
    }
    else if (p_data[27] == 0)
    {
        command = 3;
    }

    nrf_802154_buffer_free_raw(p_data);
}

void send_packets(ir_values sensors)
{
    printf("Cutebot sending packets\n");

    // Addresses (source and destination)
    uint8_t src_extended_addr[8];
    memcpy(src_extended_addr, getAddress(id), 8);
    nrf_802154_extended_address_set(src_extended_addr);

    uint8_t dst_extended_addr[8];
    memcpy(dst_extended_addr, getAddress(3), 8);

    uint8_t pkt[127];
    pkt[0] = 29 + FCS_LENGTH;               /* Length for nrf_transmit (length of pkt + FCS) */
    pkt[1] = 0x01;                          /* Frame Control Field */
    pkt[2] = 0xcc;                          /* Frame Control Field */
    pkt[3] = msg_no;                        /* Sequence number */
    pkt[4] = 0xff;                          /* Destination PAN ID 0xffff */
    pkt[5] = 0xff;                          /* Destination PAN ID */
    memcpy(&pkt[6], dst_extended_addr, 8);  /* Destination extended address */
    memcpy(&pkt[14], src_pan_id, 2);        /* Source PAN ID */
    memcpy(&pkt[16], src_extended_addr, 8); /* Source extended address */
    pkt[24] = 0;                            // kept this for button pressed
    pkt[25] = id;
    pkt[26] = sensors.left;
    pkt[27] = sensors.left_middle & sensors.right_middle;
    pkt[28] = sensors.right;

    while (true)
    {
        if (nrf_802154_transmit_raw(pkt, true))
        {
            printf("Packet transmitted! My packet sequence number = %d\n", msg_no);
            while (!nrf_802154_receive()) {
                nrf_delay_ms(1);
            }
            nrf_delay_ms(2000);
            printf("Reply received number %u\n", reply_recvd);
            printf("Message number number %u\n", msg_no);
            if (reply_recvd == msg_no)
            {
                printf("Breaking out of transmission loop cause we received a command from control!\n");
                break;
            }
        }
    }
    // increment the message number
    msg_no += 1;
    reply_recvd = 0;
}

void intersection_handler()
{
    printf("Entered intersection handler\n");
    volatile ir_values sensors = get_ir_values();

    send_packets(sensors);

    printf("Command I received is %d\n", command);

    if (command == 0) {
        turn(0); 
    } else if (command == 1) {
        go_straight_from_intersection();
    } else if (command == 2) {
        turn(1); 
    } else if (command == 3) {
        turn(1);
        nrf_delay_ms(10); 
        turn(1);
    }


    // if (sensors.left == 0 && sensors.right == 0) {
    //     turn(0); // control center will say left or right
    // }
    // else if (sensors.left == 0) {
    //     turn(0); // turn left
    // }
    // else if (sensors.right == 0) {
    //     turn(1); // turn right
    // }
    // else {
    //     turn(1); // turn around
    // }
}

void detect_start()
{
    volatile ir_values sensors = get_ir_values();
    while (true)
    {
        sensors = get_ir_values();
        if (sensors.left_middle == 0 && sensors.right_middle == 0)
        {
            printf("Start Detected!\n");
            nrf_delay_ms(500);
            // Play start tune
            break;
        }
    }
}


void maze_complete()
{
    printf("Cutebot sending packets\n");

    // Addresses (source and destination)
    uint8_t src_extended_addr[8];
    memcpy(src_extended_addr, getAddress(id), 8);
    nrf_802154_extended_address_set(src_extended_addr);

    uint8_t dst_extended_addr[8];
    memcpy(dst_extended_addr, getAddress(3), 8);

    uint8_t pkt[127];
    pkt[0] = 29 + FCS_LENGTH;               /* Length for nrf_transmit (length of pkt + FCS) */
    pkt[1] = 0x01;                          /* Frame Control Field */
    pkt[2] = 0xcc;                          /* Frame Control Field */
    pkt[3] = msg_no;                        /* Sequence number */
    pkt[4] = 0xff;                          /* Destination PAN ID 0xffff */
    pkt[5] = 0xff;                          /* Destination PAN ID */
    memcpy(&pkt[6], dst_extended_addr, 8);  /* Destination extended address */
    memcpy(&pkt[14], src_pan_id, 2);        /* Source PAN ID */
    memcpy(&pkt[16], src_extended_addr, 8); /* Source extended address */
    pkt[24] = 1;                            // kept this for button pressed
    pkt[25] = id;
    pkt[26] = 1;
    pkt[27] = 1;
    pkt[28] = 1;

    while (true)
    {
        if (nrf_802154_transmit_raw(pkt, true))
        {
            printf("Stop Packet transmitted!\n");
            while (!nrf_802154_receive()) {
                nrf_delay_ms(1);
            }
            nrf_delay_ms(2000);
            printf("Stop Ack Received");
            if (reply_recvd == msg_no)
            {
                printf("Breaking out of transmission loop cause we received a command from control!\n");
                break;
            }
        }
    }

}
