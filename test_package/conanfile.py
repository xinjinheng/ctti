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
            # Capture detailed build error information
            error_msg = f"Build failed with exception: {type(e).__name__}: {e}\n"
            error_msg += f"Compiler: {self.settings.compiler}\n"
            error_msg += f"Compiler version: {self.settings.compiler.version}\n"
            error_msg += f"Build type: {self.settings.build_type}\n"
            error_msg += f"Architecture: {self.settings.arch}\n"
            error_msg += f"OS: {self.settings.os}\n"
            
            # Try to find and include build logs
            if os.path.exists('CMakeCache.txt'):
                with open('CMakeCache.txt', 'r') as f:
                    error_msg += f"\nCMakeCache.txt:\n{f.read()[:1000]}..."  # First 1000 chars
            
            if os.path.exists('CMakeFiles/CMakeError.log'):
                with open('CMakeFiles/CMakeError.log', 'r') as f:
                    error_msg += f"\nCMakeError.log:\n{f.read()[:2000]}..."  # First 2000 chars
            
            raise ConanException(error_msg) from e

    def test(self):
        try:
            self.run(os.path.join('.', 'bin', 'example'))
        except Exception as e:
            error_msg = f"Test failed with exception: {type(e).__name__}: {e}\n"
            error_msg += f"Test executable: {os.path.join('.', 'bin', 'example')}\n"
            raise ConanException(error_msg) from e
