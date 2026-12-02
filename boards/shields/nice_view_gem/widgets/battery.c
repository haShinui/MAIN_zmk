#include <zephyr/kernel.h>
#include "battery.h"
#include "../assets/custom_fonts.h"

LV_IMG_DECLARE(bolt);

#if IS_ENABLED(CONFIG_NICE_VIEW_GEM_BATTERY_VOLTAGE)
#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>

/* last value measured by ZMK's battery sensor, in mV (-1 if unavailable) */
static int battery_mv(void) {
#if DT_HAS_CHOSEN(zmk_battery)
    const struct device *dev = DEVICE_DT_GET(DT_CHOSEN(zmk_battery));
    struct sensor_value v;
    if (device_is_ready(dev) && sensor_channel_get(dev, SENSOR_CHAN_GAUGE_VOLTAGE, &v) == 0) {
        return v.val1 * 1000 + v.val2 / 1000;
    }
#endif
    return -1;
}

static void battery_text(char *text, const struct status_state *state) {
    int mv = battery_mv();
    if (mv > 0) {
        sprintf(text, "%d.%02dV", mv / 1000, (mv % 1000) / 10);
    } else {
        sprintf(text, "%i%%", state->battery);
    }
}
#else
static void battery_text(char *text, const struct status_state *state) {
    sprintf(text, "%i%%", state->battery);
}
#endif

static void draw_level(lv_obj_t *canvas, const struct status_state *state) {
    lv_draw_label_dsc_t label_right_dsc;
    init_label_dsc(&label_right_dsc, LVGL_FOREGROUND, &pixel_operator_mono, LV_TEXT_ALIGN_RIGHT);

    char text[10] = {};

    battery_text(text, state);
    canvas_draw_text(canvas, 26, 19, 42, &label_right_dsc, text);
}

static void draw_charging_level(lv_obj_t *canvas, const struct status_state *state) {
    lv_draw_image_dsc_t img_dsc;
    lv_draw_image_dsc_init(&img_dsc);
    lv_draw_label_dsc_t label_right_dsc;
    init_label_dsc(&label_right_dsc, LVGL_FOREGROUND, &pixel_operator_mono, LV_TEXT_ALIGN_RIGHT);

    char text[10] = {};

    battery_text(text, state);
    canvas_draw_text(canvas, 26, 19, 35, &label_right_dsc, text);
    canvas_draw_img(canvas, 62, 21, &bolt, &img_dsc);
}

void draw_battery_status(lv_obj_t *canvas, const struct status_state *state) {
    lv_draw_label_dsc_t label_left_dsc;
    init_label_dsc(&label_left_dsc, LVGL_FOREGROUND, &pixel_operator_mono, LV_TEXT_ALIGN_LEFT);
    canvas_draw_text(canvas, 0, 19, 25, &label_left_dsc, "BAT");

    if (state->charging) {
        draw_charging_level(canvas, state);
    } else {
        draw_level(canvas, state);
    }
}