#pragma once

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "common/model_registry.hpp"
#include "properties/properties_state_point.hpp"

namespace trimuse
{

class InitialNuclideMassFractionsModel
{
public:
    virtual ~InitialNuclideMassFractionsModel();
    virtual StateValue evaluate(const PropertiesStatePoint& point) const = 0;
};

class InitialNuclideMassFractionsModelManager
{
public:
    void register_models();
    void assign(int region_attribute, const std::string& model_name, const ModelParameterMap& parameters);
    StateValue evaluate(const PropertiesStatePoint& point) const;
    const std::vector<RequiredState>& required_states(const std::string& model_name) const;

private:
    ModelRegistry<InitialNuclideMassFractionsModel> registry_;
    std::unordered_map<int, std::unique_ptr<InitialNuclideMassFractionsModel>> region_model_map_;
};

}
