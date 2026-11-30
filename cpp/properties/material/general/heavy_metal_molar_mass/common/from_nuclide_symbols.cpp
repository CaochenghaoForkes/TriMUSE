#include "properties/material/general/heavy_metal_molar_mass/common/from_nuclide_symbols.hpp"
#include "properties/common/heavy_metal_nuclide.hpp"

namespace trimuse
{

HeavyMetalMolarMassFromNuclideSymbols::HeavyMetalMolarMassFromNuclideSymbols(const ModelParameterMap&)
{
}

double HeavyMetalMolarMassFromNuclideSymbols::evaluate(const PropertiesStatePoint& point) const
{
    const auto& symbols = std::get<std::vector<std::string>>(point.values.at("material.general.initial_nuclide_symbols"));
    const auto& fractions = point.vector("material.general.initial_nuclide_mass_fractions");
    double heavy_metal_mass = 0.0, heavy_metal_amount = 0.0;
    for (std::size_t index = 0; index < symbols.size(); ++index)
    {
        if (is_heavy_metal_nuclide(symbols[index]))
        {
            heavy_metal_mass += fractions[index]; // sum w
            heavy_metal_amount += fractions[index] / heavy_metal_nuclide_molar_mass(symbols[index]); // sum (w/M)
        }
    }
    return heavy_metal_mass / heavy_metal_amount; // M_HM = Σ_HM wi / Σ_HM(wi/Mi)，氧、碳等不计入重金属部分
}

}
