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

/* Print every event of a recorded input file in readable form. */
void display_input_file(const char *bin_file);
