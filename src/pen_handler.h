#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>     /* uint32_t, int32_t, ... */

/* One event as stored in the .bin recordings: the 32-bit ARM layout of
 * struct input_event (16 bytes). Fixed-size types so the files read the
 * same on the tablet and on a 64-bit PC, where struct input_event is 24 bytes. */
typedef struct {
    uint32_t sec;
    uint32_t usec;
    uint16_t type;
    uint16_t code;
    int32_t  value;
} rm2_event;

typedef struct {
    int x;
    int y;
    int tracking_id;
    double time;
} Touch;

/* Read input events and use the validate_double_touch */
int read_input(const char *bin_file);

/* Validate double touch events */
bool validate_double_touch(Touch *pos1, Touch *pos2);
bool close_distance(Touch *pos1, Touch *pos2);
#define  MAX_DELTA 50

