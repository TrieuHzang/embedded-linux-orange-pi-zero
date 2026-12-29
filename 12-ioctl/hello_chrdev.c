#include <linux/module.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/err.h>
#include <linux/uaccess.h>
#include <linux/mutex.h>
#include <linux/string.h>
#include <linux/minmax.h>
#include <linux/errno.h>
#include "hello_ioctl.h"


static __u32 control_level = 50;
static dev_t hello_dev;
static struct cdev hello_cdev;
static struct class *hello_class;

/*static const char message[] = "Hello from Kernel Driver!\n";*/

#define BUFFER_SIZE 128
#define INITIAL_MESSAGE "Hello from Kernel Driver!\n"

static char message[BUFFER_SIZE] = INITIAL_MESSAGE;

static size_t message_len = sizeof(INITIAL_MESSAGE) - 1;

static DEFINE_MUTEX(hello_lock);

/* Xu ly open() */
static int hello_open(struct inode *inode, struct file *file)
{
    pr_info("hello: device opened\n");
    return nonseekable_open(inode, file);
}

/* Xu ly read() */
/*static ssize_t hello_read(struct file *file,
                          char __user *buf,
                          size_t count,
                          loff_t *ppos)
{
    return simple_read_from_buffer(buf, count, ppos,
                                   message, sizeof(message) - 1);
}*/

static ssize_t hello_read(struct file *file,
                          char __user *buf,
                          size_t count,
                          loff_t *ppos)
{
    size_t n;
    size_t copied;
    ssize_t ret;

    if (*ppos < 0)
        return -EINVAL;

    if (count == 0)
        return 0;

    mutex_lock(&hello_lock);

    if (*ppos >= message_len) {
        ret = 0;
        goto out;
    }

    n = min_t(size_t, count, message_len - (size_t)*ppos);

    copied = n - copy_to_user(buf, message + *ppos, n);

    if (copied == 0) {
        ret = -EFAULT;
        goto out;
    }

    *ppos += copied;
    ret = copied;

out:
    mutex_unlock(&hello_lock);

    return ret;
}

/* Xu ly close() */
static int hello_release(struct inode *inode, struct file *file)
{
    pr_info("hello: device closed\n");
    return 0;
}

static ssize_t hello_write(struct file *file,
                           const char __user *buf,
                           size_t count,
                           loff_t *ppos)
{
    char temp[BUFFER_SIZE];

    if (count == 0)
        return 0;

    if (count > BUFFER_SIZE)
        return -EMSGSIZE;

    if (copy_from_user(temp, buf, count))
        return -EFAULT;

    mutex_lock(&hello_lock);

    memcpy(message, temp, count);

    message_len = count;
    *ppos = 0;

    mutex_unlock(&hello_lock);

    pr_info("hello: received %zu bytes\n", count);

    return count;
}

static long hello_ioctl(struct file *file,
                        unsigned int cmd,
                        unsigned long arg)
{
    __u32 value;

    switch (cmd)
    {
        case HELLO_SET_LEVEL:
            if (copy_from_user(&value,
                               (void __user *)arg,
                               sizeof(value)))
                return -EFAULT;

            if (value > 100)
                return -EINVAL;

            mutex_lock(&hello_lock);
            control_level = value;
            mutex_unlock(&hello_lock);

            pr_info("hello: level=%u\n", value);

            return 0;

        case HELLO_GET_LEVEL:
            mutex_lock(&hello_lock);
            value = control_level;
            mutex_unlock(&hello_lock);

            break;

        case HELLO_GET_LEN:
            mutex_lock(&hello_lock);
            value = message_len;
            mutex_unlock(&hello_lock);

            break;

        case HELLO_CLEAR:
            mutex_lock(&hello_lock);
            message_len = 0;
            mutex_unlock(&hello_lock);

            return 0;

        default:
            return -ENOTTY;
    }

    if (copy_to_user((void __user *)arg,
                     &value,
                     sizeof(value)))
        return -EFAULT;

    return 0;
}

/* Bang cac ham giao tiep voi User Space */
static const struct file_operations hello_fops = {
    .owner   = THIS_MODULE,
    .open    = hello_open,
    .write   = hello_write,
    .read    = hello_read,
    .unlocked_ioctl = hello_ioctl,
    .release = hello_release,
};

static int __init hello_init(void)
{
    int ret;
    struct device *dev;

    ret = alloc_chrdev_region(&hello_dev, 0, 1, "hello");

    if (ret < 0)
        return ret;

    cdev_init(&hello_cdev, &hello_fops);
    hello_cdev.owner = THIS_MODULE;

    ret = cdev_add(&hello_cdev, hello_dev, 1);

    if (ret < 0)
        goto err_region;

    hello_class = class_create("hello_lab");

    if (IS_ERR(hello_class)) {
        ret = PTR_ERR(hello_class);
        goto err_cdev;
    }

    dev = device_create(hello_class, NULL,
                        hello_dev, NULL, "hello");

    if (IS_ERR(dev)) {
        ret = PTR_ERR(dev);
        goto err_class;
    }

    pr_info("hello: major=%u minor=%u\n",
            MAJOR(hello_dev), MINOR(hello_dev));

    return 0;

err_class:
    class_destroy(hello_class);

err_cdev:
    cdev_del(&hello_cdev);

err_region:
    unregister_chrdev_region(hello_dev, 1);

    return ret;
}

static void __exit hello_exit(void)
{
    device_destroy(hello_class, hello_dev);
    class_destroy(hello_class);
    cdev_del(&hello_cdev);
    unregister_chrdev_region(hello_dev, 1);

    pr_info("hello: driver removed\n");
}

module_init(hello_init);
module_exit(hello_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Zang Ha");
MODULE_DESCRIPTION("Hello Character Device Driver");
