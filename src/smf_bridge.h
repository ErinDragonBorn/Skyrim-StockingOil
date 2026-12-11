#pragma once

namespace SMFBridge
{
    bool Register();
    bool IsAvailable();
    bool IsScannerActive();
    void ToggleFloatingWindow();
    void SetFloatingWindowOpen(bool open);
    bool IsFloatingWindowOpen();
    bool IsWaitingForKeyBind();
}
