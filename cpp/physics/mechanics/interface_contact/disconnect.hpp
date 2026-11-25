#pragma once

#include "physics/mechanics/interface_contact/mechanics_interface_contact_model.hpp"

namespace trimuse
{

class MechanicsDisconnect final : public MechanicsInterfaceContactModel
{
public:
    explicit MechanicsDisconnect(const ModelParameterMap& parameters);
    void assemble(const InterfaceContext& context, DofConstraints& constraints) const override;
};

}
