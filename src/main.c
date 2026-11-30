#include "main.h"

struct libevdev *dev = NULL;
int fd;
int rc = 1;
char *path_of_event = "/dev/input/event0";

int read_input_event(){
    fd = open(path_of_event, O_RDONLY|O_NONBLOCK);
    rc = libevdev_new_from_fd(fd, dev);
    
    if (rc < 0) {
        fprintf(stderr, "Failed to init libevdev (%s)\n", strerror(-rc));
        return 1;
    }
    printf("Input device name: \"%s\"\n", libevdev_get_name(dev));
    printf("Input device ID: bus %#x vendor %#x product %#x\n",
       libevdev_get_id_bustype(dev),
       libevdev_get_id_vendor(dev),
       libevdev_get_id_product(dev));
    if (!libevdev_has_event_type(dev, EV_REL) ||!libevdev_has_event_code(dev, EV_KEY, BTN_LEFT)) {
        printf("This device does not look like a mouse\n");
        exit(1);
    }
    do {
        struct input_event ev;
        rc = libevdev_next_event(dev, LIBEVDEV_READ_FLAG_NORMAL, &ev);
        if (rc == 0)
                printf("Event: %s %s %d\n",
                    libevdev_event_type_get_name(ev.type),
                    libevdev_event_code_get_name(ev.type, ev.code),
                    ev.value);
    } while (rc == 1 || rc == 0 || rc == -KEY_AGAIN);
}


int main(int argc, char *argv[]) {
    // Your code logic here
    printf("Hello, World!\n");
    printf("Reading input events from: %s\n", path_of_event);
    read_input_event();
    return 0;
}