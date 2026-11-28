#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdbool.h>
#include <string.h>  // For strlen()

#define PS_LED_BASE 906
#define PS_LED_INDEX 8
#define PS_LED_ADDR (PS_LED_BASE+PS_LED_INDEX)

// Safe write wrapper
static int safe_write(int fd, const char *buf) {
    ssize_t ret = write(fd, buf, strlen(buf) + 1); // +1 includes the null terminator
    if (ret == -1) {
        perror("write error");
        return -1;
    }
    return 0;
}

void led_ctl_init(void) {
    int lGpioFd;
    char lCache[100];
    
    // Export the GPIO
    lGpioFd = open("/sys/class/gpio/export", O_WRONLY);
    if (lGpioFd < 0) {
        perror("open export fail");
        return;
    }

    int len = snprintf(lCache, sizeof(lCache), "%d", PS_LED_ADDR);
    if (safe_write(lGpioFd, lCache) < 0) {
        close(lGpioFd);
        return;
    }
    close(lGpioFd);

    // Set the direction
    snprintf(lCache, sizeof(lCache), "/sys/class/gpio/gpio%d/direction", PS_LED_ADDR);
    lGpioFd = open(lCache, O_RDWR);
    if (lGpioFd < 0) {
        perror("open direction fail");
        return;
    }
    
    if (safe_write(lGpioFd, "out") < 0) {
        close(lGpioFd);
        return;
    }
    close(lGpioFd);
}

void led_ctl_on(bool isON) {
    int lGpioFd;
    char lCache[100];
    
    snprintf(lCache, sizeof(lCache), "/sys/class/gpio/gpio%d/value", PS_LED_ADDR);
    lGpioFd = open(lCache, O_RDWR);
    if (lGpioFd < 0) {
        perror("open value fail");
        return;
    }

    if (safe_write(lGpioFd, isON ? "1" : "0") < 0) {
        close(lGpioFd);
        return;
    }
    close(lGpioFd);
}

int main() {
    led_ctl_init();
    printf("================start led ctrl==============\n");
    
    while (1) {
        led_ctl_on(true);
        printf("on\n");
        usleep(500000);
        
        led_ctl_on(false);
        printf("off\n");
        usleep(500000);
    }
    
    return 0;
}