#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <fcntl.h>      /* open, O_RDONLY  */
#include <unistd.h>     /* read, close */
#include <linux/input.h>/* struct input_event, EV_ABS, ABS_MT_*, BTN_TOUCH */