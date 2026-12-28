#ifndef GPIO_CONFIG
#define GPIO_CONFIG

#define GPIO_CONFIG_PHOTOSENSOR(pin1, pin2, pin3, pin4) \
    {                                                   \
        .pin_bit_mask = (1ULL << (pin1))|               \
                        (1ULL << (pin2))|               \
                        (1ULL << (pin3))|               \
                        (1ULL << (pin4)),               \
        .mode = GPIO_MODE_INPUT,                        \
        .pull_up_en = GPIO_PULLUP_DISABLE,              \
        .pull_down_en = GPIO_PULLDOWN_DISABLE,          \
        .intr_type = GPIO_INTR_DISABLE                  \
    }

#define GPIO_CONFIG_MOTORS(pin1, pin2, pin3)            \
    {                                                   \
        .pin_bit_mask = (1ULL << (pin1))|               \
                        (1ULL << (pin2))|               \
                        (1ULL << (pin3)),               \
        .mode = GPIO_MODE_OUTPUT,                       \
        .pull_up_en = GPIO_PULLUP_DISABLE,              \
        .pull_down_en = GPIO_PULLDOWN_DISABLE,          \
        .intr_type = GPIO_INTR_DISABLE                  \
    }

void gpio_motors(void);
void gpio_photosensor(void);


#endif ///GPIO_CONFIG