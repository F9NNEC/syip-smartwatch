/*******************************************************************************
 * Size: 14 px
 * Bpp: 1
 * Opts: --bpp 1 --size 14 --font E:/Project/syip/syip/assets/Poppins-Bold.otf -o E:/Project/syip/syip/assets\ui_font_settingopt.c --format lvgl -r 0x20-0x7f --no-compress --no-prefilter
 ******************************************************************************/

#include "ui.h"

#ifndef UI_FONT_SETTINGOPT
#define UI_FONT_SETTINGOPT 1
#endif

#if UI_FONT_SETTINGOPT

/*-----------------
 *    BITMAPS
 *----------------*/

/*Store the image of the glyphs*/
static LV_ATTRIBUTE_LARGE_CONST const uint8_t glyph_bitmap[] = {
    /* U+0020 " " */
    0x0,

    /* U+0021 "!" */
    0xff, 0xfc, 0xf0,

    /* U+0022 "\"" */
    0xde, 0xf6,

    /* U+0023 "#" */
    0xc, 0xe0, 0xcc, 0xc, 0xc7, 0xff, 0x7f, 0xf1,
    0x9c, 0x19, 0x8f, 0xfe, 0xff, 0xe3, 0x18, 0x33,
    0x80,

    /* U+0024 "$" */
    0x10, 0xfb, 0xfe, 0xbf, 0x1f, 0xf, 0x8b, 0xd7,
    0xfd, 0xf0, 0x80,

    /* U+0025 "%" */
    0x73, 0x9f, 0x63, 0x6c, 0x7f, 0x7, 0x60, 0x1b,
    0x83, 0xf8, 0xdb, 0x1b, 0xe7, 0x38,

    /* U+0026 "&" */
    0x3c, 0xf, 0xc1, 0x98, 0x30, 0x7, 0x81, 0xfb,
    0xb3, 0xe6, 0x38, 0xff, 0x8f, 0x98,

    /* U+0027 "'" */
    0xfc,

    /* U+0028 "(" */
    0x39, 0x98, 0xce, 0x63, 0x18, 0xc6, 0x31, 0x86,
    0x31, 0xc7,

    /* U+0029 ")" */
    0xe3, 0xc, 0x63, 0x8c, 0x63, 0x18, 0xc6, 0x73,
    0x19, 0xdc,

    /* U+002A "*" */
    0x37, 0x4d, 0xf2, 0x0,

    /* U+002B "+" */
    0x18, 0x33, 0xff, 0xf1, 0x83, 0x6, 0x0,

    /* U+002C "," */
    0x66, 0x4c,

    /* U+002D "-" */
    0xff, 0xf0,

    /* U+002E "." */
    0xfc,

    /* U+002F "/" */
    0xc, 0x31, 0xc6, 0x18, 0x63, 0x8c, 0x30, 0xc7,
    0x1c, 0x61, 0x8e, 0x38,

    /* U+0030 "0" */
    0x3c, 0x7e, 0xe7, 0xc3, 0xc3, 0xc3, 0xc3, 0xe7,
    0x7e, 0x3c,

    /* U+0031 "1" */
    0xff, 0x33, 0x33, 0x33, 0x33,

    /* U+0032 "2" */
    0x7d, 0xff, 0x18, 0x30, 0xe1, 0x8e, 0x38, 0xff,
    0xfc,

    /* U+0033 "3" */
    0x7d, 0xff, 0x18, 0x30, 0x67, 0x8f, 0x3, 0xc7,
    0xfd, 0xf0,

    /* U+0034 "4" */
    0xe, 0xe, 0x1e, 0x36, 0x76, 0xe6, 0xff, 0xff,
    0x6, 0x6,

    /* U+0035 "5" */
    0xff, 0xff, 0x7, 0xef, 0xf8, 0xc1, 0xe3, 0xfc,
    0xf8,

    /* U+0036 "6" */
    0x38, 0xfb, 0x9e, 0xd, 0xdf, 0xf1, 0xe3, 0xc6,
    0xf8, 0xf0,

    /* U+0037 "7" */
    0xff, 0xfc, 0x38, 0x61, 0xc3, 0xe, 0x18, 0x30,
    0xe0,

    /* U+0038 "8" */
    0x7d, 0xff, 0x1e, 0x37, 0xcf, 0xf1, 0xe3, 0xc7,
    0xf9, 0xe0,

    /* U+0039 "9" */
    0x79, 0xfb, 0x1e, 0x3c, 0x7f, 0xdf, 0x83, 0xc6,
    0xf8, 0xe0,

    /* U+003A ":" */
    0xfc, 0x0, 0x3f,

    /* U+003B ";" */
    0xfc, 0x1, 0xf6, 0xc0,

    /* U+003C "<" */
    0x39, 0xce, 0x38, 0x70, 0xe0,

    /* U+003D "=" */
    0xff, 0xff, 0x0, 0x0, 0xff, 0xff,

    /* U+003E ">" */
    0xe1, 0xc3, 0x8e, 0x73, 0x80,

    /* U+003F "?" */
    0x7b, 0xfc, 0xc3, 0xd, 0xe6, 0x0, 0x1, 0xc7,
    0x0,

    /* U+0040 "@" */
    0x7, 0xc0, 0xff, 0x8e, 0x1c, 0xe0, 0x76, 0x6d,
    0xe7, 0xcf, 0x66, 0x7b, 0x37, 0xdf, 0xf6, 0x77,
    0x18, 0x0, 0xfe, 0x1, 0xf0, 0x0,

    /* U+0041 "A" */
    0xe, 0x7, 0x81, 0xe0, 0x7c, 0x33, 0xc, 0xe7,
    0xf9, 0xfe, 0x61, 0xf8, 0x70,

    /* U+0042 "B" */
    0xfe, 0xff, 0xc3, 0xc3, 0xfe, 0xfe, 0xc3, 0xc3,
    0xff, 0xfe,

    /* U+0043 "C" */
    0x1e, 0x3f, 0x98, 0xf8, 0xc, 0x6, 0x3, 0x0,
    0xc7, 0x7f, 0x1f, 0x0,

    /* U+0044 "D" */
    0xfc, 0x7f, 0xb0, 0xd8, 0x3c, 0x1e, 0xf, 0x7,
    0x86, 0xff, 0x7e, 0x0,

    /* U+0045 "E" */
    0xff, 0xfc, 0x30, 0xff, 0xfc, 0x30, 0xff, 0xf0,

    /* U+0046 "F" */
    0xff, 0xff, 0x6, 0xf, 0xdf, 0xb0, 0x60, 0xc1,
    0x80,

    /* U+0047 "G" */
    0x1f, 0x1f, 0xe6, 0x1f, 0x0, 0xc7, 0xf1, 0xfc,
    0xd, 0x87, 0x7f, 0x87, 0x80,

    /* U+0048 "H" */
    0xc3, 0xc3, 0xc3, 0xc3, 0xff, 0xff, 0xc3, 0xc3,
    0xc3, 0xc3,

    /* U+0049 "I" */
    0xff, 0xff, 0xf0,

    /* U+004A "J" */
    0xc, 0x30, 0xc3, 0xc, 0x30, 0xf3, 0xfd, 0xe0,

    /* U+004B "K" */
    0xc7, 0xce, 0xdc, 0xd8, 0xf8, 0xf8, 0xdc, 0xdc,
    0xce, 0xc7,

    /* U+004C "L" */
    0xc3, 0xc, 0x30, 0xc3, 0xc, 0x30, 0xff, 0xf0,

    /* U+004D "M" */
    0xe0, 0xfc, 0x1f, 0xc7, 0xf8, 0xff, 0x1f, 0xb6,
    0xf6, 0xde, 0xfb, 0xce, 0x79, 0xcc,

    /* U+004E "N" */
    0xc1, 0xf0, 0xfc, 0x7f, 0x3d, 0xde, 0xef, 0x3f,
    0x8f, 0xc3, 0xe0, 0xc0,

    /* U+004F "O" */
    0x1e, 0x1f, 0xe6, 0x1b, 0x3, 0xc0, 0xf0, 0x3c,
    0xd, 0x86, 0x7f, 0x87, 0x80,

    /* U+0050 "P" */
    0xfd, 0xff, 0x1e, 0x3f, 0xff, 0xb0, 0x60, 0xc1,
    0x80,

    /* U+0051 "Q" */
    0x1e, 0x1f, 0xe6, 0x1b, 0x3, 0xc0, 0xf0, 0x3c,
    0xd, 0x87, 0x7f, 0x87, 0xe0, 0x18, 0x3,

    /* U+0052 "R" */
    0xfd, 0xff, 0x1e, 0x3f, 0xff, 0xb7, 0x6e, 0xcd,
    0x8c,

    /* U+0053 "S" */
    0x7d, 0xff, 0x3e, 0x7, 0x87, 0x81, 0xe3, 0xfe,
    0xf8,

    /* U+0054 "T" */
    0xff, 0xff, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18,
    0x18, 0x18,

    /* U+0055 "U" */
    0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xe7,
    0x7e, 0x3c,

    /* U+0056 "V" */
    0xe1, 0xd8, 0x76, 0x19, 0xce, 0x33, 0x8c, 0xc3,
    0xf0, 0x78, 0x1e, 0x7, 0x80,

    /* U+0057 "W" */
    0xe3, 0x8d, 0x8e, 0x36, 0x79, 0xdd, 0xf6, 0x76,
    0xd8, 0xdb, 0x63, 0x6d, 0x8f, 0x3c, 0x3c, 0x70,
    0x71, 0xc0,

    /* U+0058 "X" */
    0x61, 0x9c, 0xe3, 0xf0, 0x78, 0x1e, 0x7, 0x81,
    0xe0, 0xfc, 0x73, 0x98, 0x60,

    /* U+0059 "Y" */
    0xe3, 0xe7, 0x66, 0x7e, 0x3c, 0x3c, 0x18, 0x18,
    0x18, 0x18,

    /* U+005A "Z" */
    0xff, 0xfc, 0x38, 0xe3, 0x86, 0x1c, 0x70, 0xff,
    0xfc,

    /* U+005B "[" */
    0xff, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xff,

    /* U+005C "\\" */
    0xc3, 0xc, 0x38, 0x61, 0x86, 0x1c, 0x30, 0xc3,
    0xe, 0x38, 0x61, 0x87,

    /* U+005D "]" */
    0xff, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0xff,

    /* U+005E "^" */
    0xc, 0x7, 0x81, 0xe0, 0xf8, 0x33, 0xc, 0xc6,
    0x39, 0x86,

    /* U+005F "_" */
    0xff, 0xff, 0xc0,

    /* U+0060 "`" */
    0x19, 0x80,

    /* U+0061 "a" */
    0x3b, 0x7f, 0xe7, 0xc3, 0xc3, 0xe7, 0x7f, 0x3b,

    /* U+0062 "b" */
    0xc0, 0xc0, 0xdc, 0xfe, 0xe7, 0xc3, 0xc3, 0xe7,
    0xfe, 0xdc,

    /* U+0063 "c" */
    0x3c, 0xff, 0x3e, 0xc, 0x19, 0xdf, 0x9e,

    /* U+0064 "d" */
    0x3, 0x3, 0x3b, 0x7f, 0xe7, 0xc3, 0xc3, 0xe7,
    0x7f, 0x3b,

    /* U+0065 "e" */
    0x3c, 0x7e, 0x63, 0x7f, 0xff, 0x67, 0x7e, 0x3c,

    /* U+0066 "f" */
    0x3b, 0xd9, 0xff, 0xb1, 0x8c, 0x63, 0x18,

    /* U+0067 "g" */
    0x3b, 0x7f, 0xe7, 0xc3, 0xc3, 0xe7, 0x7f, 0x3b,
    0x3, 0xe7, 0x7e, 0x3c,

    /* U+0068 "h" */
    0xc0, 0xc0, 0xde, 0xff, 0xc7, 0xc3, 0xc3, 0xc3,
    0xc3, 0xc3,

    /* U+0069 "i" */
    0xf3, 0xff, 0xfc,

    /* U+006A "j" */
    0x77, 0x7, 0x77, 0x77, 0x77, 0x77, 0x7f, 0xe0,

    /* U+006B "k" */
    0xc1, 0x83, 0x3e, 0xed, 0x9e, 0x3c, 0x6c, 0xdd,
    0x9c,

    /* U+006C "l" */
    0xff, 0xff, 0xf0,

    /* U+006D "m" */
    0xde, 0x7b, 0xff, 0xfc, 0x71, 0xf0, 0xc3, 0xc3,
    0xf, 0xc, 0x3c, 0x30, 0xf0, 0xc3,

    /* U+006E "n" */
    0xde, 0xff, 0xc7, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3,

    /* U+006F "o" */
    0x3c, 0x7e, 0xe7, 0xc3, 0xc3, 0xe7, 0x7e, 0x3c,

    /* U+0070 "p" */
    0xdc, 0xfe, 0xe7, 0xc3, 0xc3, 0xe7, 0xfe, 0xdc,
    0xc0, 0xc0, 0xc0, 0xc0,

    /* U+0071 "q" */
    0x3f, 0x7f, 0xe7, 0xc3, 0xc3, 0xe7, 0x7f, 0x3b,
    0x3, 0x3, 0x3, 0x3,

    /* U+0072 "r" */
    0xdf, 0xf1, 0x8c, 0x63, 0x18,

    /* U+0073 "s" */
    0x7b, 0xfc, 0xfc, 0x3f, 0x3f, 0xde,

    /* U+0074 "t" */
    0x63, 0x3f, 0xf6, 0x31, 0x8c, 0x79, 0xc0,

    /* U+0075 "u" */
    0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xe3, 0xff, 0x7b,

    /* U+0076 "v" */
    0xe3, 0x31, 0x99, 0xce, 0xc3, 0x61, 0xf0, 0xf0,
    0x38,

    /* U+0077 "w" */
    0xe7, 0x3e, 0x73, 0x6f, 0x66, 0xf6, 0x6f, 0x63,
    0x9e, 0x39, 0xc3, 0x9c,

    /* U+0078 "x" */
    0xe7, 0x76, 0x3c, 0x3c, 0x3c, 0x3c, 0x7e, 0xe7,

    /* U+0079 "y" */
    0xe3, 0xb1, 0x9d, 0xce, 0xc3, 0x61, 0xf0, 0x70,
    0x38, 0x18, 0x1c, 0xe, 0x6, 0x0,

    /* U+007A "z" */
    0xff, 0xf1, 0xce, 0x73, 0x8f, 0xff,

    /* U+007B "{" */
    0x3b, 0xd8, 0xc6, 0x31, 0x9c, 0xe3, 0x18, 0xc6,
    0x31, 0xe7,

    /* U+007C "|" */
    0xff, 0xff, 0xff, 0xc0,

    /* U+007D "}" */
    0xe3, 0xc3, 0xc, 0x30, 0xc3, 0xf, 0x3c, 0xc3,
    0xc, 0x30, 0xcf, 0x38,

    /* U+007E "~" */
    0x39, 0x3f, 0xb3, 0x80
};


/*---------------------
 *  GLYPH DESCRIPTION
 *--------------------*/

static const lv_font_fmt_txt_glyph_dsc_t glyph_dsc[] = {
    {.bitmap_index = 0, .adv_w = 0, .box_w = 0, .box_h = 0, .ofs_x = 0, .ofs_y = 0} /* id = 0 reserved */,
    {.bitmap_index = 0, .adv_w = 47, .box_w = 1, .box_h = 1, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1, .adv_w = 88, .box_w = 2, .box_h = 10, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 4, .adv_w = 92, .box_w = 5, .box_h = 3, .ofs_x = 1, .ofs_y = 8},
    {.bitmap_index = 6, .adv_w = 202, .box_w = 12, .box_h = 11, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 23, .adv_w = 147, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 34, .adv_w = 195, .box_w = 11, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 48, .adv_w = 179, .box_w = 11, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 62, .adv_w = 50, .box_w = 2, .box_h = 3, .ofs_x = 1, .ofs_y = 8},
    {.bitmap_index = 63, .adv_w = 107, .box_w = 5, .box_h = 16, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 73, .adv_w = 107, .box_w = 5, .box_h = 16, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 83, .adv_w = 120, .box_w = 5, .box_h = 5, .ofs_x = 1, .ofs_y = 5},
    {.bitmap_index = 87, .adv_w = 141, .box_w = 7, .box_h = 7, .ofs_x = 1, .ofs_y = 1},
    {.bitmap_index = 94, .adv_w = 65, .box_w = 4, .box_h = 4, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 96, .adv_w = 130, .box_w = 6, .box_h = 2, .ofs_x = 1, .ofs_y = 4},
    {.bitmap_index = 98, .adv_w = 63, .box_w = 3, .box_h = 2, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 99, .adv_w = 101, .box_w = 6, .box_h = 16, .ofs_x = 0, .ofs_y = -3},
    {.bitmap_index = 111, .adv_w = 146, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 121, .adv_w = 84, .box_w = 4, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 126, .adv_w = 128, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 135, .adv_w = 136, .box_w = 7, .box_h = 11, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 145, .adv_w = 152, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 155, .adv_w = 146, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 164, .adv_w = 143, .box_w = 7, .box_h = 11, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 174, .adv_w = 120, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 183, .adv_w = 145, .box_w = 7, .box_h = 11, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 193, .adv_w = 138, .box_w = 7, .box_h = 11, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 203, .adv_w = 64, .box_w = 3, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 206, .adv_w = 78, .box_w = 3, .box_h = 9, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 210, .adv_w = 123, .box_w = 6, .box_h = 6, .ofs_x = 1, .ofs_y = 2},
    {.bitmap_index = 215, .adv_w = 156, .box_w = 8, .box_h = 6, .ofs_x = 1, .ofs_y = 2},
    {.bitmap_index = 221, .adv_w = 121, .box_w = 6, .box_h = 6, .ofs_x = 1, .ofs_y = 2},
    {.bitmap_index = 226, .adv_w = 121, .box_w = 6, .box_h = 11, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 235, .adv_w = 242, .box_w = 13, .box_h = 13, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 257, .adv_w = 165, .box_w = 10, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 270, .adv_w = 148, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 280, .adv_w = 171, .box_w = 9, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 292, .adv_w = 163, .box_w = 9, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 304, .adv_w = 121, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 312, .adv_w = 123, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 321, .adv_w = 171, .box_w = 10, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 334, .adv_w = 164, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 344, .adv_w = 66, .box_w = 2, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 347, .adv_w = 129, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 355, .adv_w = 156, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 365, .adv_w = 107, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 373, .adv_w = 206, .box_w = 11, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 387, .adv_w = 168, .box_w = 9, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 399, .adv_w = 176, .box_w = 10, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 412, .adv_w = 140, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 421, .adv_w = 177, .box_w = 10, .box_h = 12, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 436, .adv_w = 146, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 445, .adv_w = 138, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 454, .adv_w = 132, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 464, .adv_w = 158, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 474, .adv_w = 164, .box_w = 10, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 487, .adv_w = 236, .box_w = 14, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 505, .adv_w = 160, .box_w = 10, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 518, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 528, .adv_w = 134, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 537, .adv_w = 114, .box_w = 4, .box_h = 16, .ofs_x = 2, .ofs_y = -3},
    {.bitmap_index = 545, .adv_w = 180, .box_w = 6, .box_h = 16, .ofs_x = 3, .ofs_y = -3},
    {.bitmap_index = 557, .adv_w = 114, .box_w = 4, .box_h = 16, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 565, .adv_w = 159, .box_w = 10, .box_h = 8, .ofs_x = 0, .ofs_y = 2},
    {.bitmap_index = 575, .adv_w = 175, .box_w = 9, .box_h = 2, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 578, .adv_w = 65, .box_w = 3, .box_h = 4, .ofs_x = 1, .ofs_y = 8},
    {.bitmap_index = 580, .adv_w = 152, .box_w = 8, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 588, .adv_w = 152, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 598, .adv_w = 136, .box_w = 7, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 605, .adv_w = 152, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 615, .adv_w = 138, .box_w = 8, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 623, .adv_w = 81, .box_w = 5, .box_h = 11, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 630, .adv_w = 152, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = -4},
    {.bitmap_index = 642, .adv_w = 151, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 652, .adv_w = 66, .box_w = 2, .box_h = 11, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 655, .adv_w = 66, .box_w = 4, .box_h = 15, .ofs_x = 0, .ofs_y = -4},
    {.bitmap_index = 663, .adv_w = 138, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 672, .adv_w = 66, .box_w = 2, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 675, .adv_w = 237, .box_w = 14, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 689, .adv_w = 151, .box_w = 8, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 697, .adv_w = 143, .box_w = 8, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 705, .adv_w = 152, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = -4},
    {.bitmap_index = 717, .adv_w = 152, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = -4},
    {.bitmap_index = 729, .adv_w = 96, .box_w = 5, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 734, .adv_w = 125, .box_w = 6, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 740, .adv_w = 91, .box_w = 5, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 747, .adv_w = 151, .box_w = 8, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 755, .adv_w = 140, .box_w = 9, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 764, .adv_w = 194, .box_w = 12, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 776, .adv_w = 132, .box_w = 8, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 784, .adv_w = 142, .box_w = 9, .box_h = 12, .ofs_x = 0, .ofs_y = -4},
    {.bitmap_index = 798, .adv_w = 111, .box_w = 6, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 804, .adv_w = 112, .box_w = 5, .box_h = 16, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 814, .adv_w = 65, .box_w = 2, .box_h = 13, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 818, .adv_w = 112, .box_w = 6, .box_h = 16, .ofs_x = 0, .ofs_y = -3},
    {.bitmap_index = 830, .adv_w = 142, .box_w = 9, .box_h = 3, .ofs_x = 0, .ofs_y = 3}
};

/*---------------------
 *  CHARACTER MAPPING
 *--------------------*/



/*Collect the unicode lists and glyph_id offsets*/
static const lv_font_fmt_txt_cmap_t cmaps[] =
{
    {
        .range_start = 32, .range_length = 95, .glyph_id_start = 1,
        .unicode_list = NULL, .glyph_id_ofs_list = NULL, .list_length = 0, .type = LV_FONT_FMT_TXT_CMAP_FORMAT0_TINY
    }
};



/*--------------------
 *  ALL CUSTOM DATA
 *--------------------*/

#if LVGL_VERSION_MAJOR == 8
/*Store all the custom data of the font*/
static  lv_font_fmt_txt_glyph_cache_t cache;
#endif

#if LVGL_VERSION_MAJOR >= 8
static const lv_font_fmt_txt_dsc_t font_dsc = {
#else
static lv_font_fmt_txt_dsc_t font_dsc = {
#endif
    .glyph_bitmap = glyph_bitmap,
    .glyph_dsc = glyph_dsc,
    .cmaps = cmaps,
    .kern_dsc = NULL,
    .kern_scale = 0,
    .cmap_num = 1,
    .bpp = 1,
    .kern_classes = 0,
    .bitmap_format = 0,
#if LVGL_VERSION_MAJOR == 8
    .cache = &cache
#endif
};



/*-----------------
 *  PUBLIC FONT
 *----------------*/

/*Initialize a public general font descriptor*/
#if LVGL_VERSION_MAJOR >= 8
const lv_font_t ui_font_settingopt = {
#else
lv_font_t ui_font_settingopt = {
#endif
    .get_glyph_dsc = lv_font_get_glyph_dsc_fmt_txt,    /*Function pointer to get glyph's data*/
    .get_glyph_bitmap = lv_font_get_bitmap_fmt_txt,    /*Function pointer to get glyph's bitmap*/
    .line_height = 17,          /*The maximum line height required by the font*/
    .base_line = 4,             /*Baseline measured from the bottom of the line*/
#if !(LVGL_VERSION_MAJOR == 6 && LVGL_VERSION_MINOR == 0)
    .subpx = LV_FONT_SUBPX_NONE,
#endif
#if LV_VERSION_CHECK(7, 4, 0) || LVGL_VERSION_MAJOR >= 8
    .underline_position = -1,
    .underline_thickness = 1,
#endif
    .dsc = &font_dsc,          /*The custom font data. Will be accessed by `get_glyph_bitmap/dsc` */
#if LV_VERSION_CHECK(8, 2, 0) || LVGL_VERSION_MAJOR >= 9
    .fallback = NULL,
#endif
    .user_data = NULL,
};



#endif /*#if UI_FONT_SETTINGOPT*/

