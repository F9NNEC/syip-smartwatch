SET(SOURCES ui_Screen1.c
    ui.c
    ui_comp_hook.c
    ui_helpers.c
    ui_img_602517921.c
    fonts/ui_font_date.c
    fonts/ui_font_day.c
    fonts/ui_font_Hour.c
    fonts/ui_font_minute.c
    fonts/ui_font_minute2.c
    fonts/ui_font_secs.c)

add_library(ui ${SOURCES})
