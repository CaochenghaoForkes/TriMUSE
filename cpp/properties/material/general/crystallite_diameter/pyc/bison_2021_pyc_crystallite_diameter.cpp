#include "properties/material/general/crystallite_diameter/pyc/bison_2021_pyc_crystallite_diameter.hpp"

namespace trimuse
{

Bison2021PycCrystalliteDiameter::Bison2021PycCrystalliteDiameter(const ModelParameterMap&)
{
}

double Bison2021PycCrystalliteDiameter::evaluate(const PropertiesStatePoint&) const
{
    return 3.0e-9;
}

}
