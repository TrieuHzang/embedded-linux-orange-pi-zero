#include <linux/module.h>
#include <linux/init.h>
#include <linux/leds.h>
#include <linux/workqueue.h>
#include <linux/jiffies.h>

static struct delayed_work blink_work;
static bool led_on;
static bool stopping;

static struct led_trigger opi_trigger = {
    .name = "opi-lab"
};

static void blink_handler(struct work_struct *work)
{
    if (READ_ONCE(stopping))
        return;

    led_on = !led_on;

    led_trigger_event(&opi_trigger,
                      led_on ? LED_FULL : LED_OFF);

    schedule_delayed_work(&blink_work,
                          msecs_to_jiffies(500));
}

static int __init opi_led_init(void)
{
    int ret;

    ret = led_trigger_register(&opi_trigger);
    if (ret)
        return ret;

    INIT_DELAYED_WORK(&blink_work, blink_handler);

    schedule_delayed_work(&blink_work,
                          msecs_to_jiffies(500));

    pr_info("opi_led: Trigger registered\n");

    return 0;
}

static void __exit opi_led_exit(void)
{
    WRITE_ONCE(stopping, true);

    cancel_delayed_work_sync(&blink_work);

    led_trigger_event(&opi_trigger, LED_OFF);
    led_trigger_unregister(&opi_trigger);

    pr_info("opi_led: Trigger removed\n");
}

module_init(opi_led_init);
module_exit(opi_led_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Zang Ha");
MODULE_DESCRIPTION("Orange Pi LED Workqueue Lab");
