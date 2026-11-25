#include "physics/mechanics/interface_contact/disconnect.hpp"

namespace trimuse
{

MechanicsDisconnect::MechanicsDisconnect(const ModelParameterMap&)
{
}

void MechanicsDisconnect::assemble(const InterfaceContext&, DofConstraints&) const // 不建立两侧位移连接，压力载荷由独立的界面压力项处理
{
}

}
