#include "main.h"

#define BLACK 0
#define RED  7
#define TOUCH_DEVICE "/dev/input/event2"

static bool set_pen_color(int color) {
    int pipe_fd = open("/run/xovi-mb", O_WRONLY | O_NONBLOCK);
    if (pipe_fd < 0) {
        perror("/run/xovi-mb (is xovi started?)");
        return false;
    }
    char msg[32];
    int len = snprintf(msg, sizeof(msg), "uswitchColor:%d\n", color);
    bool ok = write(pipe_fd, msg, len) == len;
    close(pipe_fd);
    return ok;
}

static int watch_touchscreen(void) {
    int touch_fd = open(TOUCH_DEVICE, O_RDONLY);  /* read() waits for events */
    if (touch_fd < 0) {
        perror(TOUCH_DEVICE);
        return 1;
    }
    rm2_event e;
    TapDetector detector = TAP_DETECTOR_INIT;
    int color = BLACK;
    while (read(touch_fd, &e, sizeof(e)) == sizeof(e)) {
        if (detect_double_tap(&detector, &e)) {
            int next = (color == BLACK) ? RED : BLACK;
            if (set_pen_color(next)) color = next;
        }
    }
    close(touch_fd);
    return 0;
}

int main(int argc, char *argv[]) {
    return watch_touchscreen();
}