from conan import ConanFile
from conan.errors import ConanInvalidConfiguration
from conan.tools.build import check_min_cppstd
from conan.tools.cmake import CMake, CMakeDeps, CMakeToolchain, cmake_layout
from conan.tools.files import copy
from conan.tools.scm import Version


class SolidPrinciple(ConanFile):
    name = "solid_principle"
    version = "0.1.0"
    package_type = "library"

    _PROJECT_NAME_UP = name.upper()

    license = "MIT"
    author = "j_arb.learn_cpp"
    description = "SOLID Principle with cxx20 module"
    topics = ("cxx20", "modules", "cmake", "conanfile")

    settings = ("os", "compiler", "build_type", "arch")
    options = {
        "build_app": [True, False],
        "core_type": ["static", "shared", "interface"],
        "fPIC": [True, False],
        "enable_warning": [True, False],
        "warning_as_error": [True, False],
        "sync_main_resource": [True, False],
        "sync_test_resource": [True, False],
    }
    default_options = {
        "build_app": True,
        "core_type": "static",
        "fPIC": True,
        "enable_warning": True,
        "warning_as_error": False,
        "sync_main_resource": True,
        "sync_test_resource": True,
    }

    def export_sources(self):
        copy(
            self,
            "CMakeLists.txt",
            src=self.recipe_folder,
            dst=self.export_sources_folder,
        )
        copy(self, "LICENSE/*", src=self.recipe_folder, dst=self.export_sources_folder)
        copy(self, "cmake/*", src=self.recipe_folder, dst=self.export_sources_folder)
        copy(
            self,
            "src/*",
            src=self.recipe_folder,
            dst=self.export_sources_folder,
            excludes=(
                "*/resources/*.env",
                "*/resources/*.env.production",
            ),
        )

    def validate(self):
        check_min_cppstd(self, "20")

        _compiler = self.settings.compiler
        _compiler_version = Version(_compiler.version)

        if _compiler == "gcc" and _compiler_version < "14":
            raise ConanInvalidConfiguration("C++20 modules require GCC 14 or newer.")
        if _compiler == "clang" and _compiler_version < "17":
            raise ConanInvalidConfiguration("C++20 modules requires Clang 17 or newer.")
        if _compiler == "apple-clang" and _compiler_version < "16":
            raise ConanInvalidConfiguration(
                "C++20 modules requires AppleClang 16 (XCODE 16) or newer."
            )
        if _compiler == "msvc" and _compiler_version < "193":
            raise ConanInvalidConfiguration(
                "C++20 modules requires Visual Studio 2022 (MSVC 193) or newer."
            )

    def config_options(self):
        if self.settings.os == "Windows":
            self.options.rm_safe("fPIC")

    def configure(self):
        if self.options.core_type == "static":
            self.package_type = "static-library"
        elif self.options.core_type == "shared":
            self.package_type = "shared-library"
            self.options.rm_safe("fPIC")
        elif self.options.core_type == "interface":
            self.package_type = "header-library"
            self.options.rm_safe("fPIC")

    def layout(self):
        _build_dir = self.conf.get(
            "tools.cmake.cmake_layout:build_folder", default="out/build/default"
        )
        cmake_layout(self, build_folder=_build_dir)

    def build_requirements(self):
        self.tool_requires("cmake/[>=3.30 <4.0]")
        self.tool_requires("ninja/[>=1.11 <2.0]")
        self._test_requirements()

    def _test_requirements(self):
        if not self.conf.get("tools.build:skip_test", default=False, check_type=bool):
            self.test_requires("catch2/[3.16 <4.0]")

    def requirements(self):
        pass

    def generate(self):
        _tc = CMakeToolchain(self)

        _tc.cache_variables[f"{self._PROJECT_NAME_UP}_BUILD_APP"] = bool(
            self.options.build_app
        )

        _tc.cache_variables[f"{self._PROJECT_NAME_UP}_CORE_TYPE"] = str(
            self.options.core_type
        ).upper()

        _tc.cache_variables[f"{self._PROJECT_NAME_UP}_ENABLE_WARNING"] = bool(
            self.options.enable_warning
        )
        _tc.cache_variables[f"{self._PROJECT_NAME_UP}_WARNING_AS_ERROR"] = bool(
            self.options.warning_as_error
        )

        _tc.cache_variables[f"{self._PROJECT_NAME_UP}_SYNC_MAIN_RESOURCE"] = bool(
            self.options.sync_main_resource
        )
        _tc.cache_variables[f"{self._PROJECT_NAME_UP}_SYNC_TEST_RESOURCE"] = bool(
            self.options.sync_test_resource
        )

        _skip_test = self.conf.get(
            "tools.build:skip_test", default=False, check_type=bool
        )
        _tc.cache_variables["BUILD_TESTING"] = not _skip_test
        _tc.cache_variables[f"{self._PROJECT_NAME_UP}_BUILD_TESTING"] = not _skip_test

        _tc.cache_variables[f"{self._PROJECT_NAME_UP}_INSTALL"] = True

        _tc.generate()

        _deps = CMakeDeps(self)
        _deps.generate()

    def build(self):
        _cmake = Cmake(self)
        _cmake.configure()
        _cmake.build()

    def package(self):
        pass

    def package_id(self):
        if self.info.options.core_type == "interface":
            self.info.clear()

    def package_info(self):
        pass
