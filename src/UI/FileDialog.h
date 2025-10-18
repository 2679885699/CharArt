//
// Created by 26798 on 2025/10/18.
//

#ifndef FILEDIALOG_H
#define FILEDIALOG_H


#include <string>
#include <filesystem>
#include <utility>
#include <vector>
#include <functional>
#include <algorithm>
#include "imgui.h"

class FileDialog {
public:
    using OnConfirmCallback = std::function<void(const std::string&)>;

    enum class FileItemType {
        File,
        Directory
    };

    struct FileItem {
        std::string name;
        std::filesystem::path path;
        FileItemType type{};
    };

    explicit FileDialog(std::string title, const ImVec2 &size = ImVec2(0, 0), bool isSelectDirectory = false,
                        const std::string& filter = "所有文件 (*.*)|*.*"):
        m_title(std::move(title)),
        m_isSelectDirectory(isSelectDirectory),
        m_currentPath(std::filesystem::current_path()),
        m_size(size) {
        parseFilter(filter);
    }

    ~FileDialog() {
        for (const char* name : m_filterNames) {
            delete[] name;
        }
    }

    void setOnConfirmCallback(const OnConfirmCallback& callback) { m_onConfirmCallback = callback; }

    void open() {
        m_isOpen = true;
        m_currentPath = std::filesystem::current_path();
        m_selectedPath.clear();
        m_currentPathStr = m_currentPath.string();
        m_selectedNameStr.clear();
        refreshFileItems();
    }

    void close() { m_isOpen = false; }

    void render();

private:
    // 解析过滤规则（格式："显示名|过滤符|显示名|过滤符..."）
    void parseFilter(const std::string& filter);

    void refreshFileItems();

    bool isFileMatchFilter(const std::filesystem::path& path);

    void renderPathNavigation();

    void renderFilterSelector();

    void renderFileList();

    void renderBottomControls();

private:
    std::string m_title;
    bool m_isSelectDirectory{false};
    bool m_isOpen{false};
    std::filesystem::path m_currentPath;
    std::filesystem::path m_selectedPath;
    std::string m_currentPathStr;
    std::string m_selectedNameStr;
    std::vector<FileItem> m_fileItems;

    std::vector<const char*> m_filterNames;
    std::vector<std::string> m_filterPatterns;
    int m_currentFilterIndex{0};

    ImVec2 m_size{};
    OnConfirmCallback m_onConfirmCallback;
};


#endif //FILEDIALOG_H
