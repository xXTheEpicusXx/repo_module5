#include <linux/module.h>
#include <linux/timer.h>
#include <linux/tty.h>

#define LEDS_OFF 0xFF
#define LEDS_ON 0x07

struct timer_list my_timer;
struct tty_driver *my_driver;
static int kb_led_status = 0;
static int test = 3;

static void timer() {
    int *pstatus = &kb_led_status;
    if (*pstatus == test) {
        *pstatus = LEDS_OFF;
    } else {
        *pstatus = test;
    }
    (my_driver->ops->ioctl) ();
}