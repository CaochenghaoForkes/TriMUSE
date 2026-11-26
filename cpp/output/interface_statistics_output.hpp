#pragma once

#include <fstream>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "common/scalar_face_reconstruction.hpp"
#include "output/domain_statistics_output.hpp"

namespace trimuse
{

class InterfaceStatisticsOutput // 将域求积点标量重构到材料界面，按界面及相邻区域分别输出统计值
{
public:
    InterfaceStatisticsOutput(FemSystem& fem, PropertiesSystem& properties, ScalarFaceReconstruction& reconstruction, const std::string& name, const std::vector<std::string>& processes, const std::string& directory, const OutputLocationNames& region_names, const OutputLocationNames& interface_names);
    static std::unordered_map<std::string, std::unique_ptr<InterfaceStatisticsOutput>> initialize(FemSystem& fem, PropertiesSystem& properties, ScalarFaceReconstruction& reconstruction, const DomainStatisticsRequests& requests, const std::string& output_directory, const OutputLocationNames& region_names, const OutputLocationNames& interface_names);
    void save(int cycle, double time, double time_step);

private:
    struct FaceSide
    {
        int face; // 原网格中的面片编号，用于取得映射矩阵和面积分权重
        int side; // 这个面片的第 0 或第 1 侧
        int element; // 这一侧紧邻的域单元编号，用于判断该侧是否有属性数据
    };
    struct Column
    {
        std::string name; // 列名，例如 ipyc_sic.ipyc
        std::vector<FaceSide> faces; // 整个 IPyC–SiC 界面中，属于 IPyC 一侧的所有面片记录
    };

    FemSystem& fem_;
    PropertiesSystem& properties_;
    ScalarFaceReconstruction& reconstruction_;
    std::string name_;
    std::map<std::pair<int, int>, Column> columns_; // {界面物理组编号,相邻区域编号} -> 该侧的全部面片
    std::map<std::string, std::ofstream> files_;
};

}
