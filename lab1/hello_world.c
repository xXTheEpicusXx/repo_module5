#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>

MODULE_LICENSE("MYLICENSE");
MODULE_AUTHOR("andrey");
MODULE_DESCRIPTION("HELLO WORLD module");

static int __init helloInit(void) {
    printk(KERN_INFO "Hello World!");
    return 0;
}

static void __exit helloDeinit(void) {
    printk(KERN_INFO "Goodbye World!");
}

module_init(helloInit);
module_exit(helloDeinit);