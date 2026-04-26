#include <stdint.h>

#include "codecs/ax25/ax25.h"
#include "codecs/aprs/aprs_position.h"

#include "config.h"
#include "telemetry.h"
#include "log.h"
#include "radio_payload_aprs_position.h"
#include "radio_payload_fsk_hell.h"

// Hellschreiber 5x7 font

// ASCII table of offsets into column bit-mask table
short font_offsets[] = {
    /* 0   */ -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    /* 16  */ -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    /* 32  */ -1, 375, 363, 393, 399, 405, 411, 365, 417, 420, 389, 423, 361, 429, 359, 435,
    /* 48  */ 301, 307, 311, 317, 323, 329, 335, 341, 347, 353, 439, 441, 443, 449, 455, 369,
    /* 64  */ 377, 0, 6, 12, 18, 24, 30, 36, 42, 48, 52, 58, 64, 70, 76, 82,
    /* 80  */ 88, 94, 100, 106, 112, 118, 124, 130, 136, 142, 148, 461, 464, 468, 471, 383,
    /* 96  */ 475, 154, 160, 166, 172, 178, 184, 190, 196, 202, 204, 208, 214, 217, 223, 229,
    /* 112 */ 235, 241, 247, 253, 259, 265, 271, 277, 283, 289, 295, 478, 482, 484, -1, -1};

// column bit-masks, bottom to top from 7th bit, big-endian
uint8_t font_columns[] = {
    /* 0   */ 62, 5, 5, 5, 62, 0, 63, 37, 37, 37, 26, 0, 30, 33, 33, 33,
    /* 16  */ 33, 0, 63, 33, 33, 33, 30, 0, 63, 37, 37, 37, 33, 0, 63, 5,
    /* 32  */ 5, 5, 1, 0, 30, 33, 37, 37, 29, 0, 63, 4, 4, 4, 63, 0,
    /* 48  */ 33, 63, 33, 0, 32, 32, 33, 31, 1, 0, 63, 8, 4, 10, 49, 0,
    /* 64  */ 63, 32, 32, 32, 32, 0, 63, 2, 4, 2, 63, 0, 63, 2, 4, 8,
    /* 80  */ 63, 0, 30, 33, 33, 33, 30, 0, 63, 5, 5, 5, 2, 0, 30, 33,
    /* 96  */ 41, 17, 46, 0, 63, 5, 5, 5, 58, 0, 34, 37, 37, 37, 25, 0,
    /* 112 */ 1, 1, 63, 1, 1, 0, 31, 32, 32, 32, 31, 0, 7, 24, 32, 24,
    /* 128 */ 7, 0, 31, 32, 28, 32, 31, 0, 49, 10, 4, 10, 49, 0, 1, 2,
    /* 144 */ 60, 2, 1, 0, 49, 41, 37, 35, 33, 0, 16, 42, 42, 42, 60, 0,
    /* 160 */ 63, 34, 34, 34, 28, 0, 28, 34, 34, 34, 34, 0, 28, 34, 34, 34,
    /* 176 */ 63, 0, 28, 42, 42, 42, 12, 0, 4, 62, 5, 5, 1, 0, 12, 82,
    /* 192 */ 82, 82, 62, 0, 63, 2, 2, 2, 60, 0, 61, 0, 64, 64, 61, 0,
    /* 208 */ 63, 16, 8, 20, 34, 0, 31, 32, 0, 62, 2, 60, 2, 60, 0, 62,
    /* 224 */ 2, 2, 2, 60, 0, 28, 34, 34, 34, 28, 0, 126, 34, 34, 34, 28,
    /* 240 */ 0, 28, 34, 34, 34, 126, 0, 62, 4, 2, 2, 2, 0, 36, 42, 42,
    /* 256 */ 42, 16, 0, 2, 31, 34, 34, 32, 0, 30, 32, 32, 32, 62, 0, 6,
    /* 272 */ 24, 32, 24, 6, 0, 30, 32, 30, 32, 30, 0, 34, 20, 8, 20, 34,
    /* 288 */ 0, 14, 80, 80, 80, 62, 0, 34, 50, 42, 38, 34, 0, 30, 33, 33,
    /* 304 */ 33, 30, 0, 34, 63, 32, 0, 33, 49, 41, 37, 34, 0, 33, 33, 37,
    /* 320 */ 37, 26, 0, 7, 4, 4, 63, 4, 0, 39, 37, 37, 37, 25, 0, 30,
    /* 336 */ 37, 37, 37, 25, 0, 1, 1, 49, 13, 3, 0, 26, 37, 37, 37, 26,
    /* 352 */ 0, 34, 37, 37, 37, 30, 0, 32, 0, 96, 0, 3, 0, 3, 0, 3,
    /* 368 */ 0, 1, 1, 41, 5, 2, 0, 47, 0, 30, 33, 37, 43, 14, 0, 32,
    /* 384 */ 32, 32, 32, 32, 0, 5, 2, 5, 0, 18, 63, 18, 63, 18, 0, 36,
    /* 400 */ 42, 127, 42, 18, 0, 35, 19, 12, 50, 49, 0, 26, 37, 42, 16, 40,
    /* 416 */ 0, 30, 33, 0, 33, 30, 0, 8, 8, 62, 8, 8, 0, 8, 8, 8,
    /* 432 */ 8, 8, 0, 48, 12, 3, 0, 18, 0, 50, 0, 8, 20, 20, 34, 34,
    /* 448 */ 0, 20, 20, 20, 20, 20, 0, 34, 34, 20, 20, 8, 0, 63, 33, 0,
    /* 464 */ 3, 12, 48, 0, 33, 63, 0, 6, 1, 6, 0, 1, 2, 0, 4, 30,
    /* 480 */ 33, 0, 63, 0, 33, 30, 4, 0};

uint16_t radio_fsk_hell_105_position_encode(uint8_t *payload, uint16_t length, telemetry_data *telemetry_data, char *message)
{
        uint8_t aprs_packet[RADIO_PAYLOAD_MAX_LENGTH];

        char *final_message = " DE VK3FUR";
        ;
        size_t aprs_packet_size = aprs_generate_position(aprs_packet, sizeof(aprs_packet), telemetry_data,
                                                         APRS_SYMBOL_TABLE, APRS_SYMBOL, false, final_message);
        // int aprs_packet_size = 11;
        // char aprs_packet[] = "DE VK3FUR\0";

        log_debug("HELL packet: %s\n", aprs_packet);
        int out_index = 1;
        int nib = 0;

        for (int i = 0; i < aprs_packet_size * 8; i++)
        {
                payload[i] = 0;
        }

        for (int i = 0; i < aprs_packet_size; i++)
        {
                int font_offset;
                if (aprs_packet[i] != ' ')
                {
                        font_offset = font_offsets[aprs_packet[i]];
                        // check if missing - replace with ? if missing
                        if (font_offset == -1)
                        {
                                log_debug("HELL font for : %d\n", aprs_packet[i]);
                                font_offset = font_offsets[63];
                        }

                        while (font_columns[font_offset] != 0)
                        {
                                //        for (int r=0;r<2;r++){
                                for (int xb = 6; xb >= 0; xb--)
                                {
                                        // *payload = (font_columns[font_offset] >>xb)& 0x1;
                                        //  payload++;
                                        //  out_index += 1;
                                        if (out_index < RADIO_PAYLOAD_MAX_LENGTH)
                                        {
                                                // for (int r=0;r<2;r++){
                                                *payload = *payload | (((font_columns[font_offset] >> xb) & 0x1) << (7 - (nib % 8)));
                                                nib += 1;
                                                if (nib % 8 == 0)
                                                {
                                                        payload++;
                                                        out_index += 1;
                                                }
                                                // }
                                        }
                                }

                                //        }

                                font_offset += 1;
                        }
                        // gap
                        for (int r = 0; r < 5; r++)
                        {
                                for (int xb = 5; xb >= 0; xb--)
                                {
                                        if (out_index < RADIO_PAYLOAD_MAX_LENGTH)
                                        {
                                                // for (int r=0;r<2;r++){
                                                *payload = *payload | (((0) & 0x1) << (7 - (nib % 8)));
                                                nib += 1;
                                                if (nib % 8 == 0)
                                                {
                                                        payload++;
                                                        out_index += 1;
                                                }
                                                // }
                                        }
                                }
                        }
                }
                else
                {
                        // gap
                        for (int r = 0; r < 10; r++)
                        {
                                for (int xb = 5; xb >= 0; xb--)
                                {
                                        if (out_index < RADIO_PAYLOAD_MAX_LENGTH)
                                        {
                                                // for (int r=0;r<2;r++){
                                                *payload = *payload | (((0) & 0x1) << (7 - (nib % 8)));
                                                nib += 1;
                                                if (nib % 8 == 0)
                                                {
                                                        payload++;
                                                        out_index += 1;
                                                }
                                                // }
                                        }
                                }
                        }
                }
        }

        return out_index;
}

payload_encoder radio_fsk_hell_105_position_payload_encoder = {
    .encode = radio_fsk_hell_105_position_encode,
};
