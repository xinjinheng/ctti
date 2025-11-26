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
            # Output detailed error information
            self.output.error("CTTI: Build failed with exception:")
            self.output.error(f"  Exception type: {type(e).__name__}")
            self.output.error(f"  Exception message: {str(e)}")
            self.output.error("\nCTTI: Build environment information:")
            self.output.error(f"  OS: {self.settings.os}")
            self.output.error(f"  Compiler: {self.settings.compiler}")
            self.output.error(f"  Compiler version: {self.settings.compiler.version}")
            self.output.error(f"  Build type: {self.settings.build_type}")
            self.output.error(f"  Architecture: {self.settings.arch}")
            self.output.error(f"  Python version: {sys.version}")
            
            # Try to get more detailed error logs if available
            if os.path.exists('CMakeCache.txt'):
                self.output.error("\nCTTI: CMakeCache.txt content:")
                with open('CMakeCache.txt', 'r') as f:
                    self.output.error(f.read())
            
            raise ConanException("CTTI: Build failed. Please check the error logs above for more information.")

    def test(self):
        try:
            self.run(os.path.join('.', 'bin', 'example'))
        except Exception as e:
            self.output.error("CTTI: Test failed with exception:")
            self.output.error(f"  Exception type: {type(e).__name__}")
            self.output.error(f"  Exception message: {str(e)}")
            raise ConanException("CTTI: Test failed. Please check the error logs above for more information.")
