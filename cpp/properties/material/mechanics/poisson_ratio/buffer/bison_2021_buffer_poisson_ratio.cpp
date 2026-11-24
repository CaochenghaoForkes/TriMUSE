#include "properties/material/mechanics/poisson_ratio/buffer/bison_2021_buffer_poisson_ratio.hpp"

namespace trimuse
{

Bison2021BufferPoissonRatio::Bison2021BufferPoissonRatio(const ModelParameterMap&)
{
}

VectorValue Bison2021BufferPoissonRatio::evaluate(const PropertiesStatePoint&) const
{
    return {0.33, 0.33};
}

}
