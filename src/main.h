#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>     /* uint32_t, int32_t, ... */
#include <fcntl.h>      /* open, O_RDONLY  */
#include <unistd.h>     /* read, close */
#include <linux/input.h>/* struct input_event, EV_ABS, ABS_MT_*, BTN_TOUCH */


/* Function to handle pen input events */
#include "pen_handler.h"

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

/* Print every event of a recorded input file in readable form. */
void display_input_file(const char *bin_file);
