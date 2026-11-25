#include "common/required_state.hpp"

namespace trimuse
{

RequiredState::RequiredState(const char* name, bool reference, bool previous)
    :
    RequiredState(std::string(name), reference, previous)
{
}

RequiredState::RequiredState(const std::string& name, bool reference, bool previous)
    :
    name(name),
    previous(previous),
    reference(reference)
{
}

bool RequiredState::operator==(const std::string& other) const
{
    return name == other;
}

}
