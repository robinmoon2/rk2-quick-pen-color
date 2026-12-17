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

bool detect_double_tap(TapDetector *d, const rm2_event *e) {
    if (e->type == EV_ABS) {
        if (e->code == ABS_MT_TRACKING_ID && e->value != -1) {
            d->current.tracking_id = e->value;
            d->current.time = e->sec + e->usec / 1e6;
            d->new_touch = true;
        } else if (e->code == ABS_MT_POSITION_X) {
            d->current.x = e->value;
        } else if (e->code == ABS_MT_POSITION_Y) {
            d->current.y = e->value;
        }
        return false;
    }
    /* decide once per touch, when the update is complete */
    if (e->type != EV_SYN || e->code != SYN_REPORT || !d->new_touch) {
        return false;
    }
    d->new_touch = false;
    if (validate_double_touch(&d->previous, &d->current)) {
        d->previous.tracking_id = -1;
        return true;
    }
    d->previous = d->current;
    return false;
}

int read_input(const char *bin_file) {
    FILE *f = fopen(bin_file, "rb");
    if (f == NULL) {
        perror(bin_file);
        return -1;
    }
    int count = 0;
    rm2_event e;
    TapDetector detector = TAP_DETECTOR_INIT;
    while (fread(&e, sizeof(e), 1, f) == 1) {
        if (detect_double_tap(&detector, &e)) count++;
    }
    fclose(f);
    return count;
}
