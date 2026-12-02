#include "lvgl.h"

#if !LV_FONT_MONTSERRAT_36
/* The Editor's prebuilt library omits this font. Build only its descriptor and data. */
#undef LV_FONT_MONTSERRAT_36
#define LV_FONT_MONTSERRAT_36 1
#include LUMIA_MONTSERRAT_SOURCE
#endif
