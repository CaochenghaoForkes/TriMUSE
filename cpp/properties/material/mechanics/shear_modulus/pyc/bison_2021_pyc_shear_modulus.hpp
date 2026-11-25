#pragma once

#include "properties/material/mechanics/shear_modulus/shear_modulus_model_manager.hpp"

namespace trimuse
{

class Bison2021PycShearModulus final : public ShearModulusModel
{
public:
    explicit Bison2021PycShearModulus(const ModelParameterMap&);
    double evaluate(const PropertiesStatePoint& state_point) const override;
};

}
