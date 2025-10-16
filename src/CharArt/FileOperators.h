//
// Created by 26798 on 2025/10/2.
//

#ifndef FILEOPERATORS_H
#define FILEOPERATORS_H


#include <vector>
#include <string>

bool saveToClipboard(const std::vector<std::string>& content);

bool saveToPng(const std::string& path, const std::vector<std::string>& content);


#endif //FILEOPERATORS_H
