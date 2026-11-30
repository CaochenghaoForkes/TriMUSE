#include "properties/properties_system.hpp"
#include "properties/precomputed/precomputed_manager.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>
#include <type_traits>

namespace trimuse
{

const std::vector<PropertiesSystem::PropertyInfo> PropertiesSystem::properties_raw_ = {
    {"temperature", PropertyType::Field, PropertyScope::DomainIntegrationPoint, "[K]"}, // K，温度场的域积分点采样
    {"concentration", PropertyType::Field, PropertyScope::DomainIntegrationPoint, "[mol]/[m]^3"}, // mol/m³，浓度场的域积分点采样
    {"stress", PropertyType::Field, PropertyScope::DomainIntegrationPoint, "[Pa]"}, // Pa，试探应力六分量 [11,22,33,23,13,12]
    {"precomputed.initial_region_volume", PropertyType::Precomputed, PropertyScope::Region, "[m]^3"},
    {"precomputed.initial_domain_quadrature_weight", PropertyType::Precomputed, PropertyScope::DomainIntegrationPoint, "[m]^3"}, // m³，域内求积点初始物理体积权重
    {"precomputed.initial_face_quadrature_weight", PropertyType::Precomputed, PropertyScope::FaceIntegrationPoint, "[m]^2"}, // m²，初始面求积点物理面积权重
    {"precomputed.geometry_center", PropertyType::Precomputed, PropertyScope::Global, "[m]"}, // m，颗粒中心坐标
    {"precomputed.thermal_expansion_reference_temperature", PropertyType::Precomputed, PropertyScope::Global, "[K]"}, // K, 来自力学卡的固定热膨胀参考温度
    {"precomputed.tensor_transform", PropertyType::Precomputed, PropertyScope::DomainIntegrationPoint, "[1]"}, // 六分量张量 local -> global 的 T
    {"precomputed.tensor_transform_inverse", PropertyType::Precomputed, PropertyScope::DomainIntegrationPoint, "[1]"}, // 六分量张量 global -> local 的 T^{-1}
    {"precomputed.gravity_acceleration", PropertyType::Precomputed, PropertyScope::Global, "[m]/[s]^2"}, // m/s²
    {"precomputed.nuclide_name", PropertyType::Precomputed, PropertyScope::Global, "[none]"}, // 核素名称, 如 Cs137
    {"precomputed.nuclide_symbol", PropertyType::Precomputed, PropertyScope::Global, "[none]"}, // 元素符号, 如 Cs
    {"precomputed.half_life", PropertyType::Precomputed, PropertyScope::Global, "[s]"}, // s, 核素半衰期
    {"precomputed.decay_constant", PropertyType::Precomputed, PropertyScope::Global, "[1]/[s]"}, // s^-1，ln(2)/half_life
    {"precomputed.initial_nuclide_symbols", PropertyType::Precomputed, PropertyScope::Region, "[none]"}, // 区域初始核素符号数组，顺序与质量份额对应
    {"precomputed.initial_nuclide_mass_fractions", PropertyType::Precomputed, PropertyScope::Region, "[1]"}, // 区域完整初始组成的核素质量份额数组
    {"external.time", PropertyType::External, PropertyScope::Global, "[s]"},
    {"external.time_step", PropertyType::External, PropertyScope::Global, "[s]"}, // s, 本次推进的时间增量
    {"external.environment_temperature", PropertyType::External, PropertyScope::Zone, "[K]"},
    {"external.environment_nuclide_concentration", PropertyType::External, PropertyScope::Zone, "[mol]/[m]^3"}, // mol/m³
    {"external.surface_nuclide_concentration", PropertyType::External, PropertyScope::Zone, "[mol]/[m]^3"}, // mol/m³, 指定表面浓度
    {"external.nuclide_flux", PropertyType::External, PropertyScope::Zone, "[mol]/[m]^2[s]"}, // mol/(m²·s), 外流为正、流入为负
    {"external.surface_temperature", PropertyType::External, PropertyScope::Zone, "[K]"}, // K, 指定表面温度
    {"external.surface_traction", PropertyType::External, PropertyScope::Zone, "[Pa]"}, // Pa, 求解坐标系中的面力分量
    {"external.surface_displacement", PropertyType::External, PropertyScope::Zone, "[m]"}, // m, 求解坐标系中的位移分量
    {"external.surface_pressure", PropertyType::External, PropertyScope::Zone, "[Pa]"}, // Pa, 正值沿表面内法向加载
    {"external.heat_flux", PropertyType::External, PropertyScope::Zone, "[W]/[m]^2"}, // W/m², 外流为正、流入为负
    {"external.power", PropertyType::External, PropertyScope::Region, "[W]"},
    {"external.energy_per_fission", PropertyType::External, PropertyScope::Global, "[J]"}, // J，每次裂变的释热能量
    {"external.nuclide_birth_rate", PropertyType::External, PropertyScope::Global, "[mol]/[s]"}, // mol/s, 全局核素产生率
    {"external.fast_neutron_flux", PropertyType::External, PropertyScope::Global, "[1]/[m]^2[s]"}, // 1/(m²·s), 全局快中子通量
    {"external.initial_heavy_metal_inventory", PropertyType::External, PropertyScope::Region, "[mol]"}, // mol，区域初始重金属物质的量
    {"external.uranium_fraction", PropertyType::External, PropertyScope::Region, "[1]"}, // 各区域占全局产生率的份额
    {"von_mises_stress", PropertyType::Derived, PropertyScope::DomainIntegrationPoint, "[Pa]", "common.from_stress"}, // Pa，von Mises 等效应力
    {"max_principal_stress", PropertyType::Derived, PropertyScope::DomainIntegrationPoint, "[Pa]", "common.from_stress"}, // Pa，第一主应力
    {"radial_stress", PropertyType::Derived, PropertyScope::DomainIntegrationPoint, "[Pa]", "common.from_stress"}, // Pa，材料局部厚度方向应力，球形颗粒中为径向应力
    {"tangential_stress_1", PropertyType::Derived, PropertyScope::DomainIntegrationPoint, "[Pa]", "common.from_stress"}, // Pa，材料第一切向应力
    {"tangential_stress_2", PropertyType::Derived, PropertyScope::DomainIntegrationPoint, "[Pa]", "common.from_stress"}, // Pa，材料第二切向应力
    {"derived.region_volume", PropertyType::Derived, PropertyScope::Region, "[m]^3"}, // m³，当前区域体积
    {"derived.heat_transfer_coef", PropertyType::Derived, PropertyScope::Zone, "[W]/[m]^2[K]"},
    {"derived.mass_transfer_coef", PropertyType::Derived, PropertyScope::Zone, "[m]/[s]"}, // m/s
    {"derived.average_volumetric_fission_rate", PropertyType::Derived, PropertyScope::Region, "[1]/[m]^3[s]"}, // 1/(m³·s)，区域平均体积裂变率
    {"derived.fission_gas_production_rate", PropertyType::Derived, PropertyScope::Region, "[mol]/[s]"}, // mol/s，区域裂变气体总产生率
    {"derived.burnup_fima_fraction", PropertyType::Derived, PropertyScope::Region, "[1]"}, // 0～1 的 FIMA 份额
    {"derived.volumetric_power", PropertyType::Derived, PropertyScope::DomainIntegrationPoint, "[W]/[m]^3"},
    {"derived.volumetric_nuclide_birth_rate", PropertyType::Derived, PropertyScope::DomainIntegrationPoint, "[mol]/[m]^3[s]"}, // mol/(m³·s)
    {"derived.irradiation_time", PropertyType::Derived, PropertyScope::Global, "[s]"}, // s，累计辐照时间
    {"derived.fast_neutron_fluence", PropertyType::Derived, PropertyScope::Global, "[1]/[m]^2"}, // 1/m², 累积快中子注量
    {"material.general.porosity", PropertyType::Material, PropertyScope::DomainIntegrationPoint, "[1]"},
    {"material.general.mass_density", PropertyType::Material, PropertyScope::DomainIntegrationPoint, "[kg]/[m]^3"},
    {"material.general.heavy_metal_molar_mass", PropertyType::Material, PropertyScope::Region, "[kg]/[mol]"}, // kg/mol，初始重金属平均摩尔质量，不含氧和碳
    {"material.general.burnup", PropertyType::Material, PropertyScope::Region, "[J]/[kg]"}, // J/kgHM，单位初始重金属质量的累计释能；1 GWd/tHM = 8.64e10 J/kgHM
    {"material.general.crystallite_diameter", PropertyType::Material, PropertyScope::Region, "[m]"}, // m，各区域的微晶直径 Lc
    {"material.general.initial_bacon_anisotropy_factor", PropertyType::Material, PropertyScope::DomainIntegrationPoint, "[1]"}, // 无量纲，初始 BAF
    {"material.general.bacon_anisotropy_factor", PropertyType::Material, PropertyScope::DomainIntegrationPoint, "[1]"}, // 无量纲，当前 BAF
    {"material.thermal.conductivity", PropertyType::Material, PropertyScope::DomainIntegrationPoint, "[W]/[m][K]"},
    {"material.thermal.specific_heat", PropertyType::Material, PropertyScope::DomainIntegrationPoint, "[J]/[kg][K]"},
    {"material.mechanics.young_modulus", PropertyType::Material, PropertyScope::DomainIntegrationPoint, "[Pa]"}, // Pa, [Er, Et]，径向、切向杨氏模量
    {"material.mechanics.poisson_ratio", PropertyType::Material, PropertyScope::DomainIntegrationPoint, "[1]"}, // 无量纲, [nu_rt, nu_tt]，径向受力的切向泊松比、切向之间的泊松比
    {"material.mechanics.shear_modulus", PropertyType::Material, PropertyScope::DomainIntegrationPoint, "[Pa]"}, // Pa, 标量 Grt；由用户在材料卡中指定模型
    {"material.mechanics.elasticity_tensor", PropertyType::Material, PropertyScope::DomainIntegrationPoint, "[Pa]", "common.from_engineering_constants"}, // Pa
    {"material.mechanics.thermal_expansion_coef", PropertyType::Material, PropertyScope::DomainIntegrationPoint, "[1]/[K]"}, // K^-1, [alpha_r, alpha_t]，径向、切向热膨胀系数
    {"material.mechanics.solid_fission_swelling", PropertyType::Material, PropertyScope::DomainIntegrationPoint, "[1]"}, // 无量纲，累计固体裂变产物体积肿胀应变
    {"material.mechanics.gaseous_fission_swelling", PropertyType::Material, PropertyScope::DomainIntegrationPoint, "[1]"}, // 无量纲，累计气体裂变产物体积肿胀应变
    {"material.mechanics.fission_swelling", PropertyType::Material, PropertyScope::DomainIntegrationPoint, "[1]"}, // 无量纲，累计固体与气体裂变产物总体积肿胀应变
    {"material.mechanics.creep_poisson_ratio", PropertyType::Material, PropertyScope::DomainIntegrationPoint, "[1]"}, // 无量纲，蠕变泊松比，与弹性泊松比分开
    {"material.mechanics.irradiation_creep_rate", PropertyType::Material, PropertyScope::DomainIntegrationPoint, "[1]/[s]"}, // s⁻¹，六分量张量蠕变应变率 [11,22,33,23,13,12]
    {"material.mechanics.irradiation_creep_strain", PropertyType::Material, PropertyScope::DomainIntegrationPoint, "[1]"}, // 无量纲，累计蠕变应变六分量 [11,22,33,23,13,12]
    {"material.mechanics.irradiation_induced_strain", PropertyType::Material, PropertyScope::DomainIntegrationPoint, "[1]"}, // 无量纲，累计径向、切向辐照线应变 [epsilon_r, epsilon_t]
    {"material.radioactivity.fission_gas_diffusion_coef", PropertyType::Material, PropertyScope::DomainIntegrationPoint, "[m]^2/[s]"}, // m²/s，晶粒尺度裂变气体扩散系数
    {"material.radioactivity.nuclide_diffusion_coef", PropertyType::Material, PropertyScope::DomainIntegrationPoint, "[m]^2/[s]"}, // m²/s
    {"assembly.homogenized_panama_opf", PropertyType::Assembly, PropertyScope::Region, "[none]"}, // 向量：[OPF, H, J, 辐照时长, 上一步平均温度]，基于区域体积平均温度
    {"assembly.local_panama_opf", PropertyType::Assembly, PropertyScope::DomainIntegrationPoint, "[none]"}, // 向量：[OPF, H, J, 辐照时长, 上一步温度]，UO₂ 的 PANAMA CO 模型
    {"assembly.cumulative_co_release", PropertyType::Assembly, PropertyScope::Region, "[mol]"}, // mol，累计释放到颗粒内部自由空间的 CO 量
    {"assembly.local_booth_fission_gas_release_state", PropertyType::Assembly, PropertyScope::DomainIntegrationPoint, "[none]"}, // 向量：[累计释放量密度, 累计产生量密度, 释放份额, z₁, …, zM]
    {"assembly.homogenized_booth_fission_gas_release_state", PropertyType::Assembly, PropertyScope::Region, "[none]"}, // 区域均匀化状态：[累计释放量密度, 累计产生量密度, 释放份额, z₁, …, zM]
    {"assembly.cumulative_fission_gas_release", PropertyType::Assembly, PropertyScope::Region, "[mol]"}, // mol，区域内累计释放的裂变气体总量
    {"assembly.internal_gas_pressure", PropertyType::Assembly, PropertyScope::Region, "[Pa]"}, // Pa，储气区域的内部气体压力
    {"assembly.interface_thermal_resistance", PropertyType::Assembly, PropertyScope::FaceIntegrationPoint, "[m]^2[K]/[W]"} // m²·K/W，面积分点热阻
};

PropertiesSystem::PropertiesSystem(const FemSystem& fem_system, const std::vector<std::string>& field_names, const ModelParameterMap& precomputed_parameters)
    :
    fem_system_(fem_system)
{
    for (PropertyInfo& property : properties_)
    {
        const auto locations = property.scope == PropertyScope::Global ? std::vector<int>{0} : (property.scope == PropertyScope::Region || property.scope == PropertyScope::DomainIntegrationPoint ? fem_system_.mesh_data().region_attributes() : fem_system_.mesh_data().boundary_attributes());
        for (int location : locations)
        {   // 为每项属性的各个有效位置创建一份 PropertyUpdateState 其中 changed_at = 0; evaluated_at = 0;
            property.updates.emplace(location, PropertyUpdateState{});
        }
        if (property.scope == PropertyScope::Global)
        {
            properties_field_data_.global_values.emplace(property.name, std::nullopt); // 初始化各 Global 属性值为 std::nullopt
        }
        else if (property.scope == PropertyScope::Region || property.scope == PropertyScope::Zone)
        {
            auto& properties = property.scope == PropertyScope::Region ? properties_field_data_.region_values : properties_field_data_.zone_values;
            const auto attributes = property.scope == PropertyScope::Region ? fem_system_.mesh_data().region_attributes() : fem_system_.mesh_data().boundary_attributes();
            auto& values = properties[property.name];
            for (const int attribute : attributes)
            {
                values.emplace(attribute, std::nullopt); // 初始化各 Region/Zone 在各个区域的属性值为 std::nullopt
            }
        }
        else if (property.scope == PropertyScope::FaceIntegrationPoint)
        {
            properties_field_data_.face_integration_point_values.emplace(property.name, PropertiesFieldData::FaceIntegrationPointValues{});
        }
        else
        {
            properties_field_data_.domain_integration_point_values.emplace(property.name, PropertiesFieldData::DomainIntegrationPointValues{}); // 初始化各 DomainIntegrationPoint 属性的域求积点数组为空
        }
    }
    PrecomputedManager::initialize_precomputed(*this, fem_system_, field_names, precomputed_parameters);
}

void PropertiesSystem::set_precomputed(const std::string& name, const ModelParameterValue& value, int region) // 写入初始化时给定的全局或区域预计算值
{
    const std::string property_name = "precomputed." + name;
    if (region == 0)
    {
        build_parameters_[name] = value;
    }
    PropertiesFieldData::CachedValue value_to_store = std::visit([](const auto& item) -> StateValue { return item; }, value);
    auto& stored = region == 0 ? properties_field_data_.global_values.at(property_name) : properties_field_data_.region_values.at(property_name).at(region);
    const bool changed = stored != value_to_store;
    stored = std::move(value_to_store);
    record_update(property_name, region, changed);
}

PropertiesSystem::PropertyInfo& PropertiesSystem::property_info(const std::string& name) // 返回该 name 对应属性的 PropertyInfo
{
    return properties_[property_index(name)];
}

const PropertiesSystem::PropertyInfo& PropertiesSystem::property_info(const std::string& name) const // 返回该 name 对应属性的 PropertyInfo
{
    return properties_[property_index(name)];
}

std::size_t PropertiesSystem::property_index(const std::string& name) const // 返回 name 对应属性在 properties_ 中的索引
{
    // std::find_if 在 [begin, end) 范围内查找第一个满足条件的元素
    // [&name]：按引用捕获外部变量 name
    // 对容器中每个 PropertyInfo 元素，判断其 name 成员是否与要找的名字相等
    const auto property = std::find_if(properties_.begin(), properties_.end(), [&name](const PropertyInfo& item) { return item.name == name; }); // 查找成功返回指向该元素的迭代器；失败则返回 end()
    return static_cast<std::size_t>(property - properties_.begin()); // 两个迭代器相减得到偏移量 (即 properties 中该 name 对应的的下标)
}

const std::vector<RequiredState>& PropertiesSystem::model_required_states(const PropertyInfo& property, const std::string& model_name) const // 返回计算 property 属性的 model_name 模型所需要的参数
{
    if (property.type == PropertyType::External)
    {
        return external_model_manager_.required_states(property.name, model_name);
    }
    if (property.type == PropertyType::Derived)
    {
        return derived_model_manager_.required_states(property.name, model_name);
    }
    if (property.type == PropertyType::Assembly)
    {
        return assembly_model_manager_.required_states(property.name, model_name);
    }
    return material_model_manager_.required_states(property.name, model_name);
}

void PropertiesSystem::assign(int attribute, const std::string& model_name, const ModelParameterMap& parameters) // 为某个属性在指定 体积域/边界域 上配置一个计算模型 并把该位置已有的“计算完成”标记清掉
{
    // 模型名固定为 namespace.model, 如 model_name = "material.thermal.conductivity.common.time_series";
    const auto model_separator = model_name.rfind('.'); // rfind('.') 从右往左找最后一个点的位置
    const auto property_end = model_separator == std::string::npos ? std::string::npos : model_name.rfind('.', model_separator - 1); // std::string::npos 是字符串查找中表示“没找到”的特殊值 如果没找到最后一个点就直接返回；rfind(字符, 起始位置) 表示从指定位置开始，向左寻找该字符，起始位置也会参与检查 如果找到了最后一个点 就从 model_separator - 1 的位置(最后一个点的前一个字符位置) 开始找倒数第二个 .
    const std::string property_name = model_name.substr(0, property_end); // 截取倒数第二个点之前的内容 如 material.thermal.conductivity
    const std::string specific_model_name = model_name.substr(property_end + 1); // 截取倒数第二个点之后点全部内容 如 common.time_series
    const PropertyInfo& property = property_info(property_name); // 查询该属性的分类信息
    ModelParameterMap model_parameters = parameters;
    for (const auto& [name, value] : build_parameters_) // 公共构造参数统一传给各类模型; 同名时以预计算值为准
    {
        model_parameters[name] = value;
    }
    if (property.type == PropertyType::External)
    {
        external_model_manager_.assign(property_name, attribute, specific_model_name, model_parameters);
    }
    else if (property.type == PropertyType::Derived)
    {
        derived_model_manager_.assign(property_name, attribute, specific_model_name, model_parameters);
    }
    else if (property.type == PropertyType::Material)
    {
        material_model_manager_.assign(attribute, property_name, specific_model_name, model_parameters);
    }
    else if (property.type == PropertyType::Assembly)
    {
        assembly_model_manager_.assign(property_name, attribute, specific_model_name, model_parameters);
    }
    else
    {
        throw std::invalid_argument("预计算属性不接受模型配置: " + property_name);
    }
    assigned_models_[property_name][attribute] = specific_model_name; // 记录模型分配关系 属性名->位置编号->模型名 如 assigned_models_["material.thermal.conductivity"][3] = "common.constant";
    const int location = property.scope == PropertyScope::Global ? 0 : attribute; // 统一用于缓存管理的位置编号 全局属性固定为 0 其他属性为使用传入的区域或边界分区编号
    computed_locations_[property_name].erase(location); // 这里配置了新模型 之前的计算结果不能再当作已经更新好的结果使用 需要重新计算
}

const std::string& PropertiesSystem::unit(const std::string& name) const
{
    return property_info(name).unit;
}

int PropertiesSystem::reconstruction_order(const std::string& name, int region) const // 用于确定属性 name 在区域 region 上，使用几阶多项式进行界面重构
{
    const auto owner = field_state_owners_.find(name); // 先检查它是不是直接登记的场或物理结果（temperature → temperature，stress → displacement等）
    if (owner != field_state_owners_.end()) // 如果找到了
    {
        return fem_system_.region_field(owner->second).finite_element_space(region).order(); // 就直接读取对应求解场在该区域的阶次
    }
    int order = 1; // 其他属性先设为一次重构 没有场依赖时，就使用这个值
    for (const auto& [field, regions] : property_info(name).field_regions) // 遍历该属性已有的场依赖记录 求解场名称 → 该属性依赖这个场的区域集合
    {
        if (regions.count(region) != 0) // 判断当前区域是否属于这条依赖 例如，导热系数可能只在某些区域依赖温度
        {
            order = std::max(order, fem_system_.region_field(field).finite_element_space(region).order()); // 读取相关求解场的阶次，并保留最大值。例如同时依赖二阶温度和三阶位移，就采用三阶重构
        }
    }
    return order;
}

bool PropertiesSystem::has_assigned_model(const std::string& name, int location) const
{
    const auto assigned = assigned_models_.find(name);
    return assigned != assigned_models_.end() && assigned->second.count(location) != 0;
}

void PropertiesSystem::require_property(const std::string& name, std::optional<FieldDataSource> source, const std::vector<int>& regions)
{
    const auto& property = property_info(name);
    if (property.type == PropertyType::Field)
    {
        if (source)
        {
            field_and_result_data_sources_.insert_or_assign(name, std::move(*source)); // 物理模块绑定当前试探场或结果数组
        }
        if (field_and_result_data_sources_.count(name) == 0 && fem_system_.has_field(name))
        {
            field_and_result_data_sources_.emplace(name, fem_system_.field_view(name)); // 尚未绑定试探场时，使用 FEM 正式场
        }
        properties_field_data_.domain_integration_point_values.at(name).resize(fem_system_.domain_quadrature_point_count());
        return;
    }
    if (property.fixed_model.empty())
    {
        return; // 普通属性由属性卡或材料卡配置
    }
    const auto locations = property.scope == PropertyScope::Global ? std::vector<int>{0} : (regions.empty() ? fem_system_.mesh_data().region_attributes() : regions);
    for (int location : locations)
    {
        if (!has_assigned_model(name, location))
        {
            assign(location, name + "." + property.fixed_model, {});
        }
    }
    for (const auto& dependency : model_required_states(property, property.fixed_model))
    {
        if (dependency.name != name)
        {
            require_property(dependency.name, std::nullopt, regions); // 同一入口安排固定依赖或登记场采样
        }
    }
}

void PropertiesSystem::sort_properties() // 建立上游到下游的有向图，并按拓扑顺序重排运行表
{
    std::vector<std::vector<std::size_t>> downstream(properties_.size()); // 创建一个与属性数量相同的列表，记录每个属性有哪些下游属性，里面保存的是属性下标 downstream[2] = {4, 6}; 表示属性 4、6 都依赖属性 2
    std::vector<std::size_t> indegrees(properties_.size(), 0); // 创建入度数组，全部初始化为 0 表示属性 i 还有多少条上游依赖没有处理完
    for (std::size_t index = 0; index < properties_.size(); ++index) // 遍历所有属性，index 是当前属性的下标
    {
        const auto& property = properties_[index]; // 取得当前属性的说明记录
        const auto assigned = assigned_models_.find(property.name); // 查找这个属性实际配置了哪些模型
        if (assigned == assigned_models_.end()) // 如果没有配置模型，就不需要为它查询模型依赖，直接处理下一个属性
        {
            continue; // 但这个属性仍然保留在排序节点中，例如预计算属性虽然没有模型，也可能是其他属性的上游
        }
        for (const auto& [location, model] : assigned->second) // 不同区域可能使用不同模型，因此要把它们需要的依赖都纳入排序
        {
            for (const auto& dependency : model_required_states(property, model)) // 取得当前模型的依赖声明，并逐项遍历
            {
                if (dependency.previous || dependency.name == property.name) // 如果依赖的是上一时间步某属性或要读取自己的历史值，都不需要等待当前步计算，因此不建立当前值依赖边
                {
                    continue; // 显式旧值和自身历史值不构成当前值依赖
                }
                downstream[property_index(dependency.name)].push_back(index); // 先取得依赖属性的下标，再将当前属性加入它的下游列表 [上游索引] -> [依赖该上游的下游的属性索引列表]
                ++indegrees[index]; // 当前属性新增一条上游依赖，因此入度加 1
            }
        }
    }
    std::vector<std::size_t> order; // 创建排序结果数组，保存排好顺序的属性下标。它同时也是待处理队列
    for (std::size_t index = 0; index < properties_.size(); ++index) // 再次遍历全部属性
    {
        if (indegrees[index] == 0) // 把没有上游依赖的属性首先加入 order 它们不需要等待其他属性，可以最先处理
        {
            order.push_back(index);
        }
    }
    for (std::size_t next = 0; next < order.size(); ++next) // 依次处理已经进入 order 的属性 注意这里每轮都会重新读取 order.size()，所以循环过程中追加进去的新属性，也会继续被处理
    {
        for (std::size_t index : downstream[order[next]]) // order[next] 是当前处理的上游属性下标，遍历它的所有下游属性的索引
        {
            if (--indegrees[index] == 0) // 当前上游已经排好，相当于下游少等待了一项依赖，所以先将下游入度减 1，再判断是否变为 0
            {
                order.push_back(index); // 如果入度变为 0，说明这个下游的全部上游都已排好，可以把它加入更新顺序
            }
        }
    }
    if (order.size() != properties_.size()) // 检查是否所有属性都成功进入排序结果
    {
        throw std::logic_error("属性当前值依赖存在环"); // 如果存在 A → B → C → A 它们会相互等待，没有任何一个能降到入度 0，因此无法全部进入 order，这里就报错
    }
    std::vector<PropertyInfo> sorted; // 创建一个临时属性表，用来按新顺序接收原来的记录
    sorted.reserve(properties_.size()); // 提前分配足够容量，避免后续不断扩容
    for (std::size_t index : order) // 按刚得到的拓扑顺序，遍历属性下标
    {
        sorted.push_back(std::move(properties_[index])); // 把原来的整条 PropertyInfo 移入新表
    }
    properties_ = std::move(sorted); // 用排好顺序的新表替换运行表。之后原有代码继续遍历 properties_，就会按照上游先、下游后的顺序工作
}

void PropertiesSystem::prepare_dependencies() // 补齐固定属性，按拓扑顺序排列运行表并传播场依赖
{
    std::unordered_set<std::string> required_properties;
    for (const auto& [name, locations] : assigned_models_)
    {
        const auto& property = property_info(name);
        for (const auto& [location, model] : locations)
        {
            for (const auto& dependency : model_required_states(property, model))
            {
                if (dependency.name != name)
                {
                    required_properties.insert(dependency.name);
                }
            }
        }
    }
    for (const auto& name : required_properties)
    {
        require_property(name);
    }
    sort_properties();
    for (PropertyInfo& property : properties_)
    {
        property.field_regions.clear(); // 清空旧依赖标记
        property.coupled_regions.clear(); // 清空旧耦合标记
    }
    for (PropertyInfo& property : properties_) // 按拓扑顺序逐项传播场依赖
    {
        const auto assigned = assigned_models_.find(property.name); // 模型分配表 属性名->区域编号->模型名
        if (assigned == assigned_models_.end())
        {
            continue; // 没有给该属性配置模型，就跳过，继续分析下一个属性
        }
        for (const auto& [region_attribute, model_name] : assigned->second) // 结构化绑定把每一项拆成 位置编号(若是 Region 属性对应的就是 region_attribute 若是 Zone 属性对应的其实是 zone_attribute )->模型名
        {
            const int location = property.scope == PropertyScope::Global ? 0 : region_attribute; // 全局属性位置用 0
            for (const auto& dependency : model_required_states(property, model_name)) // 遍历模型所需状态量
            {
                const std::string& required_name = dependency.name;
                if (dependency.previous || required_name == property.name)
                {
                    continue; // 旧时间步的值不依赖当前试探场
                }
                if (field_state_owners_.count(required_name) != 0) // 检查依赖是否为求解场或由求解场恢复的状态量
                {
                    if (property.type == PropertyType::External)
                    {
                        throw std::logic_error("External 属性不允许依赖求解场: " + property.name);
                    }
                    require_property(required_name);
                    property.field_regions[field_state_owners_.at(required_name)].insert(location); // 按所属求解场登记依赖，应力状态随 displacement 更新
                    continue;
                }
                const PropertyInfo& upstream = property_info(required_name); // 上游属性已经排在当前属性之前，其场依赖标记已准备好
                if (dependency.reference) // 当前依赖声明为完整属性引用
                {
                    for (const auto& [field_name, regions] : upstream.field_regions) // upstream.field_regions [场名:上游属性中依赖这个场的位置编号集合]
                    {
                        if (!regions.empty()) // 只要集合非空，就说明上游依赖属性有至少一个位置依赖这个场，则当前属性的当前位置也依赖这个场（因为当前属性引用了完整的上游数组）
                        {
                            property.field_regions[field_name].insert(location);
                        }
                    }
                    continue;
                }
                const int upstream_location = upstream.scope == PropertyScope::Global ? 0 : region_attribute; // 上游若是全局属性就检查位置0 否则检查与当前模型配置编号相同的位置
                for (const auto& [field_name, regions] : upstream.field_regions) // 遍历上游属性已经整理好的场依赖记录
                {
                    if (regions.count(upstream_location) != 0) // 检查: 上游属性在当前需要的位置，是否依赖这个求解场
                    {
                        property.field_regions[field_name].insert(location); // 如果是: 那么当前属性也间接依赖这个场，把标记传递过来
                    }
                }
            }
        }
    }
}

void PropertiesSystem::mark_coupled(const std::string& field_name, const std::vector<RequiredState>& property_names) // 把指定属性中依赖某个求解场的位置标记为“参与耦合更新”，并沿依赖关系向上游传递这个标记
{
    for (const auto& dependency : property_names) // 逐个处理传入的属性名 (某个场依赖的某些属性[不代表属性一定依赖场])
    {
        const std::string& name = dependency.name;
        const auto assigned = assigned_models_.find(name); // 查找该属性的模型分配记录 位置编号 -> 模型名
        if (assigned == assigned_models_.end())
        {
            continue; // 如果该属性没有配置模型，跳过它
        }
        for (const auto& assignment : assigned->second) // 遍历该属性在各位置中的配置
        {
            PropertyInfo& property = property_info(name); // 取得该属性说明记录
            const int location = property.scope == PropertyScope::Global ? 0 : assignment.first; // Global 位置为0 Zone 或 Region 直接为 assignment.first
            if (depends_on_field(name, location, field_name)) // 检查该属性在这个位置，是否直接或间接依赖指定场
            {
                property.coupled_regions[field_name].insert(location); // 将满足条件的位置纳入耦合更新
            }
        }
    }
    for (auto property = properties_.rbegin(); property != properties_.rend(); ++property) // 再次反向遍历参数表 把耦合标记传递给必要的上游属性
    {
        const auto assigned = assigned_models_.find(property->name); // 查询当前属性的模型分配记录
        if (assigned == assigned_models_.end())
        {
            continue; // 如果该属性没有配置模型，跳过它
        }
        for (const auto& [region_attribute, model_name] : assigned->second) // 遍历当前属性在每个位置配置的模型
        {
            const int location = property->scope == PropertyScope::Global ? 0 : region_attribute; // Global 位置为0 Zone 或 Region 直接为 assignment.first
            if (!coupled_with_field(property->name, location, field_name)) // 检查该属性在这个位置，是否被标记耦合指定场
            {
                continue; // 如果当前属性在该位置没有被标记为参与这个场的耦合，就不需要从这里向上游传播，直接跳过
            }
            for (const auto& dependency : model_required_states(*property, model_name)) // 取得当前模型的依赖列表，逐项检查
            {
                const std::string& required_name = dependency.name;
                if (dependency.previous || required_name == property->name) // 历史值不参与当前时刻的耦合依赖传播
                {
                    continue;
                }
                if (field_state_owners_.count(required_name) != 0)
                {
                    continue; // 状态量是依赖传播的终点，保留原状态名供后续取值
                }
                PropertyInfo& upstream = property_info(required_name); // 取得上游属性记录
                if (dependency.reference) // 当前依赖为完整属性引用
                {
                    const auto regions = upstream.field_regions.find(field_name); // 查找上游属性中，哪些位置依赖这个场
                    if (regions != upstream.field_regions.end()) // 若上游存在这个场的依赖记录
                    {
                        upstream.coupled_regions[field_name].insert(regions->second.begin(), regions->second.end()); // 就把这些位置全部加入上游的耦合位置集合
                    }
                    continue;
                }
                const int upstream_location = upstream.scope == PropertyScope::Global ? 0 : region_attribute; // 确定上游对应的位置：全局属性使用 0，其他使用相同配置编号
                if (depends_on_field(required_name, upstream_location, field_name)) // 检查这个上游属性是否也依赖当前场 (下游参与温度耦合，不代表它依赖的所有上游属性都需要随温度更新)
                {
                    upstream.coupled_regions[field_name].insert(upstream_location); // 把确实依赖当前场的上游位置，也标记为参与耦合更新
                }
            }
        }
    }
}

PropertiesStatePoint PropertiesSystem::make_state_point(PropertyScope scope, int attribute) const // 根据属性的作用范围和位置编号，创建一个 PropertiesStatePoint 状态点对象，并设置它的区域/边界分区编号
{
    PropertiesStatePoint point;
    point.region_attribute = scope == PropertyScope::Region ? attribute : 0; // 如果是区域属性，就设置区域编号；否则设为 0
    point.zone_attribute = scope == PropertyScope::Zone ? attribute : 0; // 如果是边界分区属性，就设置边界分区编号；否则设为 0
    if (scope == PropertyScope::Region)
    {
        point.region_domain_point_indices = &fem_system_.region_domain_point_indices(attribute);
    }
    return point;
}

template <typename Manager>
void PropertiesSystem::evaluate_and_store(const Manager& manager, const std::string& name, const PropertiesStatePoint& point) // 调用管理器计算某项属性，把结果存到对应位置，并标记该位置已经计算完成 (这个方法只用于 Global、Region、Zone 属性)
{
    PropertiesFieldData::CachedValue value = manager.evaluate(name, point);
    const PropertyScope scope = property_info(name).scope;
    const int location = scope == PropertyScope::Zone ? point.zone_attribute : point.region_attribute;
    auto& stored = scope == PropertyScope::Global ? properties_field_data_.global_values.at(name) : (scope == PropertyScope::Zone ? properties_field_data_.zone_values.at(name).at(location) : properties_field_data_.region_values.at(name).at(location));
    const bool changed = stored != value;
    stored = std::move(value);
    record_update(name, location, changed);
}

void PropertiesSystem::update_field_independent_properties(double time, double time_step) // 更新时间和不依赖场的属性，按变化序号复用结果
{
    for (const auto& [name, value] : {std::pair{"external.time", time}, std::pair{"external.time_step", time_step}})
    {
        auto& stored = properties_field_data_.global_values.at(name);
        const bool changed = stored != PropertiesFieldData::CachedValue{value};
        stored = StateValue{value};
        record_update(name, 0, changed);
    }
    for (const PropertyInfo& property : properties_) // 按拓扑顺序更新不依赖场的属性
    {
        if (property.type == PropertyType::Field || property.type == PropertyType::Precomputed)
        {
            continue;
        }
        const std::string& name = property.name;
        const auto assigned = assigned_models_.find(name);
        if (assigned == assigned_models_.end())
        {
            continue;
        }
        for (const auto& [attribute, model_name] : assigned->second)
        {
            const int location = property.scope == PropertyScope::Global ? 0 : attribute;
            // 如果当前属性不是 External，且它在当前 location 依赖任意一个求解场，就跳过常规更新，留给场依赖更新入口处理
            if (property.type != PropertyType::External && std::any_of(property.field_regions.begin(), property.field_regions.end(), [location](const auto& item) { return item.second.count(location) != 0; }))
            {
                continue; // 当前属性在该位置依赖场，交给场依赖更新入口处理
            }
            const auto& required = model_required_states(property, model_name);
            const bool uses_history = std::any_of(required.begin(), required.end(), [&name](const RequiredState& dependency) { return dependency.name == name || dependency.previous; });
            if (!uses_history && computed_locations_[name].count(location) != 0 && !required_states_changed(property, location, required))
            {
                continue;
            }
            if (property.type == PropertyType::External)
            {
                evaluate_property(external_model_manager_, property, location, required);
            }
            else if (property.type == PropertyType::Derived)
            {
                evaluate_property(derived_model_manager_, property, location, required);
            }
            else if (property.type == PropertyType::Material)
            {
                evaluate_property(material_model_manager_, property, location, required);
            }
            else
            {
                evaluate_property(assembly_model_manager_, property, location, required);
            }
        }
    }
}

void PropertiesSystem::load_required_states(PropertiesStatePoint& point, const std::vector<RequiredState>& names, std::optional<std::size_t> point_index) const // 给 point 装配需要的属性
{
    for (const auto& dependency : names)
    {
        const std::string& name = dependency.name;
        const PropertyScope scope = property_info(name).scope;
        if (dependency.previous)
        {
            PropertiesStatePoint previous_point;
            const int attribute = scope == PropertyScope::Zone ? point.zone_attribute : scope == PropertyScope::FaceIntegrationPoint ? point.face_attribute : point.region_attribute;
            load_previous_value(previous_point, property_info(name), attribute, point_index);
            point.previous_values[name] = std::move(previous_point.previous_value);
            continue;
        }
        if (dependency.reference)
        {
            if (scope == PropertyScope::Global)
            {
                point.references[name] = &properties_field_data_.global_values.at(name);
            }
            else if (scope == PropertyScope::Region)
            {
                point.references[name] = &properties_field_data_.region_values.at(name);
            }
            else if (scope == PropertyScope::Zone)
            {
                point.references[name] = &properties_field_data_.zone_values.at(name);
            }
            else if (scope == PropertyScope::FaceIntegrationPoint)
            {
                point.references[name] = &properties_field_data_.face_integration_point_values.at(name);
            }
            else
            {
                point.references[name] = &properties_field_data_.domain_integration_point_values.at(name);
            }
            continue;
        }
        if (scope == PropertyScope::Global)
        {
            point.values[name] = properties_field_data_.global_values.at(name).value();
        }
        else if (scope == PropertyScope::Region)
        {
            point.values[name] = properties_field_data_.region_values.at(name).at(point.region_attribute).value();
        }
        else if (scope == PropertyScope::Zone)
        {
            point.values[name] = properties_field_data_.zone_values.at(name).at(point.zone_attribute).value();
        }
        else
        {
            const auto& values = scope == PropertyScope::FaceIntegrationPoint ? properties_field_data_.face_integration_point_values.at(name) : properties_field_data_.domain_integration_point_values.at(name);
            point.values[name] = values[point_index.value()].value();
        }
    }
}

void PropertiesSystem::load_model_states(PropertiesStatePoint& point, const PropertyInfo& property, int attribute, const std::vector<RequiredState>& required, std::optional<std::size_t> point_index) const // 为 point 加载模型计算依赖的属性，包括可能的历史值
{
    if (std::find(required.begin(), required.end(), property.name) == required.end()) // 如果不包含历史值
    {
        load_required_states(point, required, point_index);
        return;
    }
    load_previous_value(point, property, attribute, point_index); // 从旧属性表查找历史值并添加到 point 中
    std::vector<RequiredState> current_required;
    current_required.reserve(required.size() - 1);
    for (const auto& dependency : required)
    {
        const std::string& name = dependency.name;
        if (name != property.name)
        {
            current_required.push_back(dependency);
        }
    }
    load_required_states(point, current_required, point_index);
}

void PropertiesSystem::load_previous_value(PropertiesStatePoint& point, const PropertyInfo& property, int attribute, std::optional<std::size_t> point_index) const // 从已接受快照读取同一属性、同一位置的旧值
{
    const std::string& name = property.name;
    if (property.scope == PropertyScope::Global)
    {
        const auto value = previous_field_data_.global_values.find(name);
        if (value != previous_field_data_.global_values.end())
        {
            point.previous_value = value->second;
        }
    }
    else if (property.scope == PropertyScope::Region || property.scope == PropertyScope::Zone)
    {
        const auto& values = property.scope == PropertyScope::Region ? previous_field_data_.region_values : previous_field_data_.zone_values;
        const auto property_values = values.find(name);
        if (property_values != values.end())
        {
            const auto value = property_values->second.find(attribute);
            if (value != property_values->second.end())
            {
                point.previous_value = value->second;
            }
        }
    }
    else
    {
        const auto& arrays = property.scope == PropertyScope::FaceIntegrationPoint ? previous_field_data_.face_integration_point_values : previous_field_data_.domain_integration_point_values;
        const auto values = arrays.find(name);
        if (values != arrays.end() && point_index.value() < values->second.size())
        {
            point.previous_value = values->second[point_index.value()];
        }
    }
}

void PropertiesSystem::record_update(const std::string& name, int location, bool changed) // 某项属性在某个位置完成求值后，记录它是否变化，以及本次求值对应的序号
{
    // changed_at 告诉下游“我的结果何时变了”，`evaluated_at` 告诉自己“我已经处理到哪个序号了”
    auto& property = property_info(name); // 取得这项属性的说明记录，使用引用，后续修改直接作用于原对象
    auto& update = property.updates.at(location); // 取得当前 location 对应的更新记录，包含该位置的 changed_at 和 evaluated_at
    if (changed) // 如果输出发生了变化
    {
        update.changed_at = ++change_sequence_; // 1.先将全局变化序号加一 2.再记录当前位置的最新变化序号
        property.changed_at = change_sequence_; // 3.记录整项属性的最新变化序号，供 reference=true 的完整引用判断
    }
    update.evaluated_at = change_sequence_; // 无论输出是否变化，都记录本次求值完成时的全局序号，表示：此前的上游变化，本次已经考虑过了
    computed_locations_[name].insert(location); // 登记这个位置已经计算过，后续就可以根据依赖的变化序号决定是否复用结果
}

bool PropertiesSystem::required_states_changed(const PropertyInfo& property, int location, const std::vector<RequiredState>& required_states) const
{
    const std::size_t evaluated_at = property.updates.at(location).evaluated_at;
    for (const auto& dependency : required_states)
    {
        const auto& upstream = property_info(dependency.name);
        const int upstream_location = upstream.scope == PropertyScope::Global ? 0 : location;
        const std::size_t changed_at = dependency.reference ? upstream.changed_at : upstream.updates.at(upstream_location).changed_at;
        if (changed_at > evaluated_at)
        {
            return true;
        }
    }
    return false;
}

template <typename Manager>
void PropertiesSystem::evaluate_and_store_domain_points(const Manager& manager, const PropertyInfo& property, int region_attribute, const std::vector<RequiredState>& required) // 计算某个属性在指定区域内全部积分点上的值，存入全域积分点数组，最后标记该区域已计算
{
    const mfem::Mesh& mesh = fem_system_.mesh_data().mfem_mesh(); // 取得原网格
    const bool uses_history = std::find(required.begin(), required.end(), property.name) != required.end();
    std::vector<RequiredState> common_required; // 非积分点属性，如时间、区域属性
    std::vector<RequiredState> point_required; // 积分点属性，如积分点孔隙率
    for (const auto& dependency : required)
    {
        const std::string& required_name = dependency.name;
        if (required_name == property.name) // 本属性的旧值在各积分点单独加载
        {
            continue;
        }
        (!dependency.reference && property_info(required_name).scope == PropertyScope::DomainIntegrationPoint ? point_required : common_required).push_back(dependency); // 积分点属性加入 point_required 其他属性加入 common_required
    }
    PropertiesStatePoint common_point; // 建立公共状态点，设置当前区域编号，并加载时间、区域属性等依赖
    common_point.region_attribute = region_attribute;
    load_required_states(common_point, common_required);
    auto& values = properties_field_data_.domain_integration_point_values.at(property.name); // 取得当前属性的全域积分点值数组的引用，后面的赋值直接修改缓存
    values.resize(fem_system_.domain_quadrature_point_count()); // 把数组长度设置为全域积分点总数
    bool changed = false;
    for (const int element : fem_system_.mesh_data().region_elements(region_attribute)) // 遍历区域内单元
    {
        const mfem::Geometry::Type geometry = mesh.GetElementBaseGeometry(element);
        const mfem::IntegrationRule* rule = fem_system_.domain_quadrature_rule(geometry);
        const auto& positions = fem_system_.domain_quadrature_positions(element); // 取得之前缓存的、该单元全部积分点的实际空间坐标，避免重新计算坐标
        const std::size_t offset = fem_system_.domain_quadrature_offset(element); // 取得该单元积分点在全域连续数组中的起始下标
        for (int point_index = 0; point_index < rule->GetNPoints(); ++point_index) // 遍历当前单元的积分点
        {
            const auto& position = positions[point_index]; // 读取这个积分点已经缓存的实际坐标
            const std::size_t index = offset + point_index; // 将局部积分点编号转换为全域积分点下标

            PropertiesStatePoint point; // 构造当前积分点的模型输入
            point.region_attribute = region_attribute;
            point.x = position[0];
            point.y = position[1];
            point.z = position[2];
            point.values = common_point.values;
            point.references = common_point.references;
            point.previous_values = common_point.previous_values;
            if (uses_history)
            {
                load_previous_value(point, property, region_attribute, index);
            }
            load_required_states(point, point_required, index); // 按全域积分点下标 index，读取该点需要的积分点属性
            PropertiesFieldData::CachedValue value = manager.evaluate(property.name, point);
            changed = changed || values[index] != value;
            values[index] = std::move(value); // 计算并保存当前点的属性
        }
    }
    record_update(property.name, region_attribute, changed); // 整个区域求值完成后统一记录变化
}

bool PropertiesSystem::depends_on_field(const std::string& property_name, int region_attribute, const std::string& field_name) const // 判断: 某个属性在指定区域，是否依赖求解场
{
    const auto& tags = property_info(property_name).field_regions; // 判断: 某个属性在指定区域，是否已被标记为参与指定求解场的依赖更新
    const auto field = tags.find(field_name); // 取的 场名称 -> 依赖该场更新的区域编号集合
    return field != tags.end() && field->second.count(region_attribute) != 0; // 若不存在该场或该区域没有被标记依赖该场 则返回 False
}

bool PropertiesSystem::coupled_with_field(const std::string& property_name, int region_attribute, const std::string& field_name) const // 判断: 某个属性在指定区域，是否已被标记为参与指定求解场的耦合更新
{
    const auto& tags = property_info(property_name).coupled_regions; // 取的 场名称 -> 参与该场耦合更新的区域编号集合
    const auto field = tags.find(field_name); // 取参与该场耦合更新的区域编号集合
    return field != tags.end() && field->second.count(region_attribute) != 0; // 若不存在该场或该区域没有被标记参与耦合该场 则返回 False
}

template <typename Manager>
void PropertiesSystem::evaluate_and_store_face_points(const Manager& manager, const PropertyInfo& property, int attribute, const std::vector<RequiredState>& required)
{
    const auto& mesh = fem_system_.mesh_data().mfem_mesh();
    auto& values = properties_field_data_.face_integration_point_values.at(property.name);
    values.resize(fem_system_.face_quadrature_point_count());
    bool changed = false;
    mfem::IsoparametricTransformation transformation;
    mfem::Vector position(mesh.SpaceDimension());
    for (const int face : fem_system_.mesh_data().attribute_faces(attribute))
    {
        mesh.GetFaceTransformation(face, &transformation);
        const auto* rule = fem_system_.boundary_quadrature_rule(transformation.GetGeometryType());
        const std::size_t offset = fem_system_.face_quadrature_offset(face);
        transformation.Transform(mfem::Geometries.GetCenter(transformation.GetGeometryType()), position);
        const std::array<double, 3> face_center{position[0], position.Size() > 1 ? position[1] : 0.0, position.Size() > 2 ? position[2] : 0.0};
        for (int q = 0; q < rule->GetNPoints(); ++q)
        {
            transformation.Transform(rule->IntPoint(q), position);
            PropertiesStatePoint point;
            point.face_attribute = point.zone_attribute = attribute;
            point.face_center = face_center;
            point.face_index = face;
            point.face_point_index = q;
            point.x = position[0];
            point.y = position.Size() > 1 ? position[1] : 0.0;
            point.z = position.Size() > 2 ? position[2] : 0.0;
            load_model_states(point, property, attribute, required, offset + q);
            PropertiesFieldData::CachedValue value = manager.evaluate(property.name, point);
            changed = changed || values[offset + q] != value;
            values[offset + q] = std::move(value);
        }
    }
    record_update(property.name, attribute, changed);
}

void PropertiesSystem::sample_required_fields(const std::string& field_name)
{
    const auto& mesh = fem_system_.mesh_data().mfem_mesh();
    for (const auto& [name, source] : field_and_result_data_sources_) // 直接遍历已登记的场视图和结果数组
    {
        if (!field_name.empty() && field_state_owners_.at(name) != field_name)
        {
            continue; // 跳过不属于当前求解场的数据来源
        }
        auto& values = properties_field_data_.domain_integration_point_values.at(name);
        for (int region : fem_system_.mesh_data().region_attributes())
        {
            bool changed = false;
            for (int element : fem_system_.mesh_data().region_elements(region))
            {
                const auto* rule = fem_system_.domain_quadrature_rule(mesh.GetElementBaseGeometry(element));
                const std::size_t offset = fem_system_.domain_quadrature_offset(element);
                for (int q = 0; q < rule->GetNPoints(); ++q)
                {
                    const std::size_t index = offset + q;
                    PropertiesFieldData::CachedValue value = std::visit([region, element, rule, q, index](const auto& source) -> StateValue
                    {
                        if constexpr (std::is_same_v<std::decay_t<decltype(source)>, FieldView>)
                        {
                            return source.evaluate(region, element, rule->IntPoint(q)); // 有限元场在参考积分点求值
                        }
                        else
                        {
                            return (*source)[index]; // 现成结果数组按全域积分点下标读取
                        }
                    }, source);
                    changed = changed || values[index] != value;
                    values[index] = std::move(value);
                }
            }
            record_update(name, region, changed);
        }
    }
}

void PropertiesSystem::update_field_dependent_properties(const std::string& field_name, bool coupled_only)
{
    sample_required_fields(field_name);
    for (const PropertyInfo& property : properties_) // 按拓扑顺序更新依赖当前场的属性
    {
        if (property.type != PropertyType::Derived && property.type != PropertyType::Material && property.type != PropertyType::Assembly)
        {
            continue;
        }
        const auto assigned = assigned_models_.find(property.name);
        if (assigned == assigned_models_.end())
        {
            continue;
        }
        for (const auto& [attribute, model_name] : assigned->second)
        {
            const int location = property.scope == PropertyScope::Global ? 0 : attribute;
            if (!depends_on_field(property.name, location, field_name) || (coupled_only && !coupled_with_field(property.name, location, field_name)))
            {
                continue;
            }
            const auto& required = model_required_states(property, model_name);
            const bool uses_history = std::any_of(required.begin(), required.end(), [&property](const RequiredState& dependency) { return dependency.name == property.name || dependency.previous; });
            if (!uses_history && computed_locations_[property.name].count(location) != 0 && !required_states_changed(property, location, required))
            {
                continue;
            }
            if (property.type == PropertyType::Derived)
            {
                evaluate_property(derived_model_manager_, property, location, required);
            }
            else if (property.type == PropertyType::Material)
            {
                evaluate_property(material_model_manager_, property, location, required);
            }
            else
            {
                evaluate_property(assembly_model_manager_, property, location, required);
            }
        }
    }
}

template <typename Manager>
void PropertiesSystem::evaluate_property(const Manager& manager, const PropertyInfo& property, int location, const std::vector<RequiredState>& required) // 根据存储范围选择求值位置并保存结果
{
    if (property.scope == PropertyScope::FaceIntegrationPoint)
    {
        evaluate_and_store_face_points(manager, property, location, required);
    }
    else if (property.scope == PropertyScope::DomainIntegrationPoint)
    {
        evaluate_and_store_domain_points(manager, property, location, required);
    }
    else
    {
        auto point = make_state_point(property.scope, location);
        load_model_states(point, property, location, required);
        evaluate_and_store(manager, property.name, point);
    }
}

void PropertiesSystem::accept_current_state() // 把当前全部属性数据复制一份，保存为“已接受状态”的快照
{
    previous_field_data_ = properties_field_data_;
}

const PropertiesFieldData& PropertiesSystem::previous_field_data() const
{
    return previous_field_data_;
}

PropertiesFieldData& PropertiesSystem::field_data()
{
    return properties_field_data_;
}

const PropertiesFieldData& PropertiesSystem::field_data() const
{
    return properties_field_data_;
}

}
