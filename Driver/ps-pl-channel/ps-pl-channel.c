#include <linux/module.h>
#include <linux/cdev.h>
#include <linux/of_gpio.h>
#include <linux/platform_device.h>
#include <linux/delay.h>
#include <linux/interrupt.h>
#include <linux/poll.h>
#include <linux/of_address.h>
/* 设备结构体 */
struct ps_pl_channel
{
    dev_t devid;                        // 设备号
    struct cdev cdev;                   // 字符设备
    struct class *class;                // 类
    struct device *device;              // 设备
    int gpio_id;                        // GPIO 号
    struct device_node *nd;             // 设备结点
    int irq;                            // 中断号
    char name[32];                      // 设备名
    struct mutex lock;                  // 互斥锁

    bool data_is_ready;
    wait_queue_head_t wait;             // 等待队列头
};


/* 中断处理程序 */
static irqreturn_t ps_pl_channel_irq_handler(int irq, void *dev_id)
{
    struct ps_pl_channel *channel = dev_id;

    channel->data_is_ready = true;
    wake_up_interruptible(&channel->wait);

    pr_info("\nInterrupt occurred on IRQ %d From %s\n", irq, channel->name);

    return IRQ_HANDLED;
}

static int ps_pl_channel_open(struct inode *inode, struct file *file)
{
    struct ps_pl_channel *channel;
    channel = container_of(inode->i_cdev, struct ps_pl_channel, cdev);
    file->private_data = channel;
    return 0;
}

static ssize_t ps_pl_channel_write(struct file *file, const char __user *buffer, size_t count, loff_t *offset)
{
    int ret;
    struct ps_pl_channel *channel = file->private_data;
    char kernel_buf[1];

    if (!channel)
        return -EBADF;

    if (count != 1)
    {
        pr_err("Invalid write size %zu\n", count);
        return -EINVAL;
    }

    ret = copy_from_user(kernel_buf, buffer, count);
    if (ret)
    {
        pr_err("kernel write failed!\n");
        return -EFAULT;
    }

    mutex_lock(&channel->lock);

    printk("%s: send Interrut\n", channel->name);
    if (kernel_buf[0] == 1)
    {
        gpio_set_value(channel->gpio_id, 1);   // 把电平拉高
        msleep(1);
        gpio_set_value(channel->gpio_id, 0);   // 把电平拉低
    }
    else
    {
        gpio_set_value(channel->gpio_id, 0);   // 把电平拉低
    }
    
    mutex_unlock(&channel->lock);

    return count;
}

static ssize_t ps_pl_channel_read(struct file *file, char __user *buffer, size_t count, loff_t *offset)
{ 
    // 数据可读时, 等待队列才会被唤醒
    // wait_event_interruptible(channel->wait, channel->data_is_ready);
    // channel->data_is_ready = false;


    return 0;
}

static unsigned int ps_pl_channel_poll(struct file *file, poll_table *wait)
{
    unsigned int mask = 0;

    struct ps_pl_channel *channel = file->private_data;
    poll_wait(file, &channel->wait, wait);

    if (channel->data_is_ready)
    {
        mask = POLLIN | POLLRDNORM;
        channel->data_is_ready = false;
    }
    else
    {
    }

    return mask;
}


static int ps_pl_channel_release(struct inode *inode, struct file *file) 
{
    return 0;
}


/* 设备操作函数 */
static struct file_operations ps_pl_channel_fops = {
    .owner   = THIS_MODULE,
    .open    = ps_pl_channel_open,
    .write   = ps_pl_channel_write,
    .read    = ps_pl_channel_read,
    .poll    = ps_pl_channel_poll,
    .release = ps_pl_channel_release
};

static int register_char_device(struct ps_pl_channel *channel ,struct platform_device *pdev)
{
    int ret;
    int major;      // 主设备号
    int minor;      // 次设备号

    /* 注册字符设备驱动 */
    /* 分配设备号 */
    ret = alloc_chrdev_region(&channel->devid, 0, 1, channel->name);
    if (ret < 0)
    {
        pr_err("Failed to allocate char device region\n");
    }

    major = MAJOR(channel->devid);
    minor = MINOR(channel->devid);
    pr_info("\n");
    pr_info("%s major = %d, minor = %d\n", channel->name, major, minor);

    /* 初始化字符设备结构体并添加到系统中 */
    // 初始化 cdev
    channel->cdev.owner = THIS_MODULE;
    cdev_init(&channel->cdev, &ps_pl_channel_fops);

    // 添加 cdev
    ret = cdev_add(&channel->cdev, channel->devid, 1);
    if (ret)
    {
        pr_err("Failed to add cdev\n");
        unregister_chrdev_region(channel->devid, 1);
    }

    /* 创建类和设备结点 */
    // 创建类
    // 在 /sys/class 目录下创建一个新的子目录
    channel->class = class_create(THIS_MODULE, channel->name);
    if (IS_ERR(channel->class))
    {
        ret = PTR_ERR(channel->class);
        pr_err("Failed to create class\n");
        cdev_del(&channel->cdev);
        unregister_chrdev_region(channel->devid, 1);
    }
    
    // 创建设备结点 
    // 用户空间的应用程序可以通过 /dev 目录访问设备
    channel->device = device_create(channel->class, &pdev->dev, channel->devid, NULL, channel->name);
    if (IS_ERR(channel->device))
    {
        ret = PTR_ERR(channel->device);
        pr_err("Failed to create device\n");
        class_destroy(channel->class);
        cdev_del(&channel->cdev);
        unregister_chrdev_region(channel->devid, 1);
    }

    return 0;
}

static int parse_devcice_tree(struct ps_pl_channel *channel, struct platform_device *pdev)
{
    const char *str;
    
    /* 初始化 */
    memset(channel->name, 0, sizeof(channel->name));
    channel->gpio_id = -1;
    channel->irq = -1;

    /* 获取 label */
    if (of_property_read_string(channel->nd, "label", &str) >= 0)
    {
        strncpy(channel->name, str, sizeof(channel->name) - 1);
        channel->name[sizeof(channel->name) - 1] = '\0'; // 确保以 null 结尾
    }
    else
    {
        pr_err("Failed to read 'label' property from device tree\n");
        return -EINVAL;
    }

    /* 获取 GPIO 编号 */
    channel->gpio_id = of_get_named_gpio(channel->nd, "gpios", 0);    
    if (!gpio_is_valid(channel->gpio_id))
    {
        pr_err("Failed to get valid GPIO number\n");
        return -EINVAL;
    }

    // /* 获取 GPIO 对应的中断号 */
    if (of_property_read_bool(channel->nd, "interrupts"))
    {
        channel->irq = platform_get_irq(pdev, 0);
        if (channel->irq <= 0) {
            pr_err("Failed to get valid IRQ number\n");
            return -EINVAL;
        }
    }
    return 0;
}


static int gpio_init(struct ps_pl_channel *channel, struct platform_device *pdev)
{
    int ret;
    unsigned long irq_flags;

    /* 申请使用 GPIO */
    ret = gpio_request(channel->gpio_id, channel->name);
    if (ret)
    {
        pr_err("Failed to request ps-pl-channel\n");
        return ret;
    }

    if (strcmp(channel->name, "getCollectDataChannel") == 0)
    {
        /* 将 GPIO 管脚设置为输入模式 */
        gpio_direction_input(channel->gpio_id);

        /* 获取中断触发类型 */
        irq_flags = irq_get_trigger_type(channel->irq);
        if (IRQF_TRIGGER_NONE == irq_flags)
        {
            irq_flags = IRQF_SHARED | IRQF_TRIGGER_RISING;
        }

        /* 申请中断 */
        ret = devm_request_irq(&pdev->dev, channel->irq, ps_pl_channel_irq_handler, irq_flags, channel->name, channel);
        if (ret)
        {
            pr_err("Failed to request IRQ %d\n", channel->irq);
            gpio_free(channel->gpio_id);
            return ret;
        }
        else
        {
            pr_info("Successfully requested IRQ %d\n", channel->irq);
        }
    }
    else
    {
        // /* 将 GPIO 管脚设置为输出模式 */
        gpio_direction_output(channel->gpio_id, 0);
        gpio_set_value(channel->gpio_id, 0);
    }
    return 0;
}

static int device_init(struct ps_pl_channel *channel, struct platform_device *pdev)
{
    int ret;

    ret = parse_devcice_tree(channel, pdev);
    if (ret)
    {
        pr_err("Failed to parse device tree\n");
        return ret;
    }

    ret = gpio_init(channel, pdev);
    if (ret)
    {
        pr_err("Failed to initialize GPIO\n");
        return ret;
    }

    mutex_init(&channel->lock);

    return 0;
}

static int ps_pl_channel_probe(struct platform_device *pdev)
{
    struct ps_pl_channel *channel;
    int ret;

    channel = devm_kzalloc(&pdev->dev, sizeof(*channel), GFP_KERNEL);
    if (!channel)
        return -ENOMEM;

    // pr_info("driver and device have matched!\n");

    channel->nd = pdev->dev.of_node;

    ret = device_init(channel, pdev);
    if (ret)
    {
        pr_err("Failed to initialize device\n");
        devm_kfree(&pdev->dev, channel);
        return ret;
    }

    register_char_device(channel, pdev);
    if (ret)
    {
        pr_err("Failed to register char device\n");
        gpio_free(channel->gpio_id);
        devm_kfree(&pdev->dev, channel);
        return ret;
    }
    init_waitqueue_head(&channel->wait);
    dev_set_drvdata(&pdev->dev, channel);

    return 0;
}

static int ps_pl_channel_remove (struct platform_device *pdev)
{
    struct ps_pl_channel *channel = dev_get_drvdata(&pdev->dev);
    if (!channel)
    {
        printk(KERN_ERR "Failed to get driver data\n");
        return -ENODEV;
    }

    pr_info("%s driver remove!\n", channel->name);

    /* 释放中断 */
    if (strcmp(channel->name, "ps-pl-channel-0") != 0)
        free_irq(channel->irq, NULL);

    /* 释放 GPIO */
    gpio_free(channel->gpio_id);

    /* 注销设备 */
    device_destroy(channel->class, channel->devid);
    
    /* 注销类*/
    class_destroy(channel->class);

    /* 删除 cdev */
    cdev_del(&channel->cdev);

    /* 注销设备号 */
    unregister_chrdev_region(channel->devid, 1);

    return 0;
}

/* 匹配列表 */
static const struct of_device_id ps_pl_channel_of_match[] = {
    { .compatible = "Anjiang,ps-pl-channel" },
    { /* Sentinel */ }
};

MODULE_DEVICE_TABLE(of, ps_pl_channel_of_match);

static struct platform_driver ps_pl_channel_driver = {
    .driver = {
        .name = "ps-pl-channel",
        .of_match_table = ps_pl_channel_of_match
    },
    .probe = ps_pl_channel_probe,
    .remove = ps_pl_channel_remove
};
static int __init ps_pl_channel_driver_init(void)
{
    return platform_driver_register(&ps_pl_channel_driver);
}

static void __exit ps_pl_channel_driver_exit(void)
{
    platform_driver_unregister(&ps_pl_channel_driver);
}

module_init(ps_pl_channel_driver_init);
module_exit(ps_pl_channel_driver_exit);

MODULE_LICENSE("GPL");              // LICENSE采用GPL协议
MODULE_AUTHOR("yz");                // 添加作者名字