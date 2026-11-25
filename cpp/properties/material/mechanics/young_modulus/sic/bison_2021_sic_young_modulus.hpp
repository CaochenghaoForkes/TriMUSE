#pragma once

#include "properties/material/mechanics/young_modulus/young_modulus_model_manager.hpp"

namespace trimuse
{

class Bison2021SicYoungModulus final : public YoungModulusModel
{
public:
    explicit Bison2021SicYoungModulus(const ModelParameterMap& parameters);
    VectorValue evaluate(const PropertiesStatePoint& point) const override;
};

}
