#include "properties/material/mechanics/poisson_ratio/pyc/bison_2021_pyc_poisson_ratio.hpp"

namespace trimuse
{

Bison2021PycPoissonRatio::Bison2021PycPoissonRatio(const ModelParameterMap&)
{
}

VectorValue Bison2021PycPoissonRatio::evaluate(const PropertiesStatePoint&) const
{
    return {0.33, 0.33};
}

}
