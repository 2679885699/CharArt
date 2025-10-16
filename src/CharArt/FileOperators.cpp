//
// Created by 26798 on 2025/10/2.
//

#include <sstream>
#ifdef _WIN32
#include <windows.h>
#elif defined(__linux__)
#include <cstdio>
#include <cstdlib>
#elif defined(__APPLE__)
#include <cstdio>
#include <cstdlib>
#endif
#include "FileOperators.h"

static std::string joinStrings(const std::vector<std::string>& strings) {
    std::stringstream ss;
    for (size_t i = 0; i < strings.size(); ++i) {
        ss << strings[i];
        if (i != strings.size() - 1) {
            ss << "\n";
        }
    }
    return ss.str();
}

bool saveToClipboard(const std::vector<std::string>& content) {
    std::string combined = joinStrings(content);

#ifdef _WIN32
    // Windows 实现
    if (!OpenClipboard(nullptr)) {
        return false;
    }

    // 清空剪贴板
    if (!EmptyClipboard()) {
        CloseClipboard();
        return false;
    }

    // 分配全局内存
    size_t size = (combined.size() + 1) * sizeof(TCHAR);
    HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, size);
    if (hMem == nullptr) {
        CloseClipboard();
        return false;
    }

    // 复制数据到全局内存
    auto* pMem = static_cast<TCHAR*>(GlobalLock(hMem));
    if (pMem != nullptr) {
#ifdef UNICODE
        MultiByteToWideChar(CP_UTF8, 0, combined.c_str(), -1, pMem, size / sizeof(TCHAR));
#else
        strcpy_s(pMem, size, combined.c_str());
#endif
        GlobalUnlock(hMem);

        // 设置剪贴板数据
        if (SetClipboardData(CF_TEXT, hMem) == nullptr) {
            GlobalFree(hMem);
            CloseClipboard();
            return false;
        }
    } else {
        GlobalFree(hMem);
        CloseClipboard();
        return false;
    }

    CloseClipboard();
    return true;

#elif defined(__linux__)
    // Linux 实现（依赖 xclip 工具）
    std::string cmd = "echo \"";
    // 转义双引号和反斜杠
    for (char c : combined) {
        if (c == '"' || c == '\\') {
            cmd += '\\';
        }
        cmd += c;
    }
    cmd += "\" | xclip -selection clipboard";

    return system(cmd.c_str()) == 0;

#elif defined(__APPLE__)
    // macOS 实现（依赖 pbcopy 工具）
    std::string cmd = "echo \"";
    // 转义双引号和反斜杠
    for (char c : combined) {
        if (c == '"' || c == '\\') {
            cmd += '\\';
        }
        cmd += c;
    }
    cmd += "\" | pbcopy";

    return system(cmd.c_str()) == 0;

#else
    // 不支持的平台
    return false;
#endif
}

bool saveToPng(const std::string& path, const std::vector<std::string>& content) {

}
