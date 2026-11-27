import math

from .config import MaterialCard

class MaterialCardExamine:
    """检查材料卡自身, 几何区域是否存在由卡间检查负责"""

    COMMON_MODELS = {"common.constant", "common.time_series"}
    DIRECTIONAL_MODELS = {
        "common.isotropy_constant", "common.anisotropy_constant",
        "common.isotropy_time_series", "common.anisotropy_time_series",
    }
    TECDOC978_MODELS = {
        "kernel.tecdoc978_frg",
        "kernel.tecdoc978_japan",
        "pyc.tecdoc978_frg",
        "pyc.tecdoc978_usa",
        "pyc.tecdoc978_japan",
        "pyc.tecdoc978_russian",
        "sic.tecdoc978_frg",
        "sic.tecdoc978_usa",
        "sic.tecdoc978_usa_lower",
        "sic.tecdoc978_usa_upper",
        "sic.tecdoc978_japan",
        "sic.tecdoc978_russian",
    }
    BISON_MODELS = {
        "material.mechanics.shear_modulus": {
            "pyc.bison_2021": ("material.mechanics.young_modulus", "material.mechanics.poisson_ratio"),
        },
        "material.mechanics.creep_poisson_ratio": {"buffer.bison_2021": (), "pyc.bison_2021": ()},
        "material.mechanics.irradiation_creep_rate": {
            "buffer.bison_2021": ("temperature", "stress", "material.general.mass_density", "material.mechanics.creep_poisson_ratio", "external.fast_neutron_flux"),
            "pyc.bison_2021": ("temperature", "stress", "material.general.mass_density", "material.mechanics.creep_poisson_ratio", "external.fast_neutron_flux"),
        },
        "material.mechanics.young_modulus": {
            "sic.bison_2021": ("temperature",),
            "kernel.bison_2021_uo2": ("temperature", "material.general.mass_density"),
            "buffer.bison_2021": ("temperature", "material.general.mass_density", "derived.fast_neutron_fluence"),
            "pyc.bison_2021": ("temperature", "material.general.mass_density", "material.general.initial_bacon_anisotropy_factor",
                               "material.general.crystallite_diameter", "derived.fast_neutron_fluence"),
        },
        "material.mechanics.poisson_ratio": {
            "kernel.bison_2021_uo2": ("material.general.mass_density",),
            "buffer.bison_2021": (),
            "pyc.bison_2021": (),
            "sic.bison_2021": (),
        },
        "material.mechanics.thermal_expansion_coef": {
            "kernel.ineri_2004_uo2": ("temperature", "precomputed.thermal_expansion_reference_temperature"),
            "sic.bison_2021": (),
            "buffer.bison_2021": ("temperature",),
            "pyc.bison_2021": ("temperature", "material.general.bacon_anisotropy_factor"),
        },
    }
    MODELS = {
        "material.general.porosity": COMMON_MODELS | {"buffer.default", "pyc.default"},
        "material.general.mass_density": COMMON_MODELS | {"kernel.default_uo2", "buffer.default", "pyc.default", "sic.default"},
        "material.general.heavy_metal_molar_mass": {"common.constant"},
        "material.general.burnup": COMMON_MODELS | {"common.from_fima"},
        "material.general.crystallite_diameter": {"common.constant", "pyc.bison_2021"},
        "material.general.initial_bacon_anisotropy_factor": {"common.constant"},
        "material.general.bacon_anisotropy_factor": COMMON_MODELS | {"pyc.bison_2021"},
        "material.thermal.conductivity": {
            "common.constant", "common.time_series", "kernel.bison_2021_uo2", "kernel.ineri_2004_uo2",
            "buffer.bison_2021", "buffer.uk_2004", "sic.miller", "sic.cea_2004", "pyc.bison_2021",
        },
        "material.thermal.specific_heat": COMMON_MODELS | {"kernel.fink_2000_uo2", "sic.bison_2021", "buffer.bison_2021", "pyc.bison_2021"},
        "material.mechanics.young_modulus": DIRECTIONAL_MODELS | set(BISON_MODELS["material.mechanics.young_modulus"]),
        "material.mechanics.poisson_ratio": DIRECTIONAL_MODELS | set(BISON_MODELS["material.mechanics.poisson_ratio"]),
        "material.mechanics.shear_modulus": COMMON_MODELS | {"common.isotropy"} | set(BISON_MODELS["material.mechanics.shear_modulus"]),
        "material.mechanics.solid_fission_swelling": {"kernel.ineri_2004_uo2"},
        "material.mechanics.gaseous_fission_swelling": {"kernel.ineri_2004_uo2"},
        "material.mechanics.fission_swelling": {"common.from_solid_gaseous_fp"},
        "material.mechanics.irradiation_induced_strain": {"buffer.bison_2021", "pyc.bison_2021", "pyc.crp6_case4d", "pyc.crp6_case7", "pyc.crp6_case8", "pyc.crp6_case9", "common.isotropy_linear_from_fluence"},
        "material.mechanics.creep_poisson_ratio": COMMON_MODELS | set(BISON_MODELS["material.mechanics.creep_poisson_ratio"]),
        "material.mechanics.irradiation_creep_rate": set(BISON_MODELS["material.mechanics.irradiation_creep_rate"]) | {"common.isotropy_from_constant_coefficient", "pyc.crp6_case8"},
        "material.mechanics.irradiation_creep_strain": {"common.from_irradiation_creep_rate"},

        "material.mechanics.thermal_expansion_coef": {"common.isotropy_constant", "common.anisotropy_constant"} | set(BISON_MODELS["material.mechanics.thermal_expansion_coef"]),
        "material.radioactivity.fission_gas_diffusion_coef": COMMON_MODELS | {"common.arrhenius", "kernel.bison_2021"},
        "material.radioactivity.nuclide_diffusion_coef": COMMON_MODELS | {"common.arrhenius"} | TECDOC978_MODELS,
    }

    @classmethod
    def examine(cls, card: MaterialCard) -> None:
        """检查材料定义, 参数数值及分配引用"""
        material_names = [mat.name for mat in card.mat]
        if len(set(material_names)) != len(material_names):
            raise ValueError("材料名称不能重复")
        for mat in card.mat:
            cls.check_mat(mat)
        region_names = [region.name for region in card.assign.region]
        if len(set(region_names)) != len(region_names):
            raise ValueError("同一区域不能重复分配材料")
        for region in card.assign.region:
            if region.mat not in material_names:
                raise ValueError(f"区域 {region.name} 引用了未定义的材料: {region.mat}")

    @classmethod
    def check_mat(cls, mat: MaterialCard.Mat) -> None:
        """允许空材料, 检查已配置物性的重复项、模型及参数"""
        property_names = [property_config.property_name for property_config in mat.properties]
        if len(set(property_names)) != len(property_names):
            raise ValueError(f"材料 {mat.name} 重复配置物性")
        for property_config in mat.properties:
            cls.check_property(property_config, mat.name)
            required = cls.BISON_MODELS.get(property_config.property_name, {}).get(property_config.model, ())
            if property_config.property_name == "material.general.burnup" and property_config.model == "common.from_fima":
                required = ("material.general.heavy_metal_molar_mass",)
            if property_config.property_name in ("material.mechanics.solid_fission_swelling", "material.mechanics.gaseous_fission_swelling"):
                required = ("material.general.burnup",)
            if property_config.property_name == "material.mechanics.fission_swelling":
                required = ("material.mechanics.solid_fission_swelling", "material.mechanics.gaseous_fission_swelling")
            if property_config.property_name == "material.mechanics.irradiation_creep_strain":
                required = ("material.mechanics.irradiation_creep_rate",)
            if property_config.property_name == "material.mechanics.irradiation_induced_strain" and property_config.model in ("buffer.bison_2021", "pyc.bison_2021"):
                required = ("material.general.mass_density",)
                if property_config.model == "pyc.bison_2021":
                    required += ("material.general.bacon_anisotropy_factor",)
            if property_config.property_name == "material.mechanics.irradiation_creep_rate" and property_config.model in ("common.isotropy_from_constant_coefficient", "pyc.crp6_case8"):
                required = ("material.mechanics.creep_poisson_ratio",)
            missing = [name for name in required if name.startswith("material.") and name not in property_names]
            if missing:
                raise ValueError(f"{mat.name}.{property_config.property_name}: {property_config.model} 缺少物性 {', '.join(missing)}")
        if any(item.property_name == "material.general.bacon_anisotropy_factor" and item.model == "pyc.bison_2021"
               for item in mat.properties) and "material.general.initial_bacon_anisotropy_factor" not in property_names:
            raise ValueError(f"{mat.name}: pyc.bison_2021 需要同一材料的 initial_bacon_anisotropy_factor")
        mechanics = {item.property_name.rsplit(".", 1)[-1]: item for item in mat.properties
                     if item.property_name.startswith("material.mechanics.")}
        directional = any(item.model.startswith("common.anisotropy_") or (name == "young_modulus" and item.model == "pyc.bison_2021")
                          for name, item in mechanics.items() if name in ("young_modulus", "poisson_ratio"))
        shear = mechanics.get("shear_modulus")
        if directional and (shear is None or shear.model == "common.isotropy"):
            raise ValueError(f"{mat.name}: 横观各向同性材料必须显式指定 Grt，不能使用 common.isotropy")

    @staticmethod
    def check_property(property_config: MaterialCard.Property, material_name: str) -> None:
        """检查换算后的参数, 模型构造函数不再重复检查"""
        values = property_config.parameters.values()
        location = f"{material_name}.{property_config.property_name}"
        allowed = MaterialCardExamine.MODELS.get(property_config.property_name, set())
        if property_config.model not in allowed:
            raise ValueError(f"{location}: 不支持的模型 {property_config.model}, 可选 {', '.join(sorted(allowed))}")
        for value in values:
            numbers = value if isinstance(value, list) else [value]
            if not all(math.isfinite(number) for number in numbers):
                raise ValueError(f"{location}: 参数值必须有限")
        if property_config.model in {"kernel.default_uo2", "buffer.default", "pyc.default", "sic.default"}:
            if property_config.parameters:
                raise ValueError(f"{location}: {property_config.model} 不需要构造参数")
            return
        if property_config.property_name == "material.general.burnup":
            parameters = property_config.parameters
            if property_config.model == "common.from_fima":
                if parameters:
                    raise ValueError(f"{location}: common.from_fima 不需要构造参数")
            elif property_config.model == "common.constant":
                value = parameters.get("constant_value")
                if not isinstance(value, float) or value < 0:
                    raise ValueError(f"{location}: constant_value 必须为非负标量，单位为 J/kgHM")
            else:
                times, samples = parameters.get("times"), parameters.get("values")
                if not isinstance(times, list) or not isinstance(samples, list) or len(times) < 2 or len(times) != len(samples) or any(right <= left for left, right in zip(times, times[1:])):
                    raise ValueError(f"{location}: times 和 values 必须为等长列表，times 至少有两个严格递增的值")
                if any(value < 0 for value in samples):
                    raise ValueError(f"{location}: 燃耗必须为非负值")
        elif property_config.property_name == "material.general.crystallite_diameter" and property_config.model == "common.constant":
            value = property_config.parameters.get("constant_value")
            if not isinstance(value, float) or value <= 0:
                raise ValueError(f"{location}: constant_value 必须为正标量，单位为 m")
        elif property_config.property_name in ("material.general.initial_bacon_anisotropy_factor", "material.general.bacon_anisotropy_factor"):
            MaterialCardExamine.check_bacon_anisotropy_factor(property_config, location)
        elif property_config.property_name in ("material.radioactivity.nuclide_diffusion_coef", "material.radioactivity.fission_gas_diffusion_coef"):
            if property_config.model in MaterialCardExamine.TECDOC978_MODELS or property_config.model == "kernel.bison_2021":
                if property_config.parameters:
                    raise ValueError(f"{location}: {property_config.model} 不需要构造参数")
            elif property_config.model == "common.arrhenius":
                D0 = property_config.parameters.get("D0")
                Q = property_config.parameters.get("Q")
                if not isinstance(D0, float) or D0 <= 0 or not isinstance(Q, float) or Q < 0:
                    raise ValueError(f"{location}: D0 必须为正标量, Q 必须为非负标量")
            elif property_config.model == "common.constant":
                value = property_config.parameters.get("constant_value")
                if not isinstance(value, float) or value < 0:
                    raise ValueError(f"{location}: constant_value 必须为非负标量")
            elif property_config.model == "common.time_series":
                times = property_config.parameters.get("times")
                values = property_config.parameters.get("values")
                if not isinstance(times, list) or not isinstance(values, list) or len(times) < 2 or len(times) != len(values) or any(right <= left for left, right in zip(times, times[1:])):
                    raise ValueError(f"{location}: times 和 values 必须为等长列表, times 至少有两个严格递增的值")
                if any(value < 0 for value in values):
                    raise ValueError(f"{location}: 扩散系数不能为负")
            else:
                raise ValueError(f"{location}: 不支持的扩散系数模型 {property_config.model}")
        elif property_config.property_name == "material.thermal.conductivity":
            if property_config.model == "common.constant":
                value = property_config.parameters.get("constant_value")
                if value is None or isinstance(value, list) or value <= 0:
                    raise ValueError(f"{location}: constant_value 必须为正标量")
            elif property_config.model == "common.time_series":
                times = property_config.parameters.get("times")
                values = property_config.parameters.get("values")
                if not isinstance(times, list) or not isinstance(values, list) or len(times) < 2 or len(times) != len(values) or any(right <= left for left, right in zip(times, times[1:])):
                    raise ValueError(f"{location}: times 和 values 必须为等长列表, times 至少有两个严格递增的值")
                if any(value <= 0 for value in values):
                    raise ValueError(f"{location}: 导热系数必须为正数")
            elif property_config.model == "buffer.bison_2021":
                density = property_config.parameters.get("initial_mass_density")
                if density is None or isinstance(density, list) or not 0 < density < 2250:
                    raise ValueError(f"{location}: initial_mass_density 必须在 (0,2250) kg/m³ 内")
        elif property_config.property_name.startswith("material.mechanics."):
            MaterialCardExamine.check_mechanics_property(property_config, location)
        elif property_config.property_name == "material.general.porosity":
            if property_config.model == "common.constant":
                value = property_config.parameters.get("constant_value")
                if value is None or isinstance(value, list) or not 0 <= value <= 1:
                    raise ValueError(f"{location}: constant_value 必须为 [0,1] 内的标量")
            elif property_config.model == "common.time_series":
                times = property_config.parameters.get("times")
                values = property_config.parameters.get("values")
                if not isinstance(times, list) or not isinstance(values, list) or len(times) < 2 or len(times) != len(values) or any(right <= left for left, right in zip(times, times[1:])):
                    raise ValueError(f"{location}: times 和 values 必须为等长列表, times 至少有两个严格递增的值")
                if any(not 0 <= value <= 1 for value in values):
                    raise ValueError(f"{location}: values 必须在 [0,1] 内")
            else:
                raise ValueError(f"{location}: 不支持的孔隙率模型 {property_config.model}")
        elif property_config.property_name in ("material.general.mass_density", "material.general.heavy_metal_molar_mass", "material.thermal.specific_heat"):
            if property_config.model == "common.constant":
                value = property_config.parameters.get("constant_value")
                if not isinstance(value, float) or value <= 0:
                    raise ValueError(f"{location}: constant_value 必须为正标量")
            elif property_config.model == "common.time_series":
                times = property_config.parameters.get("times")
                values = property_config.parameters.get("values")
                if not isinstance(times, list) or not isinstance(values, list) or len(times) < 2 or len(times) != len(values) or any(right <= left for left, right in zip(times, times[1:])):
                    raise ValueError(f"{location}: times 和 values 必须为等长列表, times 至少有两个严格递增的值")
                if any(value <= 0 for value in values):
                    raise ValueError(f"{location}: values 必须为正数")
            elif property_config.property_name == "material.thermal.specific_heat" and property_config.model == "kernel.fink_2000_uo2":
                enrichment = property_config.parameters.get("u235_enrichment")
                if not isinstance(enrichment, float) or not 0 <= enrichment <= 1:
                    raise ValueError(f"{location}: u235_enrichment 必须为 [0,1] 内的标量")
            elif property_config.property_name == "material.thermal.specific_heat" and property_config.model in ("sic.bison_2021", "buffer.bison_2021", "pyc.bison_2021"):
                if property_config.parameters:
                    raise ValueError(f"{location}: {property_config.model} 不需要构造参数")
            else:
                raise ValueError(f"{location}: 不支持的物性模型 {property_config.model}")

    @staticmethod
    def check_bacon_anisotropy_factor(property_config: MaterialCard.Property, location: str) -> None:
        """初始和当前 BAF 均为不小于 1 的无量纲标量"""
        parameters = property_config.parameters
        if property_config.model == "pyc.bison_2021":
            if parameters:
                raise ValueError(f"{location}: pyc.bison_2021 不需要构造参数")
        elif property_config.model == "common.constant":
            value = parameters.get("constant_value")
            if not isinstance(value, float) or value < 1:
                raise ValueError(f"{location}: constant_value 必须为不小于 1 的标量")
        else:
            times, values = parameters.get("times"), parameters.get("values")
            if not isinstance(times, list) or not isinstance(values, list) or len(times) < 2 or len(times) != len(values) or any(right <= left for left, right in zip(times, times[1:])):
                raise ValueError(f"{location}: times 和 values 必须为等长列表, times 至少有两个严格递增的值")
            if any(value < 1 for value in values):
                raise ValueError(f"{location}: BAF 必须不小于 1")

    @staticmethod
    def check_mechanics_property(property_config: MaterialCard.Property, location: str) -> None:
        """E、热膨胀系数返回径向和切向分量，nu 返回 [nu_rt,nu_tt]，G 返回标量"""
        if property_config.model == "common.isotropy_linear_from_fluence":
            parameters = property_config.parameters
            if not isinstance(parameters.get("initial_value"), float) or not isinstance(parameters.get("strain_per_fluence"), float):
                raise ValueError(f"{location}: initial_value 和 strain_per_fluence 必须为标量")
            return
        if property_config.model == "common.isotropy_from_constant_coefficient":
            coefficient = property_config.parameters.get("coefficient")
            if not isinstance(coefficient, float) or coefficient < 0:
                raise ValueError(f"{location}: coefficient 必须为非负标量，单位 m²/Pa")
            return
        if property_config.property_name == "material.mechanics.irradiation_creep_strain":
            value = property_config.parameters.get("initial_value")
            if not isinstance(value, list) or len(value) != 6:
                raise ValueError(f"{location}: initial_value 必须为六分量张量应变 [11,22,33,23,13,12]")
            return
        if property_config.property_name == "material.mechanics.irradiation_induced_strain":
            value = property_config.parameters.get("initial_value")
            if not isinstance(value, float):
                raise ValueError(f"{location}: initial_value 必须为标量线应变，可为负值")
            return
        if property_config.property_name == "material.mechanics.fission_swelling":
            if property_config.parameters:
                raise ValueError(f"{location}: common.from_solid_gaseous_fp 不需要构造参数")
            return
        if property_config.property_name in ("material.mechanics.solid_fission_swelling", "material.mechanics.gaseous_fission_swelling"):
            value = property_config.parameters.get("initial_value")
            if not isinstance(value, float) or value < 0:
                raise ValueError(f"{location}: initial_value 必须为非负标量体积应变")
            return
        if property_config.property_name == "material.mechanics.irradiation_creep_rate" and property_config.model == "pyc.crp6_case8":
            return
        if property_config.model in MaterialCardExamine.BISON_MODELS.get(property_config.property_name, {}):
            if property_config.parameters:
                raise ValueError(f"{location}: {property_config.model} 不需要构造参数")
            return
        name = property_config.property_name.rsplit(".", 1)[-1]
        model, parameters = property_config.model, property_config.parameters
        if model == "common.isotropy":
            if parameters:
                raise ValueError(f"{location}: common.isotropy 不需要构造参数")
            return
        anisotropic = model.startswith("common.anisotropy_")
        components = ("r", "t") if name in ("young_modulus", "thermal_expansion_coef") else ("rt", "tt")
        if model.endswith("time_series"):
            times = parameters.get("times")
            keys = tuple(f"{component}_values" for component in components) if anisotropic else ("values",)
            series = [parameters.get(key) for key in keys]
            if not isinstance(times, list) or len(times) < 2 or any(right <= left for left, right in zip(times, times[1:])):
                raise ValueError(f"{location}: times 必须为至少两个严格递增的时间值")
            if any(not isinstance(samples, list) or len(samples) != len(times) for samples in series):
                raise ValueError(f"{location}: {', '.join(keys)} 必须为与 times 等长的列表")
        else:
            keys = tuple(f"{component}_constant_value" for component in components) if anisotropic else (
                "isotropy_constant_value" if model == "common.isotropy_constant" else "constant_value",
            )
            samples = [parameters.get(key) for key in keys]
            if not all(isinstance(value, float) for value in samples):
                raise ValueError(f"{location}: {', '.join(keys)} 必须为标量")
            series = [[value] for value in samples]
        if name in ("young_modulus", "shear_modulus"):
            if any(value <= 0 for samples in series for value in samples):
                raise ValueError(f"{location}: 模量必须为正数")
        elif name == "creep_poisson_ratio":
            if any(not -1 < value <= 0.5 for samples in series for value in samples):
                raise ValueError(f"{location}: 蠕变泊松比必须在 (-1,0.5] 内")
        elif name == "poisson_ratio":
            if anisotropic:
                # nu_rt 的范围还取决于 Er/Et，不能套用各向同性的 (-1,0.5)
                if any(not -1 < value < 1 for value in series[1]):
                    raise ValueError(f"{location}: nu_tt 必须在 (-1,1) 内")
            elif any(not -1 < value < 0.5 for value in series[0]):
                raise ValueError(f"{location}: 各向同性泊松比必须在 (-1,0.5) 内")
