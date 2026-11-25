#pragma once

#include <string>
#include <vector>

#include "properties/material/mechanics/young_modulus/young_modulus_model_manager.hpp"
#include "properties/material/mechanics/poisson_ratio/poisson_ratio_model_manager.hpp"
#include "properties/material/mechanics/shear_modulus/shear_modulus_model_manager.hpp"
#include "properties/material/mechanics/elasticity_tensor/elasticity_tensor_model_manager.hpp"
#include "properties/material/mechanics/thermal_expansion_coef/thermal_expansion_coef_model_manager.hpp"
#include "properties/material/mechanics/solid_fission_swelling/solid_fission_swelling_model_manager.hpp"
#include "properties/material/mechanics/fission_swelling/fission_swelling_model_manager.hpp"
#include "properties/material/mechanics/irradiation_induced_strain/irradiation_induced_strain_model_manager.hpp"
#include "properties/material/mechanics/gaseous_fission_swelling/gaseous_fission_swelling_model_manager.hpp"
#include "properties/material/mechanics/creep_poisson_ratio/creep_poisson_ratio_model_manager.hpp"
#include "properties/material/mechanics/irradiation_creep_rate/irradiation_creep_rate_model_manager.hpp"
#include "properties/material/mechanics/irradiation_creep_strain/irradiation_creep_strain_model_manager.hpp"

namespace trimuse
{

class MechanicsModelManager
{
public:
    void register_models();
    void assign(int region_attribute, const std::string& property_name, const std::string& model_name, const ModelParameterMap& parameters);
    StateValue evaluate(const std::string& property_name, const PropertiesStatePoint& state_point) const;
    const std::vector<RequiredState>& required_states(const std::string& property_name, const std::string& model_name) const;

private:
    YoungModulusModelManager young_modulus_model_manager_;
    PoissonRatioModelManager poisson_ratio_model_manager_;
    ShearModulusModelManager shear_modulus_model_manager_;
    ElasticityTensorModelManager elasticity_tensor_model_manager_;
    ThermalExpansionCoefModelManager thermal_expansion_coef_model_manager_;
    GaseousFissionSwellingModelManager gaseous_fission_swelling_model_manager_;
    SolidFissionSwellingModelManager solid_fission_swelling_model_manager_;
    FissionSwellingModelManager fission_swelling_model_manager_;
    CreepPoissonRatioModelManager creep_poisson_ratio_model_manager_;
    IrradiationCreepRateModelManager irradiation_creep_rate_model_manager_;
    IrradiationCreepStrainModelManager irradiation_creep_strain_model_manager_;
    IrradiationInducedStrainModelManager irradiation_induced_strain_model_manager_;
};

}
