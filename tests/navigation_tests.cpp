// Build/run with tests/run.ps1. Includes production navigation helpers.
#include "../src/MvView/main.cpp"
#include <iostream>

using namespace mvview;

int main() {
    int failed = 0, checks = 0;
    auto check = [&](bool ok, const char* name) {
        ++checks;
        if (!ok) { std::cerr << "FAIL: " << name << "\n"; ++failed; }
    };
    const std::vector<std::wstring> paths{L"C:\\media\\first.JPG", L"C:\\media\\notes.txt",
        L"C:\\media\\clip.mp4", L"C:\\media\\last.mp3"};
    check(AdjacentMediaPath(paths, paths[0], 1) == paths[2], "skip unsupported files");
    check(AdjacentMediaPath(paths, paths[2], -1) == paths[0], "previous media");
    check(AdjacentMediaPath(paths, L"c:\\MEDIA\\FIRST.jpg", 1) == paths[2], "case insensitive current path");
    check(AdjacentMediaPath(paths, paths[0], -1).empty(), "stop at first");
    check(AdjacentMediaPath(paths, paths[3], 1).empty(), "stop at last");
    check(AdjacentMediaPath(paths, L"missing.mp4", 1).empty(), "missing current item");
    check(AdjacentMediaPath({}, paths[0], 1).empty(), "empty folder");
    check(AdjacentMediaPath({paths[0]}, paths[0], 1).empty(), "single media");
    check(AdjacentMediaPath(paths, paths[0], 0).empty(), "no direction");
    int remainder = 0;
    check(AccumulateWheelSteps(remainder, 30) == 0 && remainder == 30, "partial wheel delta");
    check(AccumulateWheelSteps(remainder, 90) == 1 && remainder == 0, "accumulated right/up notch");
    check(AccumulateWheelSteps(remainder, -240) == -2 && remainder == 0, "left/down multiple notches");
    check(AccumulateWheelSteps(remainder, -60) == 0 && remainder == -60, "negative partial");
    check(AccumulateWheelSteps(remainder, 60) == 0 && remainder == 0, "opposite partial cancellation");
    check(StepPreviewResolution(720, 1) == 1080, "wheel up to 1080p");
    check(StepPreviewResolution(1080, 1) == 1280, "wheel up to 1280p");
    check(StepPreviewResolution(1280, 1) == 1600, "wheel up to 1600p");
    check(StepPreviewResolution(1600, 1) == 1600, "maximum resolution");
    check(StepPreviewResolution(1080, -1) == 720, "wheel down to 720p");
    check(StepPreviewResolution(180, -1) == 180, "minimum resolution");
    Settings settings;
    check(settings.multiConfirmDelayMs == 1500, "default multi-selection confirmation delay");
    check(Settings::ReadInt(L"{}", L"multiConfirmDelayMs", settings.multiConfirmDelayMs) == 1500,
        "older settings retain the default confirmation delay");
    settings.multiConfirmDelayMs = Settings::ReadInt(L"{\"multiConfirmDelayMs\": 2250}", L"multiConfirmDelayMs", 1500);
    settings.Clamp();
    check(settings.multiConfirmDelayMs == 2250 && settings.hoverPreviewDelayMs == 1500,
        "multi-selection confirmation delay is independent of hover delay");
    settings.multiConfirmDelayMs = -1; settings.Clamp();
    check(settings.multiConfirmDelayMs == 0, "zero confirmation delay allowed");
    settings.multiConfirmDelayMs = 5001; settings.Clamp();
    check(settings.multiConfirmDelayMs == 5000, "confirmation delay upper limit");
    for (int value : kPreviewResolutions) {
        settings.previewResolutionP = value; settings.Clamp();
        check(settings.previewResolutionP == value, "settings retains supported resolution");
    }
    settings.previewResolutionP = 999; settings.Clamp();
    check(settings.previewResolutionP == 360, "invalid resolution default");
    RECT fitted = FitPreviewRectToWorkArea(RECT{100,100,2964,1780}, RECT{0,0,1920,1040});
    check(fitted.left >= 8 && fitted.top >= 8 && fitted.right <= 1912 && fitted.bottom <= 1032,
        "oversized preview fits work area");
    RECT negative = FitPreviewRectToWorkArea(RECT{-4000,-1000,-1000,700}, RECT{-1920,-200,0,880});
    check(negative.left >= -1912 && negative.top >= -192 && negative.right <= -8 && negative.bottom <= 872,
        "negative monitor coordinates");
    RECT fittedSmall = FitPreviewRectToWorkArea(RECT{100,100,760,530}, RECT{0,0,1920,1040});
    check(fittedSmall.left == 100 && fittedSmall.top == 100 && fittedSmall.right == 760 && fittedSmall.bottom == 530,
        "small preview unchanged");
    unsigned char rawPixels[24]{1,2,3,0,4,5,6,0,99,99,99,99,7,8,9,0,10,11,12,0,99,99,99,99};
    char keyWidth[]="w", keyHeight[]="h", keyStride[]="stride", keyFormat[]="format", keyData[]="data";
    char bgrFormat[]="bgr0", wrongFormat[]="rgba";
    char* keys[]{keyWidth,keyHeight,keyStride,keyFormat,keyData};
    mpv_byte_array bytes{rawPixels,sizeof(rawPixels)};
    mpv_node values[5]{};
    values[0].format=MPV_FORMAT_INT64; values[0].u.int64=2;
    values[1].format=MPV_FORMAT_INT64; values[1].u.int64=2;
    values[2].format=MPV_FORMAT_INT64; values[2].u.int64=12;
    values[3].format=MPV_FORMAT_STRING; values[3].u.string=bgrFormat;
    values[4].format=MPV_FORMAT_BYTE_ARRAY; values[4].u.ba=&bytes;
    mpv_node_list list{5,values,keys};
    mpv_node screenshot{}; screenshot.format=MPV_FORMAT_NODE_MAP; screenshot.u.list=&list;
    CapturedFrame frame;
    check(DecodeCapturedFrame(screenshot,frame), "decode libmpv screenshot map");
    check(frame.width==2 && frame.height==2 && frame.pixels.size()==16, "packed screenshot dimensions");
    check(frame.pixels[0]==1 && frame.pixels[8]==7 && frame.pixels[14]==12, "strip row padding without flipping image");
    const auto bitmapInfo=FrameBitmapInfo(frame);
    check(bitmapInfo.bmiHeader.biWidth==2 && bitmapInfo.bmiHeader.biHeight==-2 && bitmapInfo.bmiHeader.biBitCount==32,
        "clipboard DIB header and top-down orientation");
    check(bitmapInfo.bmiHeader.biSizeImage==16 && bitmapInfo.bmiHeader.biCompression==BI_RGB, "clipboard DIB image size");
    bytes.size=15;
    check(!DecodeCapturedFrame(screenshot,frame) && frame.pixels.empty(), "reject truncated screenshot");
    bytes.size=sizeof(rawPixels); values[2].u.int64=4;
    check(!DecodeCapturedFrame(screenshot,frame), "reject short stride");
    values[2].u.int64=12; values[3].u.string=wrongFormat;
    check(!DecodeCapturedFrame(screenshot,frame), "reject unsupported pixel format");
    values[3].u.string=bgrFormat; values[0].u.int64=0;
    check(!DecodeCapturedFrame(screenshot,frame), "reject zero width");
    values[0].u.int64=2; bytes.data=nullptr;
    check(!DecodeCapturedFrame(screenshot,frame), "reject absent image bytes");
    bytes.data=rawPixels; screenshot.format=MPV_FORMAT_NONE;
    check(!DecodeCapturedFrame(screenshot,frame), "reject invalid screenshot node");
    check(IsDoublePreviewClick(true,1000,1400,POINT{20,20},POINT{21,21},500,4,4), "double-click within system interval");
    check(!IsDoublePreviewClick(false,1000,1100,POINT{20,20},POINT{20,20},500,4,4), "single-click state required");
    check(!IsDoublePreviewClick(true,1000,1501,POINT{20,20},POINT{20,20},500,4,4), "late second click remains single");
    check(!IsDoublePreviewClick(true,1000,1100,POINT{20,20},POINT{24,20},500,4,4), "separate click positions");
    RECT tipHost{10,38,650,398}, tipProgress{72,414,506,424};
    const RECT middleTip=CopyTipRect(tipHost,tipProgress,0.5,224,176);
    check(middleTip.left==177 && middleTip.bottom==398, "Tips aligns above current progress position");
    const RECT firstTip=CopyTipRect(tipHost,tipProgress,0.0,224,176);
    const RECT lastTip=CopyTipRect(tipHost,tipProgress,1.0,224,176);
    check(firstTip.left==10 && lastTip.right<=650, "Tips remains inside preview at timeline ends");
    const RECT tinyTip=CopyTipRect(RECT{0,0,100,80},RECT{10,90,80,100},2.0,224,176);
    check(tinyTip.left==0 && tinyTip.top==0 && tinyTip.right==100 && tinyTip.bottom==80, "Tips fits small previews");
    PreviewWindow hiddenPreview;
    const bool created=hiddenPreview.Create(GetModuleHandleW(nullptr),&settings);
    check(created, "hidden preview window creation");
    std::pair<HWND,HWND> noticeSearch{hiddenPreview.Hwnd(),nullptr};
    EnumThreadWindows(GetCurrentThreadId(), [](HWND window, LPARAM context)->BOOL {
        auto& result=*reinterpret_cast<std::pair<HWND,HWND>*>(context);
        wchar_t name[128]{}; GetClassNameW(window,name,128);
        if (GetWindow(window,GW_OWNER)==result.first && !wcscmp(name,L"MvView.CopyNotice")) result.second=window;
        return TRUE;
    }, reinterpret_cast<LPARAM>(&noticeSearch));
    check(noticeSearch.second!=nullptr, "owned popup Tips creation without child-layered dependency");
    check(noticeSearch.second && (GetWindowLongPtrW(noticeSearch.second,GWL_EXSTYLE)&WS_EX_NOACTIVATE) &&
        !IsWindowVisible(noticeSearch.second), "Tips starts hidden and cannot activate");
    hiddenPreview.Destroy();
    std::cout << (failed ? "FAILED" : "PASS") << ": " << checks << " navigation/wheel/resolution/capture checks\n";
    return failed ? 1 : 0;
}
