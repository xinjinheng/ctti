#include <ctti/nameof.hpp>
#include <ctti/type_id.hpp>
#include <ctti/serialization.hpp>
#include <ctti/detail/error.hpp>
#include <ctti/detail/exception.hpp>
#include <iostream>
#include <sstream>
#include <nlohmann/json.hpp>

using namespace ctti;
using namespace ctti::detail::error;

// Test struct for serialization
CTTI_DEFINE_SYMBOL(id);
CTTI_DEFINE_SYMBOL(name);
CTTI_DEFINE_SYMBOL(age);
CTTI_DEFINE_SYMBOL(active);

struct User
{
    int id;
    std::string name;
    int age;
    bool active;

    using ctti_model = ctti::model<symbols::id, symbols::name, symbols::age, symbols::active>;
};

int main()
{
    // Set log level to DEBUG to see all messages
    Logger::instance().set_log_level(LogLevel::DEBUG);
    Logger::instance().set_log_file("ctti_test.log");

    std::cout << "=== CTTI Exception Handling and Logging Test ===\n\n";

    // Test 1: Basic nameof and type_id functionality
    std::cout << "Test 1: Basic nameof and type_id functionality\n";
    std::cout << "nameof<int>(): " << nameof<int>() << std::endl;
    std::cout << "nameof<User>(): " << nameof<User>() << std::endl;
    
    auto type_id_int = type_id<int>();
    auto type_id_user = type_id<User>();
    std::cout << "type_id<int>().name(): " << type_id_int.name() << std::endl;
    std::cout << "type_id<User>().name(): " << type_id_user.name() << std::endl;
    std::cout << "type_id<int>().hash(): " << type_id_int.hash() << std::endl;
    std::cout << "type_id<User>().hash(): " << type_id_user.hash() << std::endl;
    std::cout << std::endl;

    // Test 2: Serialization and deserialization
    std::cout << "Test 2: Serialization and deserialization\n";
    User user1{1, "John Doe", 30, true};
    
    // Serialize to JSON
    nlohmann::json json;
    serialization::serialize(serialization::json_writer(json), user1);
    std::cout << "Serialized JSON: " << json.dump() << std::endl;
    
    // Deserialize from JSON
    User user2;
    serialization::deserialize(serialization::json_reader(json), user2);
    std::cout << "Deserialized User: id=" << user2.id << ", name=" << user2.name << ", age=" << user2.age << ", active=" << user2.active << std::endl;
    std::cout << std::endl;

    // Test 3: Deserialization type mismatch (should throw exception)
    std::cout << "Test 3: Deserialization type mismatch\n";
    try
    {
        // Create JSON with type mismatch (age is string instead of int)
        auto json_mismatch = nlohmann::json::parse(R"({"id":2,"name":"Jane Smith","age":"thirty","active":false})");
        User user3;
        serialization::deserialize(serialization::json_reader(json_mismatch), user3);
        std::cout << "ERROR: Should have thrown an exception!" << std::endl;
    }
    catch(const std::domain_error& e)
    {
        std::cout << "SUCCESS: Caught expected domain_error: " << e.what() << std::endl;
    }
    catch(const std::exception& e)
    {
        std::cout << "ERROR: Caught unexpected exception type: " << typeid(e).name() << ", message: " << e.what() << std::endl;
    }
    std::cout << std::endl;

    // Test 4: Custom exception throwing
    std::cout << "Test 4: Custom exception throwing\n";
    try
    {
        CTTI_THROW_INVALID_ARGUMENT("This is a test invalid argument exception");
    }
    catch(const std::invalid_argument& e)
    {
        std::cout << "SUCCESS: Caught expected invalid_argument: " << e.what() << std::endl;
    }
    
    try
    {
        CTTI_THROW_RUNTIME_ERROR("This is a test runtime exception");
    }
    catch(const std::runtime_error& e)
    {
        std::cout << "SUCCESS: Caught expected runtime_error: " << e.what() << std::endl;
    }
    std::cout << std::endl;

    std::cout << "=== Test Complete ===\n";
    std::cout << "Check ctti_test.log for detailed debug information.\n";

    return 0;
}
