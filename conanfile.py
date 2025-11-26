from conans import ConanFile, ConanException
import time

class Ctti(ConanFile):
    name = "ctti"
    url = "https::/github.com/Manu343726/ctti"
    license = "MIT"
    version = "0.0.2"
    exports = "*.hpp"
    build_policy = "missing"
    
    # Network timeout settings (in seconds)
    NETWORK_TIMEOUT = 30

    def package(self):
        self.copy("*.hpp", src="include", dst="include")
    
    def _with_timeout(self, func, *args, **kwargs):
        """Run a function with timeout"""
        import threading
        result = [None]
        exception = [None]
        
        def target():
            try:
                result[0] = func(*args, **kwargs)
            except Exception as e:
                exception[0] = e
        
        thread = threading.Thread(target=target)
        thread.daemon = True
        thread.start()
        thread.join(self.NETWORK_TIMEOUT)
        
        if thread.is_alive():
            raise ConanException(
                f"CTTI: Operation timed out after {self.NETWORK_TIMEOUT} seconds. "
                "Please check your network connection and try again."
            )
        if exception[0]:
            raise exception[0]
        return result[0]
