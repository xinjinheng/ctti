#include <ctti/nameof.hpp>
#include <ctti/model.hpp>
#include <ctti/symbol.hpp>
#include <ctti/contract.hpp>
#include <ctti/stable_type_id.hpp>
#include <ctti/serialization_adapter.hpp>
#include <ctti/safe_cast.hpp>
#include <ctti/codegen.hpp>
#include <iostream>
#include <fstream>
#include <vector>

// 定义一些符号
CTTI_DEFINE_SYMBOL(a)
CTTI_DEFINE_SYMBOL(b)
CTTI_DEFINE_SYMBOL(c)
CTTI_DEFINE_SYMBOL(d)
CTTI_DEFINE_SYMBOL(value)
CTTI_DEFINE_SYMBOL(name)
CTTI_DEFINE_SYMBOL(items)

// 定义一个简单的结构体
struct MyStruct
{
    int a;
    float b;
    std::string c;
    
    // 定义CTTI模型
    using ctti_model = ctti::model<a, b, c>;
};

// 定义一个嵌套结构体
struct NestedStruct
{
    MyStruct value;
    std::string name;
    std::vector<int> items;
    
    // 定义CTTI模型
    using ctti_model = ctti::model<value, name, items>;
};

// 定义一个JSON格式特性
struct JSONFormat
{
    static constexpr bool numeric_as_string = false;
};

// 定义一个Binary格式特性
struct BinaryFormat
{
    static constexpr bool numeric_as_string = false;
    static constexpr bool compression = true;
};

// 注册自定义类型转换
struct MyInt
{
    int value;
    
    MyInt(int v) : value(v) {}
};

struct MyFloat
{
    float value;
    
    MyFloat(float v) : value(v) {}
};

namespace ctti
{
    namespace serialization
    {
        template<typename Format>
        struct adapt<MyInt, Format>
        {
            template<typename OutputStream>
            static void serialize(const MyInt& value, OutputStream& os)
            {
                adapt<int, Format>::serialize(value.value, os);
            }
            
            template<typename InputStream>
            static void deserialize(MyInt& value, InputStream& is)
            {
                int v;
                adapt<int, Format>::deserialize(v, is);
                value = MyInt(v);
            }
        };
        
        template<typename Format>
        struct adapt<MyFloat, Format>
        {
            template<typename OutputStream>
            static void serialize(const MyFloat& value, OutputStream& os)
            {
                adapt<float, Format>::serialize(value.value, os);
            }
            
            template<typename InputStream>
            static void deserialize(MyFloat& value, InputStream& is)
            {
                float v;
                adapt<float, Format>::deserialize(v, is);
                value = MyFloat(v);
            }
        };
    }
}

int main()
{
    // 示例1：编译期类型成员完整性校验
    std::cout << "=== Example 1: Compile-time member contract check ===\n";
    
    // 定义契约：MyStruct必须包含a和b，不能包含d
    using MyContract = ctti::member_contract<MyStruct, 
        ctti::required<a>, 
        ctti::required<b>, 
        ctti::forbidden<d>>;
    
    static_assert(MyContract::value, "MyStruct violates contract");
    std::cout << "MyStruct passes contract check\n\n";
    
    // 示例2：跨编译单元的类型哈希一致性保障
    std::cout << "=== Example 2: Stable type ID check ===\n";
    
    constexpr ctti::hash_t hash1 = ctti::stable_type_id<MyStruct>();
    constexpr ctti::hash_t hash2 = ctti::hash_from_stable_signature(ctti::stable_type_id_t<MyStruct>::signature.str().c_str());
    
    static_assert(hash1 == hash2, "Type hash inconsistency");
    std::cout << "MyStruct has stable type hash: 0x" << std::hex << hash1 << std::dec << "\n\n";
    
    // 示例3：编译期反射驱动的序列化格式自适应生成
    std::cout << "=== Example 3: Serialization adapter ===\n";
    
    MyStruct obj1 { 42, 3.14f, "Hello, CTTI!" };
    
    // 序列化为JSON格式
    std::stringstream json_ss;
    ctti::serialization::adapt<MyStruct, JSONFormat>::serialize(obj1, json_ss);
    std::cout << "JSON serialization: " << json_ss.str() << "\n";
    
    // 序列化为Binary格式
    std::stringstream binary_ss;
    ctti::serialization::adapt<MyStruct, BinaryFormat>::serialize(obj1, binary_ss);
    std::cout << "Binary serialization size: " << binary_ss.str().size() << " bytes\n\n";
    
    // 示例4：编译期类型转换的安全校验与自动适配
    std::cout << "=== Example 4: Safe cast ===\n";
    
    int i = 42;
    float f = ctti::safe_cast<float>(i);
    std::cout << "Safe cast int to float: " << i << " -> " << f << "\n";
    
    MyInt my_int(123);
    MyFloat my_float = ctti::safe_cast<MyFloat>(my_int);
    std::cout << "Safe cast MyInt to MyFloat: " << my_int.value << " -> " << my_float.value << "\n\n";
    
    // 示例5：基于编译期符号解析的代码生成
    std::cout << "=== Example 5: Code generation ===\n";
    
    // 生成Python绑定代码
    std::string python_code = ctti::codegen::python_code_generator<MyStruct>::generate();
    std::cout << "Generated Python binding code for MyStruct:\n" << python_code << "\n";
    
    // 检查类型哈希一致性
    ctti::check_type_hash_consistency();
    
    std::cout << "All examples passed!\n";
    return 0;
}
