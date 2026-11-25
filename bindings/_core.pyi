"""TriMUSE C++ 扩展的类型声明, 与 module.cpp 中的绑定同步维护"""

ProblemConfigEntry = tuple[int, str, dict[str, float | list[float]]]
LinearSolverEntry = tuple[str, str, float, int]
NonlinearSolverEntry = tuple[str, float, float, int, float]
FieldSolverEntry = tuple[str, LinearSolverEntry, NonlinearSolverEntry]

RegionLayerGeometryMap = dict[int, dict[str, dict[str, float | list[float]]]]

class FemSystem:
    """公共网格 求积规则与各场有限元对象"""

    def __init__(self, mesh_path: str, domain_quadrature_order: int, boundary_quadrature_order: int,
                 geometry_method: str, center: tuple[float, float, float],
                 region_layers: RegionLayerGeometryMap) -> None: ...

    def domain_quadrature_positions(self, element: int) -> list[list[float]]: ...
    def domain_quadrature_offset(self, element: int) -> int: ...
    def domain_quadrature_point_count(self) -> int: ...
    def material_basis(self, point_index: int) -> list[list[float]]: ...

    def add_region_field(self, name: str, order: int, vector_dimension: int = 1, active_regions: list[int] = []) -> None: ...

class OutputManager:
    """统一管理域场 ParaView 与标量属性 CSV 时间序列"""

    def __init__(self, fem_system: FemSystem, output_directory: str) -> None: ...

    def initialize(self, properties: PropertiesSystem, configs: dict[str, list[tuple[str, str]]], location_names: dict[str, dict[int, str]], domain_statistics: dict[str, list[str]] = ...) -> None: ...

    def save(self, cycle: int, time: float, time_step: float) -> None: ...

    def solve_information(self, field_name: str) -> list[tuple[str, float]]: ...

class PropertiesSystem:
    """外部 派生与材料属性的统一配置及更新接口"""

    def __init__(self, fem_system: FemSystem, field_names: list[str] = ...,
                 precomputed_parameters: dict[str, float | list[float] | str] = ...) -> None: ...

    def set_precomputed(self, name: str, value: float | list[float] | str) -> None: ...

    def assign(self, attribute: int, model_name: str, parameters: dict[str, float | list[float] | str]) -> None: ...

    def unit(self, name: str) -> str: ...

    def prepare_dependencies(self) -> None: ...

    def sample_required_fields(self, field_name: str = "") -> None: ...

    def update_field_independent_properties(self, time: float, time_step: float) -> None: ...

    def update_field_dependent_properties(self, field_name: str) -> None: ...

    def accept_current_state(self) -> None: ...

class SolverSystem:
    """各场线性与非线性求解配置"""

    def __init__(self, configs: list[FieldSolverEntry]) -> None: ...

class ThermalProblem:
    """初始化温度场并统一调度热问题求解"""

    def __init__(self, fem_system: FemSystem, properties_system: PropertiesSystem,
                 solver_system: SolverSystem, output_manager: OutputManager, problem_type: str,
                 initial_configs: list[ProblemConfigEntry], regions: dict[str, list[ProblemConfigEntry]],
                 boundaries: dict[str, list[ProblemConfigEntry]],
                 interfaces: dict[str, list[ProblemConfigEntry]]) -> None: ...

    def assembly_counts(self) -> dict[str, int]: ...

    def solve(self, time_step: float = 0.0, theta: float = 1.0) -> None: ...

class MechanicsProblem:
    """求解准静态力学平衡并输出应力结果"""

    def __init__(self, fem_system: FemSystem, properties_system: PropertiesSystem,
                 solver_system: SolverSystem, output_manager: OutputManager,
                 regions: dict[str, list[ProblemConfigEntry]],
                 boundaries: dict[str, list[ProblemConfigEntry]],
                 interfaces: dict[str, list[ProblemConfigEntry]]) -> None: ...

    def solve(self) -> None: ...

    def assembly_counts(self) -> dict[str, int]: ...

class RadioactivityProblem:
    """初始化核素浓度并统一调度扩散与衰变求解"""

    def __init__(self, fem_system: FemSystem, properties_system: PropertiesSystem,
                 solver_system: SolverSystem, output_manager: OutputManager, problem_type: str,
                 initial_configs: list[ProblemConfigEntry], regions: dict[str, list[ProblemConfigEntry]],
                 boundaries: dict[str, list[ProblemConfigEntry]],
                 interfaces: dict[str, list[ProblemConfigEntry]]) -> None: ...

    def solve(self, time_step: float = 0.0, theta: float = 1.0) -> None: ...
