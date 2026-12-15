#include "pen_handler.h"
#include <math.h>       /* fabs */
#include <linux/input.h>/* EV_ABS, ABS_MT_* */

bool validate_double_touch(Touch *pos1, Touch *pos2) {
    bool close = close_distance(pos1, pos2);
    if (pos1->tracking_id != -1 && pos2->tracking_id != -1) {
        if (close && pos1->tracking_id != pos2->tracking_id && fabs(pos1->time - pos2->time) < 0.3) {
            printf("Double touch detected: pos1(%d, %d), pos2(%d, %d)\n", pos1->x, pos1->y, pos2->x, pos2->y);
            return true;
        }
    }
    return false;
}

bool close_distance(Touch *pos1, Touch *pos2){
    int dx = pos1->x - pos2->x;
    int dy = pos1->y - pos2->y;
    return dx * dx + dy * dy <= MAX_DELTA * MAX_DELTA;
}

int read_input(const char *bin_file) {
    FILE *f = fopen(bin_file, "rb");
    if (f == NULL) {
        perror(bin_file);
        return 0;
    }
    int event_count = 0;
    rm2_event e;
    Touch pos1 = {0, 0, -1};
    Touch pos2 = {0, 0, -1};
    // Check the events and their type
    while (fread(&e, sizeof(e), 1, f) == 1) {
        if(e.type == EV_ABS && e.code == ABS_MT_TRACKING_ID && e.value != -1) {
            if(pos1.tracking_id == -1) {
                pos1.tracking_id = e.value;
                pos1.time = e.sec + e.usec / 1e6;
            } else if(pos2.tracking_id == -1) {
                pos2.tracking_id = e.value;
                pos2.time = e.sec + e.usec / 1e6;
            }
        }
        else if(e.type == EV_ABS && e.code == ABS_MT_POSITION_X) {
            if(pos1.tracking_id != -1 && pos2.tracking_id == -1) {
                pos1.x = e.value;
            } else if(pos2.tracking_id != -1) {
                pos2.x = e.value;
            }
        }
        else if(e.type == EV_ABS && e.code == ABS_MT_POSITION_Y) {
            if(pos1.tracking_id != -1 && pos2.tracking_id == -1) {
                pos1.y = e.value;
            } else if(pos2.tracking_id != -1) {
                pos2.y = e.value;
            }
        }
        if(validate_double_touch(&pos1, &pos2)) {
            printf("Double touch validated: pos1(%d, %d), pos2(%d, %d)\n", pos1.x, pos1.y, pos2.x, pos2.y);
            // Reset positions after validation
            pos1.tracking_id = -1;
            pos2.tracking_id = -1;
            event_count++;
        }
    }
    fclose(f);
    return event_count;
}
