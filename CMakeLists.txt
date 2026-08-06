SET(SOURCES ui_Screen1.c
    ui_Screen2.c
    ui.c
    ui_comp_hook.c
    ui_helpers.c
    ui_events.c
    ui_img_brightness_png.c
    fonts/ui_font_date.c
    fonts/ui_font_day.c
    fonts/ui_font_Hour.c
    fonts/ui_font_minute.c
    fonts/ui_font_minute2.c
    fonts/ui_font_secs.c
    fonts/ui_font_setting.c)

add_library(ui ${SOURCES})
