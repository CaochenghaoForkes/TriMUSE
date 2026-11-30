#pragma once

#include <string>

namespace trimuse
{

bool is_heavy_metal_nuclide(const std::string& name); // 本程序重金属范围为 Th 至 Lr，核素名采用 U235 形式
double heavy_metal_nuclide_molar_mass(const std::string& name); // kg/mol，NIST 核素质量表值

}
