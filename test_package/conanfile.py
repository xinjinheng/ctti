from conans import ConanFile, CMake, ConanException
import os
import sys

version = os.getenv('CONAN_CTTI_VERSION', '0.0.1')
user    = os.getenv('CONAN_CTTI_USER', 'Manu343726')
channel = os.getenv('CONAN_CTTI_CHANNEL', 'testing')

class TestCtti(ConanFile):
    settings = 'os', 'compiler', 'build_type', 'arch'
    requires = (
        'ctti/{}@{}/{}'.format(version, user, channel)
    )
    generators = 'cmake'

    def build(self):
        try:
            cmake = CMake(self)
            cmake.configure()
            cmake.build()
        except Exception as e:
            self.output.error("Build failed with exception:")
            self.output.error(str(e))
            self.output.error("\nBuild environment information:")
            self.output.error(f"Compiler: {self.settings.compiler}")
            self.output.error(f"Compiler version: {self.settings.compiler.version}")
            self.output.error(f"Build type: {self.settings.build_type}")
            self.output.error(f"Architecture: {self.settings.arch}")
            self.output.error(f"OS: {self.settings.os}")
            self.output.error(f"OS version: {self.settings.os.version if hasattr(self.settings.os, 'version') else 'N/A'}")
            self.output.error("\nCMake command:")
            self.output.error(f"Configure: {cmake.command_line}")
            self.output.error(f"Build: {cmake.build_command_line}")
            raise ConanException(f"Build failed: {e}")

    def test(self):
        try:
            self.run(os.path.join('.', 'bin', 'example'))
        except Exception as e:
            self.output.error("Test failed with exception:")
            self.output.error(str(e))
            raise ConanException(f"Test failed: {e}")
