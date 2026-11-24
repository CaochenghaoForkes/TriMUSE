#include "properties/material/thermal/specific_heat/buffer/bison_2021_buffer_specific_heat.hpp"

namespace trimuse
{

Bison2021BufferSpecificHeat::Bison2021BufferSpecificHeat(const ModelParameterMap&)
{
}

double Bison2021BufferSpecificHeat::evaluate(const PropertiesStatePoint&) const
{
    return 720.0;
}

}
