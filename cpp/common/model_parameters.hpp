#pragma once

#include <string>
#include <unordered_map>
#include <variant>
#include <vector>

namespace trimuse
{

using ModelParameterValue = std::variant<double, std::vector<double>, std::string, std::vector<std::string>>; // 模型参数值: 数值、数值数组、文本或文本数组
using ModelParameterMap = std::unordered_map<std::string, ModelParameterValue>; // 模型参数字典 参数名称 -> 参数值

}
