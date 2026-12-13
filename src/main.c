#include "main.h"

struct libevdev *dev = NULL;
int rc = 1;
char *path_of_event = "/dev/input/event2"; // touch device 
int fd;
struct input_event ev;

void read_input_event() {
    fd  = open(path_of_event, O_RDONLY|O_NONBLOCK);
    if(fd < 0) {
        perror("Failed to open device");
        exit(1);
    }
    while(read(fd, &ev, sizeof(ev)) > 0) {
        printf("type=%d code=%d value=%d\n", ev.type, ev.code, ev.value);
    }
}


/* Name of an event code, or NULL if unknown. */
static const char *event_code_name(uint16_t type, uint16_t code) {
    if (type == EV_SYN) {
        switch (code) {
            case SYN_REPORT:  return "SYN_REPORT";
            case SYN_DROPPED: return "SYN_DROPPED";
        }
    } else if (type == EV_KEY) {
        switch (code) {
            case BTN_TOOL_PEN:    return "BTN_TOOL_PEN";
            case BTN_TOOL_RUBBER: return "BTN_TOOL_RUBBER";
            case BTN_TOUCH:       return "BTN_TOUCH";
            case BTN_STYLUS:      return "BTN_STYLUS";
        }
    } else if (type == EV_ABS) {
        switch (code) {
            case ABS_X:              return "ABS_X";
            case ABS_Y:              return "ABS_Y";
            case ABS_PRESSURE:       return "ABS_PRESSURE";
            case ABS_DISTANCE:       return "ABS_DISTANCE";
            case ABS_TILT_X:         return "ABS_TILT_X";
            case ABS_TILT_Y:         return "ABS_TILT_Y";
            case ABS_MT_SLOT:        return "ABS_MT_SLOT";
            case ABS_MT_TOUCH_MAJOR: return "ABS_MT_TOUCH_MAJOR";
            case ABS_MT_TOUCH_MINOR: return "ABS_MT_TOUCH_MINOR";
            case ABS_MT_ORIENTATION: return "ABS_MT_ORIENTATION";
            case ABS_MT_POSITION_X:  return "ABS_MT_POSITION_X";
            case ABS_MT_POSITION_Y:  return "ABS_MT_POSITION_Y";
            case ABS_MT_TRACKING_ID: return "ABS_MT_TRACKING_ID";
            case ABS_MT_PRESSURE:    return "ABS_MT_PRESSURE";
        }
    }
    return NULL;
}

void display_input_file(const char *bin_file) {
    FILE *f = fopen(bin_file, "rb");
    if (f == NULL) {
        perror(bin_file);
        return;
    }

    rm2_event e;
    double t0 = -1;
    int count = 0;

    printf("=== %s\n", bin_file);
    while (fread(&e, sizeof(e), 1, f) == 1) {
        double t = e.sec + e.usec / 1e6;
        if (t0 < 0) {
            t0 = t;
        }
        count++;

        if (e.type == EV_SYN && e.code == SYN_REPORT) {
            printf("%8.3fs  ------------ SYN_REPORT ------------\n", t - t0);
            continue;
        }

        const char *name = event_code_name(e.type, e.code);
        if (name != NULL) {
            printf("%8.3fs  %-20s %d", t - t0, name, e.value);
        } else {
            printf("%8.3fs  type=%u code=0x%02x   %d", t - t0, e.type, e.code, e.value);
        }
        if (e.type == EV_ABS && e.code == ABS_MT_TRACKING_ID) {
            printf(e.value == -1 ? "  <- finger UP" : "  <- finger DOWN");
        }
        printf("\n");
    }
    printf("(%d events)\n\n", count);
    fclose(f);
}


int main(int argc, char *argv[]) {
    /* With file arguments: display the recordings instead of reading the device. */
    if (argc > 1) {
        for (int i = 1; i < argc; i++) {
            display_input_file(argv[i]);
        }
        return 0;
    }

    printf("Hello, World!\n");
    printf("Reading input events from: %s\n", path_of_event);
    //read_input_event();
    display_input_file("/test/single_tap.bin");
    return 0;
}