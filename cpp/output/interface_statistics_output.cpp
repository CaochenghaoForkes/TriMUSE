#include "output/interface_statistics_output.hpp"
#include "common/value_reduction.hpp"
#include "properties/properties_system.hpp"

#include <filesystem>
#include <iomanip>

namespace trimuse
{

InterfaceStatisticsOutput::InterfaceStatisticsOutput(FemSystem& fem, PropertiesSystem& properties, ScalarFaceReconstruction& reconstruction, const std::string& name, const std::vector<std::string>& processes, const std::string& directory, const OutputLocationNames& region_names, const OutputLocationNames& interface_names)
    :
    fem_(fem),
    properties_(properties),
    reconstruction_(reconstruction),
    name_(name)
{
    properties_.require_property(name_);
    for (const auto& interface : fem_.mesh_data().interfaces())
    {
        for (int side = 0; side < 2; ++side)
        {
            const auto& adjacent = interface.sides[side];
            auto& column = columns_[{interface.boundary_attribute, adjacent.region_attribute}];
            column.name = interface_names.at(interface.boundary_attribute) + "." + region_names.at(adjacent.region_attribute);
            column.faces.push_back({interface.face, side, adjacent.element});
        }
    }
    std::filesystem::create_directories(directory);
    for (const auto& process : processes)
    {
        auto& file = files_[process];
        file.open(std::filesystem::path(directory) / (name + "." + process + ".csv"));
        file << std::setprecision(16) << "cycle,time,time_step";
        for (const auto& [key, column] : columns_)
        {
            file << ',' << column.name;
        }
        file << '\n';
    }
}

std::unordered_map<std::string, std::unique_ptr<InterfaceStatisticsOutput>> InterfaceStatisticsOutput::initialize(FemSystem& fem, PropertiesSystem& properties, ScalarFaceReconstruction& reconstruction, const DomainStatisticsRequests& requests, const std::string& output_directory, const OutputLocationNames& region_names, const OutputLocationNames& interface_names)
{
    std::unordered_map<std::string, std::unique_ptr<InterfaceStatisticsOutput>> outputs;
    const auto directory = std::filesystem::path(output_directory) / "scalar_properties";
    for (const auto& [name, processes] : requests)
    {
        outputs[name] = std::make_unique<InterfaceStatisticsOutput>(fem, properties, reconstruction, name, processes, directory.string(), region_names, interface_names);
    }
    return outputs;
}

void InterfaceStatisticsOutput::save(int cycle, double time, double time_step)
{
    const auto& data = properties_.field_data().domain_integration_point_values;
    const auto& samples = data.at(name_);
    const auto& face_weights = properties_.field_data().face_integration_point_values.at("precomputed.initial_face_quadrature_weight");
    for (auto& [process, file] : files_)
    {
        file << cycle << ',' << time << ',' << time_step;
    }
    for (const auto& [key, column] : columns_)
    {
        std::vector<double> values, weights;
        const int order = properties_.reconstruction_order(name_, key.second);
        for (const auto& face : column.faces)
        {
            if (samples.empty() || !samples[fem_.domain_quadrature_offset(face.element)])
            {
                continue; // 未配置属性的区域侧保持缺失，不当作零值参与统计
            }
            const auto mapped = reconstruction_.evaluate(samples, face.face, face.side, order);
            const auto offset = fem_.face_quadrature_offset(face.face);
            for (std::size_t q = 0; q < mapped.size(); ++q)
            {
                values.push_back(mapped[q]);
                weights.push_back(std::get<double>(face_weights[offset + q].value()));
            }
        }
        for (auto& [process, file] : files_)
        {
            file << ',';
            if (!values.empty())
            {
                file << (process == "interface_maximum" ? maximum(values) : process == "interface_minimum" ? minimum(values) : weighted_average(values, weights));
            }
        }
    }
    for (auto& [process, file] : files_)
    {
        file << std::endl;
    }
}

}
