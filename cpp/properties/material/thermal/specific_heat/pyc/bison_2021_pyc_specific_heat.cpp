#include "properties/material/thermal/specific_heat/pyc/bison_2021_pyc_specific_heat.hpp"

namespace trimuse
{

Bison2021PycSpecificHeat::Bison2021PycSpecificHeat(const ModelParameterMap&)
{
}

double Bison2021PycSpecificHeat::evaluate(const PropertiesStatePoint&) const
{
    return 720.0;
}

}
