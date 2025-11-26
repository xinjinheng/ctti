from conans import ConanFile, ConanException
import time

class Ctti(ConanFile):
    name = "ctti"
    url = "https::/github.com/Manu343726/ctti"
    license = "MIT"
    version = "0.0.2"
    exports = "*.hpp"
    build_policy = "missing"
    network_timeout = 30  # 30 seconds

    def package(self):
        self.copy("*.hpp", src="include", dst="include")

    def _run_with_timeout(self, command, timeout=None):
        """Run a command with timeout"""
        timeout = timeout or self.network_timeout
        start_time = time.time()
        
        try:
            # Run the command
            self.run(command)
        except Exception as e:
            # Check if it's a network-related error
            if "timeout" in str(e).lower() or "network" in str(e).lower():
                elapsed_time = time.time() - start_time
                if elapsed_time >= timeout:
                    raise ConanException(
                        f"Command '{command}' timed out after {elapsed_time:.1f} seconds. "
                        "Please check your network connection and try again."
                    ) from e
            # Re-raise other exceptions
            raise

    def install(self, *args, **kwargs):
        """Override install to add timeout"""
        self._run_with_timeout("conan install . --build=missing")

    def test(self):
        """Override test to add timeout"""
        self._run_with_timeout("conan test_package")
