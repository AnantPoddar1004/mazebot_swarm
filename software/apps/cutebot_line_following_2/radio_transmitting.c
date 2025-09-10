// // Radio 15.4 send app
// //
// // Sends wireless packets via the 802.15.4 radio

// #include <stdbool.h>
// #include <stdint.h>
// #include <stdio.h>
// #include <string.h>

// #include "nrf.h"
// #include "nrf_delay.h"
// #include "nrf_gpio.h"

// // Pin configurations
// #include "microbit_v2.h"

// #include "nrf_802154.h"
// #include "sensor_tracking.h"

// #define PSDU_MAX_SIZE (127) // Max length of a packet
// #define FCS_LENGTH (2) // Length of the Frame Control Sequence

// uint8_t pkt[PSDU_MAX_SIZE];
// uint8_t src_pan_id[2]
// uint8_t src_extended_addr[8];
// uint8_t dst_extended_addr[8];


// // callback fn when tx starts
// void nrf_802154_tx_started(const uint8_t* p_frame) {
// 	printf("tx started\n");
// }

// // callback fn when tx fails
// void nrf_802154_transmit_failed(const uint8_t* p_frame, nrf_802154_tx_error_t error) {
// 	printf("tx failed error %u!\n", error);
// }

// // callback fn for successful tx
// void nrf_802154_transmitted_raw(const uint8_t* p_frame, uint8_t* p_ack, int8_t power, uint8_t lqi) {
// 	printf("frame was transmitted!\n");
// }

// // callback fn for successful rx
// uint8_t* nrf_802154_received_raw(uint8_t* p_data, int8_t power, uint8_t lqi) {
// nrf_gpio_pin_toggle(20);
//   printf("Packet: [ ");
//   for (int i=0; i<p_data[0]-2; i++) {
//     printf("%02X ", p_data[i]);
//   }
//   printf("]\n");
//   nrf_802154_buffer_free_raw(p_data);
//   return p_data; 
// }

// void radio_transmit_init() {
//     // Configure 154 radio
//     printf("About to init\n");

//     // for sending part 
//     nrf_802154_init();
//     printf("Done with init\n");
//     nrf_802154_channel_set(11);
//     src_pan_id[0] = 0xcd;
//     src_pan_id[1] = 0xab;
//     nrf_802154_pan_id_set(src_pan_id);

//     // for receiving part
//     nrf_802154_auto_ack_set(false);
//     nrf_802154_promiscuous_set(true);

//     printf("Radio configured!\n");

//     // Addresses (source and destination)
//     src_extended_addr[0] = 0xdc; 
//     src_extended_addr[1] = 0xa9; 
//     src_extended_addr[2] = 0x35; 
//     src_extended_addr[3] = 0x7b; 
//     src_extended_addr[4] = 0x73; 
//     src_extended_addr[5] = 0x36; 
//     src_extended_addr[6] = 0xce; 
//     src_extended_addr[7] = 0xf4; 
//     nrf_802154_extended_address_set(src_extended_addr);
    
//     dst_extended_addr[0] = 0x50; 
//     dst_extended_addr[1] = 0xbe; 
//     dst_extended_addr[2] = 0xca; 
//     dst_extended_addr[3] = 0xc3; 
//     dst_extended_addr[4] = 0x3c; 
//     dst_extended_addr[5] = 0x36; 
//     dst_extended_addr[6] = 0xce; 
//     dst_extended_addr[7] = 0xf4; 


//     // TX Packet
//     pkt[0] = 26 + FCS_LENGTH; /* Length for nrf_transmit (length of pkt + FCS) */
//     pkt[1] = 0x01; /* Frame Control Field */
//     pkt[2] = 0xcc; /* Frame Control Field */
//     pkt[3] = 0x00; /* Sequence number */
//     pkt[4] = 0xff; /* Destination PAN ID 0xffff */
//     pkt[5] = 0xff; /* Destination PAN ID */
//     memcpy(&pkt[6], dst_extended_addr, 8); /* Destination extended address */
//     memcpy(&pkt[14], src_pan_id, 2); /* Source PAN ID */
//     memcpy(&pkt[16], src_extended_addr, 8);/* Source extended address */ 
//     // payload bytes have to be set based on data which we want to send 
//     pkt[24] = 0x0; /* Payload */
//     pkt[25] = 0x0; /* */
//     pkt[26] = 0x0; /* */
// }

// void send_sensor_data(ir_values data) {
//     pkt[24] = data.left; // left sensor 
//     pkt[25] = data.left_middle && data.right_middle; // middle sensor 
//     pkt[26] = data.right; // right sensor 
//     // Send packet
//     if (!nrf_802154_transmit_raw(pkt, true)) {
//       send_sensor_data(data); 
//     } else {
//       printf("Sent a radio packet!\n");
//     }
// }

// uint8_t recv_sensor_data() {
//     uint8_t* received_data = nrf_802154_receive();
//     if (received_data) {
//         printf("Entered receive mode\n");
//     } else {
//         printf("Could not enter receive mode\n");
//     }
//     return received_data[24];
// }
