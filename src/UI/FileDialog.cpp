//
// Created by 26798 on 2025/10/18.
//

#include <cstring>
#include <iostream>
#include "FileDialog.h"
#include "misc/cpp/imgui_stdlib.h"

void FileDialog::render() {
    if (!m_isOpen) return;

    // 设置弹窗位置和大小
    ImGui::SetNextWindowSize(m_size, ImGuiCond_Appearing);
    ImVec2 center = ImGui::GetMainViewport()->GetCenter();
    ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));

    ImGui::OpenPopup(m_title.c_str());

    // 开始绘制弹窗
    if (ImGui::BeginPopupModal(m_title.c_str(), &m_isOpen, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_Modal)) {
        // 1. 路径导航栏
        renderPathNavigation();

        ImGui::Separator();

        // 2. 文件过滤选择器
        if (!m_isSelectDirectory) {
            renderFilterSelector();
            ImGui::Separator();
        }

        // 3. 文件列表区域
        renderFileList();

        ImGui::Separator();

        // 4. 底部操作区（路径输入框+按钮）
        renderBottomControls();

        ImGui::EndPopup();
    }
}

void FileDialog::parseFilter(const std::string& filter) {
    m_filterNames.clear();
    m_filterPatterns.clear();

    std::vector<std::string> parts;
    size_t pos = 0;
    while (pos < filter.size()) {
        size_t pipe = filter.find('|', pos);
        if (pipe == std::string::npos) break;
        parts.push_back(filter.substr(pos, pipe - pos));
        pos = pipe + 1;
    }
    if (pos < filter.size()) parts.push_back(filter.substr(pos));

    // 按"显示名|过滤符"成对解析
    for (size_t i = 0; i + 1 < parts.size(); i += 2) {
        const char* filterName = new char[parts[i].size() + 1];
        std::strcpy(const_cast<char*>(filterName), parts[i].c_str());
        m_filterNames.push_back(filterName);
        m_filterPatterns.push_back(parts[i + 1]);
    }
    if (m_filterNames.empty()) {
        m_filterNames.emplace_back("All (*.*)");
        m_filterPatterns.emplace_back("*.*");
    }
    m_currentFilterIndex = 0;
}

void FileDialog::refreshFileItems() {
    m_fileItems.clear();
    try {
        // 添加"上一级"目录（如果不是根目录）
        if (m_currentPath != m_currentPath.root_path()) {
            m_fileItems.push_back({"..", m_currentPath.parent_path(), FileItemType::Directory});
        }

        // 遍历当前目录
        for (const auto& entry : std::filesystem::directory_iterator(m_currentPath)) {
            FileItem item;
            item.path = entry.path();
            item.name = item.path.filename().string();

            if (entry.is_directory()) {
                item.type = FileItemType::Directory;
                m_fileItems.push_back(item); // 文件夹优先显示
            } else if (!m_isSelectDirectory && isFileMatchFilter(item.path)) {
                item.type = FileItemType::File;
                m_fileItems.push_back(item);
            }
        }

        // 排序：文件夹在前，名称按字母排序
        std::sort(m_fileItems.begin(), m_fileItems.end(),
                  [](const FileItem& a, const FileItem& b) {
                      if (a.type != b.type) return a.type < b.type;
                      return a.name < b.name;
                  });
    } catch (const std::exception& e) {
        std::cout << "refreshFileItems: " << e.what() << std::endl;
        // 处理目录访问错误（如无权限）
        m_fileItems.clear();
    }
}

bool FileDialog::isFileMatchFilter(const std::filesystem::path& path) {
    const std::string& pattern = m_filterPatterns[m_currentFilterIndex];
    if (pattern == "*.*") return true;

    // 解析过滤模式（如"*.png;*.jpg"）
    std::vector<std::string> exts;
    size_t pos = 0;
    while (pos < pattern.size()) {
        size_t semicolon = pattern.find(';', pos);
        if (semicolon == std::string::npos) {
            exts.push_back(pattern.substr(pos));
            break;
        }
        exts.push_back(pattern.substr(pos, semicolon - pos));
        pos = semicolon + 1;
    }

    // 检查文件扩展名是否匹配
    std::string ext = path.extension().string();
    return std::ranges::any_of(exts, [&](const std::string& e) {
        return e == "*" || (e.size() > 1 && e[0] == '*' && e.substr(1) == ext);
    });
}

void FileDialog::renderPathNavigation() {
    ImGui::Text("Current Path:");
    ImGui::SameLine();
    ImGui::PushItemWidth(-1);
    if (ImGui::InputText("##CurrentPath", &m_currentPathStr)) {
        try {
            std::filesystem::path newPath(m_currentPathStr);
            if (std::filesystem::is_directory(newPath)) {
                m_currentPath = newPath;
                refreshFileItems();
            }
        } catch (const std::exception& e) {
            std::cout << "renderPathNavigation: " << e.what() << std::endl;
        }
    }
    ImGui::PopItemWidth();
    m_currentPathStr = m_currentPath.string();
}

void FileDialog::renderFilterSelector() {
    if (ImGui::Combo("File type", &m_currentFilterIndex, m_filterNames.data(), static_cast<int>(m_filterNames.size()))) {
        refreshFileItems(); // 切换过滤规则时刷新列表
    }
}

void FileDialog::renderFileList() {
    ImGui::BeginChild("##FileList", ImVec2(0, -60), true); // 预留底部按钮空间

    // 列表头部
    ImGui::Columns(2);
    ImGui::SetColumnWidth(0, 400); // 文件名列宽度
    ImGui::Text("Name");
    ImGui::NextColumn();
    ImGui::Text("Type");
    ImGui::NextColumn();
    ImGui::Separator();

    // 绘制文件条目
    for (const auto& item : m_fileItems) {
        // 选中状态
        bool isSelected = (m_selectedPath == item.path);
        if (isSelected) {
            ImGui::PushStyleColor(ImGuiCol_Header, ImGui::GetStyle().Colors[ImGuiCol_ButtonActive]);
        }

        // 点击条目处理
        if (ImGui::Selectable(item.name.c_str(), isSelected, ImGuiSelectableFlags_SpanAllColumns)) {
            m_selectedPath = item.path;
            if (item.type == FileItemType::File) {
                m_selectedNameStr = item.name;
            }
        }

        // 双击目录进入
        if (item.type == FileItemType::Directory && ImGui::IsMouseDoubleClicked(0) && ImGui::IsItemHovered()) {
            m_currentPath = item.path;
            refreshFileItems();
            m_selectedPath.clear();
            if (isSelected) {
                ImGui::PopStyleColor();
            }
            break;
        }

        if (isSelected) {
            ImGui::PopStyleColor();
        }

        // 类型列
        ImGui::NextColumn();
        ImGui::Text(item.type == FileItemType::Directory ? "Directory" : "File");
        ImGui::NextColumn();
    }

    ImGui::Columns(1);
    ImGui::EndChild();
}

void FileDialog::renderBottomControls() {
    ImGui::Text("Select:");
    ImGui::SameLine();
    ImGui::PushItemWidth(-1);
    if (ImGui::InputText("##FileName", &m_selectedNameStr)) {
        m_selectedPath = m_currentPath / m_selectedNameStr;
    }
    ImGui::PopItemWidth();

    // 按钮区
    ImGui::SetCursorPosX(ImGui::GetWindowWidth() - 240); // 右对齐
    if (ImGui::Button("Cancel", ImVec2(100, 0))) {
        close();
    }
    ImGui::SameLine();
    if (ImGui::Button("Confirm", ImVec2(120, 0))) {
        if (!m_selectedPath.empty() || !m_currentPath.empty()) {
            if (m_onConfirmCallback) {
                m_onConfirmCallback(m_selectedPath.empty() ? m_currentPath.string() : m_selectedPath.string());
            }
            close();
        }
    }
}
