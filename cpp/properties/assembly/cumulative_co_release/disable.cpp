#include "properties/assembly/cumulative_co_release/disable.hpp"

namespace trimuse
{

DisabledCoRelease::DisabledCoRelease(const ModelParameterMap&)
{
}

double DisabledCoRelease::evaluate(const PropertiesStatePoint&) const
{
    return 0.0; // 忽略 CO，向内压模型提供零累计释放量
}

}
