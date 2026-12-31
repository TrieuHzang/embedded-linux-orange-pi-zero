#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>

static int opi_probe(struct platform_device *pdev)
{
    u32 level;
    int ret;

    ret = of_property_read_u32(pdev->dev.of_node,
                               "opi-lab,level",
                               &level);

    if (ret) {
        dev_err(&pdev->dev, "Cannot read level\n");
        return ret;
    }

    dev_info(&pdev->dev,
             "Probe successful: level=%u\n", level);

    return 0;
}

static void opi_remove(struct platform_device *pdev)
{
    dev_info(&pdev->dev, "Device removed\n");
}

static const struct of_device_id opi_of_match[] = {
    { .compatible = "opi-lab,virtual-device" },
    { }
};

MODULE_DEVICE_TABLE(of, opi_of_match);

static struct platform_driver opi_driver = {
    .probe = opi_probe,
    .remove = opi_remove,
    .driver = {
        .name = "opi-platform",
        .of_match_table = opi_of_match,
    },
};

module_platform_driver(opi_driver);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Zang Ha");
MODULE_DESCRIPTION("Orange Pi Platform Driver Lab");
