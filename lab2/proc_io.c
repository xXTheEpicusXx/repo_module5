#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/proc_fs.h>

#define BUFF_SIZE 100

static char *msg;
static int len, temp;

ssize_t read_proc(struct file *fp, char *buff, size_t count, loff_t *offp) {
    if (count > temp) {
        count = temp;
    }
    temp = temp - count;
    copy_to_user(buff, msg, count);
    if (count == 0) {
        temp = len;
    }
    return count;
}

ssize_t write_proc(struct file *fp, const char *buff, size_t count,
                   loff_t *offp) {
    copy_from_user(msg, buff, count);
    len = count;
    temp = len;
    return count;
}

static const struct proc_ops proc_fops = {
    proc_read : read_proc,
    proc_write : write_proc,
};

int proc_init(void) {
    proc_create("proc", 0, NULL, &proc_fops);
    len = 0;
    temp = 0;
    msg = kmalloc(BUFF_SIZE, GFP_KERNEL);
    return 0;
}

void proc_cleanup(void) {
    remove_proc_entry("proc", NULL);
    kfree(msg);
}

MODULE_LICENSE("GPL");
MODULE_AUTHOR("andrey");
MODULE_DESCRIPTION("proc i/o manager");

module_init(proc_init);
module_exit(proc_cleanup);