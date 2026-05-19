#include <iostream>
#include <windows.h>
#include <windowsx.h> 

HWND hwnd;
bool apres = false, dpres = false;

void UpdateStrafeKeys(int direction) {
    if (direction == -1) {
        if (dpres) {
            INPUT input = { INPUT_KEYBOARD }; input.ki.wVk = 'D'; input.ki.dwFlags = KEYEVENTF_KEYUP;
            SendInput(1, &input, sizeof(INPUT));
            dpres = false;
        }
        if (!apres) {
            INPUT input = { INPUT_KEYBOARD }; input.ki.wVk = 'A'; input.ki.dwFlags = 0;
            SendInput(1, &input, sizeof(INPUT));
            apres = true;
        }
    }
    else if (direction == 1) {
        if (apres) {
            INPUT input = { INPUT_KEYBOARD }; input.ki.wVk = 'A'; input.ki.dwFlags = KEYEVENTF_KEYUP;
            SendInput(1, &input, sizeof(INPUT));
            apres = false;
        }
        if (!dpres) {
            INPUT input = { INPUT_KEYBOARD }; input.ki.wVk = 'D'; input.ki.dwFlags = 0;
            SendInput(1, &input, sizeof(INPUT));
            dpres = true;
        }
    }
    else {
        if (apres) {
            INPUT input = { INPUT_KEYBOARD }; input.ki.wVk = 'A'; input.ki.dwFlags = KEYEVENTF_KEYUP;
            SendInput(1, &input, sizeof(INPUT));
            apres = false;
        }
        if (dpres) {
            INPUT input = { INPUT_KEYBOARD }; input.ki.wVk = 'D'; input.ki.dwFlags = KEYEVENTF_KEYUP;
            SendInput(1, &input, sizeof(INPUT));
            dpres = false;
        }
    }
}

void InitRawInput() {
    WNDCLASS wc = {};
    wc.lpfnWndProc = [](HWND h, UINT msg, WPARAM w, LPARAM l) -> LRESULT {
        if (msg == WM_INPUT) {
            UINT size = 0;
            GetRawInputData((HRAWINPUT)l, RID_INPUT, NULL, &size, sizeof(RAWINPUTHEADER));
            BYTE* buf = new BYTE[size];
            GetRawInputData((HRAWINPUT)l, RID_INPUT, buf, &size, sizeof(RAWINPUTHEADER));
            RAWINPUT* raw = (RAWINPUT*)buf;

            if (raw->header.dwType == RIM_TYPEMOUSE) {
                LONG dx = raw->data.mouse.lLastX;

                if (GetAsyncKeyState(VK_SPACE) & 0x8000) {
                    int abs_delta = abs(dx);

                    if (abs_delta > 1) {
                        if (dx < 0) {
                            std::cout << "left    \r";
                            UpdateStrafeKeys(-1);
                        }
                        else if (dx > 0) {
                            std::cout << "right   \r";
                            UpdateStrafeKeys(1);
                        }
                    }
                    else if (abs_delta >= 100) {
                        UpdateStrafeKeys(0);
                    }
                }
                else {
                    if (apres || dpres) UpdateStrafeKeys(0);
                }
            }
            delete[] buf;
        }
        return DefWindowProc(h, msg, w, l);
        };

    wc.hInstance = GetModuleHandle(NULL);
    wc.lpszClassName = L"RawWnd";
    RegisterClass(&wc);
    hwnd = CreateWindow(L"RawWnd", L"", 0, 0, 0, 0, 0, HWND_MESSAGE, NULL, GetModuleHandle(NULL), NULL);

    RAWINPUTDEVICE rid = { 0x01, 0x02, RIDEV_INPUTSINK, hwnd };
    RegisterRawInputDevices(&rid, 1, sizeof(rid));
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    SetPriorityClass(GetCurrentProcess(), REALTIME_PRIORITY_CLASS);
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_TIME_CRITICAL);

    InitRawInput();
    std::cout << "[Raw Input Стрийфер] Успешно запущен в событийной модели.\n";
    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}
