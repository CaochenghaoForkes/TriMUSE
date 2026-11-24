#include "properties/material/mechanics/poisson_ratio/sic/bison_2021_sic_poisson_ratio.hpp"

namespace trimuse
{

Bison2021SicPoissonRatio::Bison2021SicPoissonRatio(const ModelParameterMap&)
{
}

VectorValue Bison2021SicPoissonRatio::evaluate(const PropertiesStatePoint&) const
{
    return {0.13, 0.13};
}

}
