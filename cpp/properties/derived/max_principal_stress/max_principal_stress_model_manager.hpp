#pragma once

#include <memory>
#include <string>
#include <unordered_map>

#include "common/model_registry.hpp"
#include "properties/properties_state_point.hpp"

namespace trimuse
{

class MaxPrincipalStressModel
{
public:
    virtual ~MaxPrincipalStressModel();
    virtual double evaluate(const PropertiesStatePoint& point) const = 0;
};

class MaxPrincipalStressModelManager
{
public:
    void register_models();
    void assign(int attribute, const std::string& model_name, const ModelParameterMap& parameters);
    double evaluate(const PropertiesStatePoint& point) const;
    const std::vector<RequiredState>& required_states(const std::string& model_name) const;

private:
    ModelRegistry<MaxPrincipalStressModel> registry_;
    std::unordered_map<int, std::unique_ptr<MaxPrincipalStressModel>> region_model_map_;
};

}
