#include <linux/module.h>
#include <linux/init.h>
#include <linux/of.h>
#include <linux/of_platform.h>
#include <linux/platform_device.h>
#include <linux/regmap.h>

#define EMAC_CLK_REG 0x30

static int __init opi_mmio_init(void)
{
    struct device_node *node;
    struct platform_device *pdev;
    struct regmap *map;
    unsigned int value;
    int ret;

    node = of_find_compatible_node(
        NULL, NULL,
        "allwinner,sun8i-h3-system-control");

    if (!node)
        return -ENODEV;

    pdev = of_find_device_by_node(node);
    of_node_put(node);

    if (!pdev)
        return -ENODEV;

    map = dev_get_regmap(&pdev->dev, NULL);

    if (!map) {
        ret = -ENODEV;
        goto out;
    }

    ret = regmap_read(map, EMAC_CLK_REG, &value);

    if (!ret)
        pr_info("opi_mmio: REG[0x%02x] = 0x%08x\n",
                EMAC_CLK_REG, value);
    else
        pr_err("opi_mmio: Read failed: %d\n", ret);

out:
    put_device(&pdev->dev);
    return ret;
}

static void __exit opi_mmio_exit(void)
{
    pr_info("opi_mmio: Module removed\n");
}

module_init(opi_mmio_init);
module_exit(opi_mmio_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Zang Ha");
MODULE_DESCRIPTION("Orange Pi Read-only MMIO Regmap Lab");
