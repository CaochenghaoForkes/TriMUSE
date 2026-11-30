#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <variant>

#include "fem/fem_system.hpp"
#include "properties/assembly/assembly_model_manager.hpp"
#include "properties/derived/derived_model_manager.hpp"
#include "properties/external/external_model_manager.hpp"
#include "properties/material/material_model_manager.hpp"
#include "properties/properties_field_data.hpp"

namespace trimuse
{

class PropertiesSystem
{
public:
    using FieldDataSource = std::variant<FieldView, const std::vector<double>*, const std::vector<VectorValue>*>; // 有限元场视图、标量数组或六分量数组

    explicit PropertiesSystem(const FemSystem& fem_system, const std::vector<std::string>& field_names = {}, const ModelParameterMap& precomputed_parameters = {}); // 初始化属性存储并填入物理卡参数及几何缓存
    void set_precomputed(const std::string& name, const ModelParameterValue& value, int region = 0); // 填写预计算属性，region 为 0 时保存全局值和公共构造参数，否则保存指定区域的值
    void assign(int attribute, const std::string& model_name, const ModelParameterMap& parameters); // 为某个属性在指定 体积域/边界域 上配置一个计算模型 并把该位置已有的“计算完成”标记清掉
    void sample_required_fields(const std::string& field_name = ""); // 采样指定求解场所属的数据，名称为空时同步全部登记数据
    const std::string& unit(const std::string& name) const; // 返回属性的计算单位，无量纲为 [1]，无统一单位为 [none]
    int reconstruction_order(const std::string& name, int region) const; // 返回该区域属性依赖的求解场最高阶次，无场依赖时采用一次重构
    bool has_assigned_model(const std::string& name, int location) const; // 判断该属性是否在指定位置配置了模型
    void require_property(const std::string& name, std::optional<FieldDataSource> source = std::nullopt, const std::vector<int>& regions = {}); // 统一登记所需场或固定模型属性，可选绑定场视图或结果数组，并指定固定模型的区域
    void prepare_dependencies(); // 补齐固定关系属性，按当前值依赖排序并标记场依赖
    void mark_coupled(const std::string& field_name, const std::vector<RequiredState>& property_names); // 把指定属性中依赖某个求解场的位置标记为“参与耦合更新”，并沿依赖关系向上游传递这个标记
    void update_field_independent_properties(double time, double time_step); // 更新时间和不依赖场的属性，按变化序号复用结果
    void update_field_dependent_properties(const std::string& field_name, bool coupled_only = false); // 采样本轮所需场一次，再依次更新依赖该场的派生、材料及组装属性
    void accept_current_state(); // 把当前全部属性数据复制一份，保存为“已接受状态”的快照
    const PropertiesFieldData& previous_field_data() const;
    bool coupled_with_field(const std::string& property_name, int region_attribute, const std::string& field_name) const; // 判断: 某个属性在指定区域，是否已被标记为参与指定求解场的耦合更新
    PropertiesFieldData& field_data();
    const PropertiesFieldData& field_data() const;

private:
    enum class PropertyType
    {
        Field,
        Precomputed,
        External,
        Derived,
        Material,
        Assembly
    }; // 属性类型
    enum class PropertyScope
    {
        Global,
        Region,
        Zone,
        DomainIntegrationPoint,
        FaceIntegrationPoint
    }; // 属性的作用位置

    struct PropertyUpdateState
    {
        std::size_t changed_at = 0; // 当前位置的值最后发生变化时的全局序号
        std::size_t evaluated_at = 0; // 当前位置上次求值完成时的全局序号
    };

    struct PropertyInfo // 一项属性的说明记录
    {
        std::string name; // 属性名
        PropertyType type;
        PropertyScope scope;
        std::string unit; // 计算单位，使用输入层相同的单位表达式
        std::string fixed_model; // 非空时可由程序自动配置；为空时使用用户配置或程序预置值
        std::unordered_map<std::string, std::unordered_set<int>> field_regions; // 哪些区域的属性依赖某个场(简洁依赖也算依赖) 求解场名称 -> 一组区域编号
        std::unordered_map<std::string, std::unordered_set<int>> coupled_regions; // 哪些区域的属性参与某个场的耦合更新 求解场名称 -> 一组区域编号
        std::unordered_map<int, PropertyUpdateState> updates; // 位置编号 -> 变化与求值序号
        std::size_t changed_at = 0; // 整项属性的最新变化序号，供完整引用查询
    };

    PropertyInfo& property_info(const std::string& name); // 返回该 name 对应属性的 PropertyInfo
    const PropertyInfo& property_info(const std::string& name) const; // 返回该 name 对应属性的 PropertyInfo
    void sort_properties(); // 根据已配置模型的当前值依赖生成拓扑顺序，历史值依赖不参与排序
    std::size_t property_index(const std::string& name) const; // 返回 name 对应属性在 properties_ 中的索引
    const std::vector<RequiredState>& model_required_states(const PropertyInfo& property, const std::string& model_name) const; // 返回计算 property 属性的 model_name 模型所需要的参数
    bool depends_on_field(const std::string& property_name, int region_attribute, const std::string& field_name) const; // 判断: 某个属性在指定区域，是否依赖求解场
    PropertiesStatePoint make_state_point(PropertyScope scope, int attribute) const; // 根据属性的作用范围和位置编号，创建一个 PropertiesStatePoint 状态点对象，并设置它的区域/边界分区编号
    template <typename Manager>
    void evaluate_and_store(const Manager& manager, const std::string& name, const PropertiesStatePoint& point); // 调用管理器计算某项属性，把结果存到对应位置，并标记该位置已经计算完成 (这个方法只用于 Global、Region、Zone 属性)
    template <typename Manager>
    void evaluate_and_store_domain_points(const Manager& manager, const PropertyInfo& property, int region_attribute, const std::vector<RequiredState>& required); // 计算某个属性在指定区域内全部积分点上的值，存入全域积分点数组，最后标记该区域已计算
    template <typename Manager>
    void evaluate_property(const Manager& manager, const PropertyInfo& property, int location, const std::vector<RequiredState>& required); // 根据存储范围求值并保存属性
    template <typename Manager>
    void evaluate_and_store_face_points(const Manager& manager, const PropertyInfo& property, int attribute, const std::vector<RequiredState>& required); // 计算指定外边界或内部界面的各面求积点属性
    void load_required_states(PropertiesStatePoint& point, const std::vector<RequiredState>& names, std::optional<std::size_t> point_index = std::nullopt) const; // 给 point 装配需要的属性，point_index 为域或面积分点数组的全局下标
    void load_model_states(PropertiesStatePoint& point, const PropertyInfo& property, int attribute, const std::vector<RequiredState>& required, std::optional<std::size_t> point_index = std::nullopt) const; // 加载当前依赖；若模型声明依赖自身，则改为加载已接受的旧值
    void load_previous_value(PropertiesStatePoint& point, const PropertyInfo& property, int attribute, std::optional<std::size_t> point_index = std::nullopt) const; // 读取同一位置上一个已接受时刻的属性值，积分点统一使用全局下标
    void record_update(const std::string& name, int location, bool changed); // 记录本次求值，只有输出变化时才递增全局变化序号
    bool required_states_changed(const PropertyInfo& property, int location, const std::vector<RequiredState>& required_states) const; // 检查上游是否在当前位置上次求值之后发生变化

    static const std::vector<PropertyInfo> properties_raw_; // 只读的原始属性声明表

    // 状态名 -> 负责更新它的求解场，模型取值仍使用原状态名
    // inline: 静态成员变量直接在类定义中初始化，放在头文件里被多个 .cpp 包含，也不会产生重复定义错误；整个程序共享同一个实体
    inline static const std::unordered_map<std::string, std::string> field_state_owners_ = {
        {"temperature", "temperature"},
        {"concentration", "concentration"},
        {"stress", "displacement"}
    };
    std::vector<PropertyInfo> properties_ = properties_raw_; // 唯一运行表，在依赖准备阶段按拓扑顺序排列
    const FemSystem& fem_system_;
    std::unordered_map<std::string, FieldDataSource> field_and_result_data_sources_; // 场及结果名称 -> 有限元场视图或积分点结果数组的只读指针
    ModelParameterMap build_parameters_; // 初始化阶段设置的公共构造参数, 在最上层 assign 中合并给所有模型
    MaterialModelManager material_model_manager_; // 材料属性模型管理器
    AssemblyModelManager assembly_model_manager_; // 物理模块模型属性管理器
    ExternalModelManager external_model_manager_; // 外部强制属性模型管理器
    DerivedModelManager derived_model_manager_; // 外部强制属性的派生属性模型管理器
    PropertiesFieldData properties_field_data_;
    PropertiesFieldData previous_field_data_;
    std::unordered_map<std::string, std::unordered_map<int, std::string>> assigned_models_; // 属性名->位置名->模型名
    std::size_t change_sequence_ = 0; // 全部属性及场采样共用的递增变化序号
    std::unordered_map<std::string, std::unordered_set<int>> computed_locations_; // 属性名 -> 已经计算过的位置编号集合
};

}
