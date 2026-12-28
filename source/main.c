#include <gccore.h>
#include <wiiuse/wpad.h>
#include <ogc/system.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static GXRModeObj *rmode;
static void *xfb = NULL;
static int selected = 0;
static int page = 0; /* 0 home, 1 search, 2 tools, 3 favorites */
static const char *items[] = {"Find a Recipe", "Kitchen Tools", "My Favorites"};

static void draw(void) {
    VIDEO_ClearFrameBuffer(rmode, xfb, COLOR_BLACK);
    printf("\x1b[2J\x1b[H");
    printf("\x1b[2;4H==============================================================\n");
    printf("\x1b[4;15H BETTY CROCKER COOKBOOK\n");
    printf("\x1b[5;4H==============================================================\n\n");
    if (page == 0) {
        printf("\x1b[9;10HThe Betty Crocker Cookbook\n");
        printf("\x1b[11;10HGood food. Good times.\n\n");
        for (int i=0;i<3;i++) printf("\x1b[%d;12H%s %s\n", 14+i*2, i==selected?">":" ", items[i]);
        printf("\x1b[23;5HUP/DOWN: Select     A: Open     HOME: Exit\n");
    } else if (page == 1) {
        printf("\x1b[9;8H FIND A RECIPE\n\n");
        printf("\x1b[12;5HOnline recipe search will be connected in the next porting stage.\n");
        printf("\x1b[14;5HThe original prototype's search depends on its Python web server,\n");
        printf("\x1b[15;5Hwhich cannot run directly on the Wii.\n\n");
        printf("\x1b[23;5HB: Back     HOME: Exit\n");
    } else if (page == 2) {
        printf("\x1b[9;8H KITCHEN TOOLS\n\n");
        printf("\x1b[12;5HMeasurement Equivalents\n");
        printf("\x1b[14;5HIngredient Substitutions\n");
        printf("\x1b[16;5HConversions\n\n");
        printf("\x1b[19;5HReference data from the browser prototype is included in /data.\n");
        printf("\x1b[23;5HB: Back     HOME: Exit\n");
    } else {
        printf("\x1b[9;8H MY FAVORITES\n\n");
        printf("\x1b[12;5HFavorites storage will be added with the native data layer.\n\n");
        printf("\x1b[23;5HB: Back     HOME: Exit\n");
    }
    VIDEO_Flush();
    VIDEO_WaitVSync();
}

int main(void) {
    VIDEO_Init();
    WPAD_Init();
    rmode = VIDEO_GetPreferredMode(NULL);
    xfb = MEM_K0_TO_K1(SYS_AllocateFramebuffer(rmode));
    console_init(xfb, 20, 20, rmode->fbWidth, rmode->xfbHeight, rmode->fbWidth * VI_DISPLAY_PIX_SZ);
    VIDEO_Configure(rmode);
    VIDEO_SetNextFramebuffer(xfb);
    VIDEO_SetBlack(FALSE);
    VIDEO_Flush();
    VIDEO_WaitVSync();
    if (rmode->viTVMode & VI_NON_INTERLACE) VIDEO_WaitVSync();

    while (1) {
        WPAD_ScanPads();
        u32 down = WPAD_ButtonsDown(0);
        if (down & WPAD_BUTTON_HOME) break;
        if (page == 0) {
            if (down & WPAD_BUTTON_UP) selected = (selected + 2) % 3;
            if (down & WPAD_BUTTON_DOWN) selected = (selected + 1) % 3;
            if (down & WPAD_BUTTON_A) page = selected + 1;
        } else if (down & WPAD_BUTTON_B) {
            page = 0;
        }
        draw();
    }
    return 0;
}
