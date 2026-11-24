#include "properties/material/thermal/conductivity/pyc/bison_2021_pyc_conductivity.hpp"

namespace trimuse
{

Bison2021PycConductivity::Bison2021PycConductivity(const ModelParameterMap&)
{
}

double Bison2021PycConductivity::evaluate(const PropertiesStatePoint&) const
{
    return 4.0;
}

}
