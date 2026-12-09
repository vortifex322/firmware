#include "core/bus_HAL.h"
#include "core/powerSave.h"
#include "core/utils.h"
#include "hal/bright/bright.h"
#include "hal/device.h"
#include <Arduino.h>
#include <interface.h>

void _setup_gpio() {
    bruceConfigPins.irTx = -1;
    bruceConfigPins.irRx = -1;
    bruceConfigPins.rotation = 1;
    bruceConfigPins.badusb_bus = {(gpio_num_t)-1, (gpio_num_t)-1};
    bruceConfigPins.SDCARD_bus = {(gpio_num_t)-1, (gpio_num_t)-1, (gpio_num_t)-1, (gpio_num_t)-1};
    bruceConfigPins.outer_bus = {(gpio_num_t)-1, (gpio_num_t)-1, (gpio_num_t)-1, (gpio_num_t)-1};
    bruceConfigPins.PN532_bus = {(gpio_num_t)-1, (gpio_num_t)-1, (gpio_num_t)-1, (gpio_num_t)-1};

    pinMode(UP_BTN, INPUT_PULLUP);
    pinMode(DOWN_BTN, INPUT_PULLUP);
    pinMode(SEL_BTN, INPUT_PULLUP);
    pinMode(BACK_BTN, INPUT_PULLUP);
}

void _post_setup_gpio() {
    hal_bright_attach(TFT_BL);
    hal_bright_set(TFT_BL, 100);
}

void _setBrightness(uint8_t brightval) {
    hal_bright_set(TFT_BL, brightval);
}

void InputHandler(void) {
    static unsigned long lastPress = 0;
    if (millis() - lastPress < 180) return;

    if (digitalRead(UP_BTN) == LOW) {
        lastPress = millis();
        UpPress = true;
    } else if (digitalRead(DOWN_BTN) == LOW) {
        lastPress = millis();
        DownPress = true;
    } else if (digitalRead(SEL_BTN) == LOW) {
        lastPress = millis();
        SelPress = true;
    } else if (digitalRead(BACK_BTN) == LOW) {
        lastPress = millis();
        EscPress = true;
    }
}

void powerOff() {}

void checkReboot() {}

