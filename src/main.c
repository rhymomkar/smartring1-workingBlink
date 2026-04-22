#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/sys/printk.h>

#define LED_PIN 0

static const struct device *gpio0 = DEVICE_DT_GET(DT_NODELABEL(gpio0));

int main(void)
{
    int ret;

    if (!device_is_ready(gpio0)) {
        printk("GPIO0 not ready\n");
        return 0;
    }

    ret = gpio_pin_configure(gpio0, LED_PIN, GPIO_OUTPUT_INACTIVE);
    if (ret < 0) {
        printk("Pin config failed: %d\n", ret);
        return 0;
    }

    while (1) {
        gpio_pin_set(gpio0, LED_PIN, 1);
        printk("LED ON\n");
        k_msleep(100);

        gpio_pin_set(gpio0, LED_PIN, 0);
        printk("LED OFF\n");
        k_msleep(100);
    }

    return 0;
}