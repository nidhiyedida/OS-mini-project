#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/slab.h>
#include <linux/mutex.h>

#include "monitor_ioctl.h"

#define DEVICE_NAME "monitor"

MODULE_LICENSE("GPL");

typedef struct proc_node {
    pid_t pid;
    struct proc_node *next;
} proc_node_t;

static proc_node_t *head = NULL;
static DEFINE_MUTEX(list_lock);

/* ========================= */
/* REGISTER PROCESS          */
/* ========================= */

static int register_process(pid_t pid)
{
    proc_node_t *node = kmalloc(sizeof(proc_node_t), GFP_KERNEL);
    if (!node) return -ENOMEM;

    node->pid = pid;

    mutex_lock(&list_lock);
    node->next = head;
    head = node;
    mutex_unlock(&list_lock);

    printk(KERN_INFO "monitor: registered pid %d\n", pid);
    return 0;
}

/* ========================= */
/* DEREGISTER PROCESS        */
/* ========================= */

static int deregister_process(pid_t pid)
{
    proc_node_t *curr = head, *prev = NULL;

    mutex_lock(&list_lock);

    while (curr) {
        if (curr->pid == pid) {
            if (prev) prev->next = curr->next;
            else head = curr->next;

            kfree(curr);
            mutex_unlock(&list_lock);

            printk(KERN_INFO "monitor: deregistered pid %d\n", pid);
            return 0;
        }
        prev = curr;
        curr = curr->next;
    }

    mutex_unlock(&list_lock);
    return -EINVAL;
}

/* ========================= */
/* IOCTL HANDLER             */
/* ========================= */

static long monitor_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
    pid_t pid;

    if (copy_from_user(&pid, (pid_t __user *)arg, sizeof(pid)))
        return -EFAULT;

    switch (cmd) {
        case MONITOR_REGISTER:
            return register_process(pid);

        case MONITOR_UNREGISTER:
            return deregister_process(pid);

        default:
            return -EINVAL;
    }
}

/* ========================= */
/* FILE OPS                  */
/* ========================= */

static struct file_operations fops = {
    .owner = THIS_MODULE,
    .unlocked_ioctl = monitor_ioctl,
};

/* ========================= */
/* INIT + EXIT               */
/* ========================= */

static int major;

static int __init monitor_init(void)
{
    major = register_chrdev(0, DEVICE_NAME, &fops);

    if (major < 0) {
        printk(KERN_ALERT "monitor: failed to register\n");
        return major;
    }

    printk(KERN_INFO "monitor: loaded with major %d\n", major);
    return 0;
}

static void __exit monitor_exit(void)
{
    unregister_chrdev(major, DEVICE_NAME);
    printk(KERN_INFO "monitor: unloaded\n");
}

module_init(monitor_init);
module_exit(monitor_exit);
