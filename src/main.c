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


int main(int argc, char *argv[]) {
    // Your code logic here
    printf("Hello, World!\n");
    printf("Reading input events from: %s\n", path_of_event);
    read_input_event();
    return 0;
}