#include <gccore.h>
#include <wiiuse/wpad.h>
#include <ogc/pad.h>
#include <cstdio>

static void *xfb = nullptr;
static GXRModeObj *rmode = nullptr;

int main(int argc, char **argv)
{
    VIDEO_Init();
    WPAD_Init();
    PAD_Init();

    rmode = VIDEO_GetPreferredMode(nullptr);
    xfb = MEM_K0_TO_K1(SYS_AllocateFramebuffer(rmode));

    console_init(xfb, 20, 20, rmode->fbWidth, rmode->xfbHeight,
                 rmode->fbWidth * VI_DISPLAY_PIX_SZ);

    VIDEO_Configure(rmode);
    VIDEO_SetNextFramebuffer(xfb);
    VIDEO_SetBlack(FALSE);
    VIDEO_Flush();
    VIDEO_WaitVSync();
    if (rmode->viTVMode & VI_NON_INTERLACE)
        VIDEO_WaitVSync();

    printf("\x1b[2;0H");
    printf("WII WORLD 0.1.0\n");
    printf("------------------------------\n");
    printf("Low-poly sandbox prototype\n\n");
    printf("Milestone 1: Wii startup test\n");
    printf("Wii Remote: press HOME to exit.\n");

    while (true)
    {
        WPAD_ScanPads();
        PAD_ScanPads();

        if (WPAD_ButtonsDown(0) & WPAD_BUTTON_HOME)
            break;

        VIDEO_WaitVSync();
    }

    return 0;
}
