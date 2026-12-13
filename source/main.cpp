#include <gccore.h>
#include <wiiuse/wpad.h>
#include <ogc/pad.h>
#include <ogc/gx.h>
#include <ogc/gu.h>
#include <cstdio>

static void *xfb = nullptr;
static GXRModeObj *rmode = nullptr;

// GX requires a valid, 32-byte-aligned command FIFO buffer.
static u8 gx_fifo[256 * 1024] ATTRIBUTE_ALIGN(32);

static void drawQuad(const guVector &a, const guVector &b,
                     const guVector &c, const guVector &d,
                     u8 red, u8 green, u8 blue)
{
    GX_Begin(GX_QUADS, GX_VTXFMT0, 4);

    GX_Position3f32(a.x, a.y, a.z);
    GX_Color4u8(red, green, blue, 255);
    GX_Position3f32(b.x, b.y, b.z);
    GX_Color4u8(red, green, blue, 255);
    GX_Position3f32(c.x, c.y, c.z);
    GX_Color4u8(red, green, blue, 255);
    GX_Position3f32(d.x, d.y, d.z);
    GX_Color4u8(red, green, blue, 255);

    GX_End();
}

static void drawGround()
{
    const guVector a = {-4.0f, 0.0f, -4.0f};
    const guVector b = { 4.0f, 0.0f, -4.0f};
    const guVector c = { 4.0f, 0.0f,  4.0f};
    const guVector d = {-4.0f, 0.0f,  4.0f};
    drawQuad(a, b, c, d, 72, 155, 91);
}

static void drawPlayer()
{
    const float x = 0.0f;
    const float y = 0.65f;
    const float z = 0.0f;
    const float h = 0.65f;
    const float s = 0.38f;

    const guVector p000 = {x-s, y-h, z-s};
    const guVector p001 = {x-s, y-h, z+s};
    const guVector p010 = {x-s, y+h, z-s};
    const guVector p011 = {x-s, y+h, z+s};
    const guVector p100 = {x+s, y-h, z-s};
    const guVector p101 = {x+s, y-h, z+s};
    const guVector p110 = {x+s, y+h, z-s};
    const guVector p111 = {x+s, y+h, z+s};

    drawQuad(p001, p101, p111, p011, 70, 145, 230);
    drawQuad(p100, p000, p010, p110, 45, 105, 195);
    drawQuad(p000, p001, p011, p010, 55, 125, 215);
    drawQuad(p101, p100, p110, p111, 35, 85, 175);
    drawQuad(p010, p011, p111, p110, 110, 180, 250);
    drawQuad(p000, p100, p101, p001, 30, 75, 155);
}

static void initGX()
{
    GX_Init(gx_fifo, sizeof(gx_fifo));

    GX_SetViewport(0.0f, 0.0f, (f32)rmode->fbWidth,
                   (f32)rmode->efbHeight, 0.0f, 1.0f);
    GX_SetScissor(0, 0, rmode->fbWidth, rmode->efbHeight);
    GX_SetDispCopySrc(0, 0, rmode->fbWidth, rmode->efbHeight);
    GX_SetDispCopyDst(rmode->fbWidth, rmode->xfbHeight);
    GX_SetDispCopyYScale(GX_GetYScaleFactor(rmode->efbHeight,
                                            rmode->xfbHeight));
    // Enable GX edge anti-aliasing while retaining the mode's sample pattern.
    GX_SetCopyFilter(GX_TRUE, rmode->sample_pattern, GX_TRUE,
                     rmode->vfilter);
    GX_SetPixelFmt(GX_PF_RGB8_Z24, GX_ZC_LINEAR);
    GX_SetCopyClear((GXColor){18, 28, 48, 255}, 0x00ffffff);

    GX_SetCullMode(GX_CULL_NONE);
    // Draw ground first and player afterward; disable depth testing for this prototype
    // so an uncleared EFB depth buffer cannot hide the player cube.
    GX_SetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GX_SetColorUpdate(GX_TRUE);
    GX_SetAlphaUpdate(GX_TRUE);
    GX_SetNumChans(1);
    GX_SetChanCtrl(GX_COLOR0A0, GX_DISABLE, GX_SRC_REG, GX_SRC_VTX,
                   0, GX_DF_NONE, GX_AF_NONE);
    GX_SetNumTexGens(0);
    GX_SetNumTevStages(1);
    GX_SetTevOrder(GX_TEVSTAGE0, GX_TEXCOORDNULL, GX_TEXMAP_NULL,
                   GX_COLOR0A0);
    GX_SetTevOp(GX_TEVSTAGE0, GX_PASSCLR);

    GX_ClearVtxDesc();
    GX_SetVtxDesc(GX_VA_POS, GX_DIRECT);
    GX_SetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GX_SetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GX_SetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
}

static void renderScene()
{
    Mtx view;
    Mtx44 projection;
    guVector camera = {4.2f, 3.0f, 6.0f};
    guVector target = {0.0f, 0.55f, 0.0f};
    guVector up = {0.0f, 1.0f, 0.0f};

    guPerspective(projection, 50.0f,
                  (f32)rmode->fbWidth / (f32)rmode->efbHeight,
                  0.1f, 100.0f);
    GX_LoadProjectionMtx(projection, GX_PERSPECTIVE);

    guLookAt(view, &camera, &up, &target);
    GX_LoadPosMtxImm(view, GX_PNMTX0);
    GX_SetCurrentMtx(GX_PNMTX0);

    GX_InvVtxCache();
    GX_InvalidateTexAll();

    drawGround();
    drawPlayer();

    GX_DrawDone();
    GX_CopyDisp(xfb, GX_TRUE);
    VIDEO_SetNextFramebuffer(xfb);
    VIDEO_Flush();
    VIDEO_WaitVSync();
}

int main(int argc, char **argv)
{
    VIDEO_Init();
    WPAD_Init();
    PAD_Init();

    rmode = VIDEO_GetPreferredMode(nullptr);
    xfb = MEM_K0_TO_K1(SYS_AllocateFramebuffer(rmode));

    VIDEO_Configure(rmode);
    VIDEO_SetNextFramebuffer(xfb);
    VIDEO_SetBlack(FALSE);
    VIDEO_Flush();
    VIDEO_WaitVSync();
    if (rmode->viTVMode & VI_NON_INTERLACE)
        VIDEO_WaitVSync();

    initGX();

    while (true)
    {
        WPAD_ScanPads();
        PAD_ScanPads();

        renderScene();

        if (WPAD_ButtonsDown(0) & WPAD_BUTTON_HOME)
            break;
    }

    VIDEO_SetBlack(TRUE);
    VIDEO_Flush();
    return 0;
}
