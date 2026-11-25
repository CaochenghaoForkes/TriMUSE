#include "properties/material/general/porosity/pyc/default_pyc_porosity.hpp"

namespace trimuse
{

DefaultPycPorosity::DefaultPycPorosity(const ModelParameterMap&)
{
}

double DefaultPycPorosity::evaluate(const PropertiesStatePoint&) const
{
    return 1.0 - 1900.0 / 2200.0; // 总孔隙率份额，固定以无孔隙 PyC 密度 2200 kg/m³ 为基准
}

}
