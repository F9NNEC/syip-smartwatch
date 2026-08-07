SET(SOURCES ui_Screen1.c
    ui_Screen2.c
    ui_ScreenSetTImeDate.c
    ui.c
    ui_comp_hook.c
    ui_helpers.c
    ui_img_brightness_png.c
    ui_img_settings_png.c
    fonts/ui_font_date.c
    fonts/ui_font_day.c
    fonts/ui_font_Hour.c
    fonts/ui_font_minute.c
    fonts/ui_font_minute2.c
    fonts/ui_font_secs.c
    fonts/ui_font_setting.c
    fonts/ui_font_settingopt.c
    fonts/ui_font_save.c
    fonts/ui_font_separator.c)

add_library(ui ${SOURCES})
