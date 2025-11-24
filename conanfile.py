from conans import ConanFile, ConanException
import time

class Ctti(ConanFile):
    name = "ctti"
    url = "https::/github.com/Manu343726/ctti"
    license = "MIT"
    version = "0.0.2"
    exports = "*.hpp"
    build_policy = "missing"
    
    def _with_timeout(self, func, timeout=30):
        """Run a function with timeout"""
        import threading
        result = None
        exception = None
        
        def target():
            nonlocal result, exception
            try:
                result = func()
            except Exception as e:
                exception = e
        
        thread = threading.Thread(target=target)
        thread.start()
        thread.join(timeout)
        
        if thread.is_alive():
            raise ConanException(f"Operation timed out after {timeout} seconds. Please check your network connection.")
        if exception:
            raise exception
        return result
    
    def package(self):
        self.copy("*.hpp", src="include", dst="include")
