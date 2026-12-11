#pragma once

namespace UIMenu
{
    void InitializeFonts();
    bool IsOpen();
    void Toggle();
    void SetOpen(bool open);
    bool IsWaitingForKeyBind();
    void OnKeyBindCaptured(int vkCode);
    const char* GetKeyName(int vkCode);
    void Render();
}
