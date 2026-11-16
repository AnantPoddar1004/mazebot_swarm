// Cutebot trial app
//
// Read from multiple IR sensors and control motors

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include <string.h> // <-- Needed for memcpy

#include "app_timer.h"
#include "nrf_delay.h"
#include "nrfx_saadc.h"
#include "addresses.h"
#include "nrf.h"
#include "nrf_802154.h"

#include "microbit_v2.h"

#define FCS_LENGTH (2) // Length of the Frame Control Sequence

uint8_t src_pan_id[] = {0xcd, 0xab};
int commands[3][100];
uint8_t heading[3] = {0, 0, 0}; // directions - 0,1,2,3
uint8_t counter[3] = {0, 0, 0}; // stack index
uint8_t stack_0[100] = {0}; // directions - 0,1,2,3
uint8_t stack_1[100] = {0};
uint8_t stack_2[100];
bool completed = false;
uint8_t faster = 2;

void send_packets(uint8_t cutebot_id, uint8_t *directions, uint8_t seq_num)
{
    printf("Sending reply!\n");
    // Addresses (source and destination)
    uint8_t src_extended_addr[8];
    memcpy(src_extended_addr, getAddress(3), 8); // 3 means control center
    nrf_802154_extended_address_set(src_extended_addr);

    uint8_t dst_extended_addr[8];
    memcpy(dst_extended_addr, getAddress(cutebot_id), 8);
    printf("seq number to be sent: %u\n", seq_num);
    printf("directions to be sent: %u %u %u %u\n", directions[0], directions[1], directions[2], directions[3]);
    uint8_t pkt[127];
    pkt[0] = 28 + FCS_LENGTH;               /* Length for nrf_transmit (length of pkt + FCS) */
    pkt[1] = 0x01;                          /* Frame Control Field */
    pkt[2] = 0xcc;                          /* Frame Control Field */
    pkt[3] = seq_num;                       /* Sequence number */
    pkt[4] = 0xff;                          /* Destination PAN ID 0xffff */
    pkt[5] = 0xff;                          /* Destination PAN ID */
    memcpy(&pkt[6], dst_extended_addr, 8);  /* Destination extended address */
    memcpy(&pkt[14], src_pan_id, 2);        /* Source PAN ID */
    memcpy(&pkt[16], src_extended_addr, 8); /* Source extended address */
    // whichever packet below is 1 is the direction for cutebot to go
    if (cutebot_id != 2)
    {
        pkt[24] = directions[0]; // turn left
        pkt[25] = directions[1]; // go straight
        pkt[26] = directions[2]; // turn right
        pkt[27] = directions[3]; // two rights to u-turn
    }
    else
    {
        if (faster == 0)
        {
            pkt[24] = stack_0[0]; // turn left
            pkt[25] = stack_0[1]; // go straight
            pkt[26] = stack_0[2]; // turn right
            pkt[27] = stack_0[3]; // two rights to u-turn
        }
        else
        {
            pkt[24] = stack_1[0]; // turn left
            pkt[25] = stack_1[1]; // go straight
            pkt[26] = stack_1[2]; // turn right
            pkt[27] = stack_1[3]; // two rights to u-turn
        }
    }

    while (true)
    {
        if (nrf_802154_transmit_raw(pkt, true))
        {
            break;
        }
    }

    printf("packet sent to cutebot successfully\n\n");
}

void solve_maze(uint8_t left, uint8_t front, uint8_t right, uint8_t res[4], uint8_t id)
{
    // Your maze solving logic here
    uint8_t direction = 0;

    if (id == 0) {
        if (left == 0)
        {
            res[0] = 0;
            direction = 0;
        }
        else if (front == 0)
        {
            res[1] = 0;
            direction = 1;
        }
        else if (right == 0)
        {
            res[2] = 0;
            direction = 2;
        }
        else
        {
            direction = 3;
            if (right == 0)
            {
                res[3] = 0;
            }
            else
            {
                res[2] = 0;
            }
        }

    }
    else if (id == 1) {
        if (right == 0)
        {
            res[2] = 0;
            direction = 2;
        }
        else if (front == 0)
        {
            res[1] = 0;
            direction = 1;
        }
        else if (left == 0)
        {
            res[0] = 0;
            direction = 0;
        }
        else
        {
            direction = 3;
            if (right == 0)
            {
                res[3] = 0;
            }
            else
            {
                res[2] = 0;
            }
        }

    }

}

// callback fn for successful rx
void nrf_802154_received_raw(uint8_t *p_data, int8_t power, uint8_t lqi)
{

    // check for valid cutebot id
    uint8_t id = p_data[25];
    printf("Received a packet from cutebot id = %u!\n", id);

    if (id != 0 && id != 1 && id != 2)
    {
        printf("Got some wrong id. Exiting callback function!\n");
        return;
    }

    // check for correct sequence number
    uint8_t seq_num = p_data[3];
    printf("Sequence Number Received = %u\n", seq_num);

    if (p_data[24] == 1)
    {
        printf("Stop sequence Received = %u\n", seq_num);
        completed = true;
        uint8_t res[4] = {1, 1, 1, 1};
        faster = id;
        send_packets(id, res, seq_num);
        return;
    }

    if (commands[id][seq_num] == -1)
    {
        // get sensor data - 0 for path available
        uint8_t left = p_data[26];
        uint8_t front = p_data[27];
        uint8_t right = p_data[28];

        printf("Data received from cutebot! Left = %u, Center = %u, Right = %u\n", left, front, right);

        // solve the maze
        uint8_t res[4] = {1, 1, 1, 1};
        solve_maze(left, front, right, res, id);

        if (res[0] == 0)
            commands[id][seq_num] = 0;
        else if (res[1] == 0)
            commands[id][seq_num] = 1;
        else if (res[2] == 0)
            commands[id][seq_num] = 2;
        else if (res[3] == 0)
            commands[id][seq_num] = 3;

        // send packets to cutebot
        send_packets(id, res, seq_num);
    }
    else
    {
        printf("Responding with cached command %d\n", commands[id][seq_num]);
        uint8_t res[4] = {1, 1, 1, 1};
        // The command is 0,1,2 which tells it left, right, straight. So set that index of res to 0.
        res[commands[id][seq_num]] = 0;
        send_packets(id, res, seq_num);
    }

    nrf_802154_buffer_free_raw(p_data);
}

int main(void)
{
    printf("Board started!\n");

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 100; j++)
        {
            commands[i][j] = -1;
        }
    }
    nrf_802154_init();
    nrf_802154_channel_set(12);
    nrf_802154_auto_ack_set(false);
    nrf_802154_promiscuous_set(false);

    nrf_802154_pan_id_set(src_pan_id);

    printf("Radio configured!\n");

    uint8_t extended_addr[8];
    memcpy(extended_addr, getAddress(3), 8); // control center
    nrf_802154_extended_address_set(extended_addr);

    printf("Radio initialized\n");

    while (true)
    {
        if (nrf_802154_receive())
        {
            printf("Entered receive mode\n");
            break;
        }
    }

    while (1)
    {
        // Main loop logic
    }
}