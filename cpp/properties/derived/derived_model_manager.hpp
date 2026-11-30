#pragma once

#include <string>
#include <vector>
#include "properties/derived/tangential_stress_2/tangential_stress_2_model_manager.hpp"
#include "properties/derived/tangential_stress_1/tangential_stress_1_model_manager.hpp"
#include "properties/derived/radial_stress/radial_stress_model_manager.hpp"
#include "properties/derived/von_mises_stress/von_mises_stress_model_manager.hpp"
#include "properties/derived/max_principal_stress/max_principal_stress_model_manager.hpp"
#include "properties/derived/fission_gas_production_rate/fission_gas_production_rate_model_manager.hpp"
#include "properties/derived/average_volumetric_fission_rate/average_volumetric_fission_rate_model_manager.hpp"
#include "properties/derived/region_volume/region_volume_model_manager.hpp"
#include "properties/derived/volumetric_power/volumetric_power_model_manager.hpp"
#include "properties/derived/volumetric_nuclide_birth_rate/volumetric_nuclide_birth_rate_model_manager.hpp"

namespace trimuse
{

class DerivedModelManager
{
public:
    DerivedModelManager();
    void register_models();
    void assign(const std::string& name, int attribute, const std::string& model_name, const ModelParameterMap& parameters);
    StateValue evaluate(const std::string& name, const PropertiesStatePoint& point) const;
    const std::vector<RequiredState>& required_states(const std::string& name, const std::string& model_name) const;

private:
    TangentialStress2ModelManager tangential_stress_2_model_manager_;
    TangentialStress1ModelManager tangential_stress_1_model_manager_;
    RadialStressModelManager radial_stress_model_manager_;
    VonMisesStressModelManager von_mises_stress_model_manager_;
    MaxPrincipalStressModelManager max_principal_stress_model_manager_;
    RegionVolumeModelManager region_volume_model_manager_;
    VolumetricPowerModelManager volumetric_power_model_manager_;
    AverageVolumetricFissionRateModelManager average_volumetric_fission_rate_model_manager_;
    FissionGasProductionRateModelManager fission_gas_production_rate_model_manager_;
    VolumetricNuclideBirthRateModelManager volumetric_nuclide_birth_rate_model_manager_;
};

}
