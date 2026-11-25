#include "properties/material/general/porosity/buffer/default_buffer_porosity.hpp"

namespace trimuse
{

DefaultBufferPorosity::DefaultBufferPorosity(const ModelParameterMap&)
{
}

double DefaultBufferPorosity::evaluate(const PropertiesStatePoint&) const
{
    return 1.0 - 1000.0 / 2200.0; // 总孔隙率份额，固定以无孔隙 PyC 密度 2200 kg/m³ 为基准
}

}
