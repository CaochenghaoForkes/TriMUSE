#include "properties/material/mechanics/creep_poisson_ratio/bison_2021.hpp"

namespace trimuse
{

Bison2021CreepPoissonRatio::Bison2021CreepPoissonRatio(const ModelParameterMap&)
{
}

double Bison2021CreepPoissonRatio::evaluate(const PropertiesStatePoint& point) const
{
    return 0.5;
}

}
