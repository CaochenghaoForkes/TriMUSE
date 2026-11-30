#include "properties/material/general/initial_heavy_metal_inventory/from_density_composition.hpp"
#include "properties/common/heavy_metal_nuclide.hpp"

namespace trimuse
{

InitialHeavyMetalInventoryFromDensityComposition::InitialHeavyMetalInventoryFromDensityComposition(const ModelParameterMap&)
{
}

StateValue InitialHeavyMetalInventoryFromDensityComposition::evaluate(const PropertiesStatePoint& point) const
{
    if (point.previous_value)
    {
        return *point.previous_value; // 初次结果被接受后，初始盘存不随密度变化
    }
    const auto& density = point.domain_values("material.general.mass_density");
    const auto& weights = point.domain_values("precomputed.initial_domain_quadrature_weight");
    double initial_mass = 0.0;
    for (std::size_t index : point.region_point_indices())
    {
        initial_mass += std::get<double>(density[index].value()) * std::get<double>(weights[index].value()); // m₀ = Σq ρq wq，均匀密度时为 ρ₀V₀
    }
    const auto& symbols = std::get<std::vector<std::string>>(point.values.at("material.general.initial_nuclide_symbols"));
    const auto& fractions = point.vector("material.general.initial_nuclide_mass_fractions");
    double heavy_metal_amount_per_mass = 0.0;
    for (std::size_t index = 0; index < symbols.size(); ++index)
    {
        if (is_heavy_metal_nuclide(symbols[index]))
        {
            heavy_metal_amount_per_mass += fractions[index] / heavy_metal_nuclide_molar_mass(symbols[index]); // mol/kg 材料，仅累加重金属核素
        }
    }
    return initial_mass * heavy_metal_amount_per_mass; // mol，区域初始重金属盘存
}

}
