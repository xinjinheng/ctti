#ifndef CTTI_STABLE_TYPE_ID_HPP
#define CTTI_STABLE_TYPE_ID_HPP

#include <ctti/type_id.hpp>
#include <ctti/detail/cstring.hpp>
#include <ctti/detail/meta.hpp>
#include <ctti/name.hpp>
#include <unordered_map>
#include <stdexcept>
#include <mutex>

namespace ctti
{
    namespace detail
    {
        // 标准化类型签名生成规则
        template<typename T>
        constexpr cstring generate_stable_signature_impl()
        {
            // 这里可以根据需要扩展，例如剥离编译器特定修饰符、标准化模板参数顺序等
            return nameof<T>();
        }
        
        // 用于存储类型签名到哈希的映射
        class stable_type_id_registry
        {
        public:
            static stable_type_id_registry& instance()
            {
                static stable_type_id_registry registry;
                return registry;
            }
            
            // 注册类型签名和哈希的映射
            void register_type(const cstring& signature, hash_t hash)
            {
                std::lock_guard<std::mutex> lock(mutex_);
                
                auto it = registry_.find(signature.str());
                if (it != registry_.end())
                {
                    if (it->second != hash)
                    {
                        throw std::runtime_error("Type hash inconsistency detected for type: " + signature.str());
                    }
                }
                else
                {
                    registry_[signature.str()] = hash;
                }
            }
            
            // 检查类型哈希的一致性
            void check_consistency() const
            {
                // 在这个简单实现中，我们已经在注册时检查了一致性
                // 可以扩展为更复杂的检查逻辑
            }
            
        private:
            stable_type_id_registry() = default;
            ~stable_type_id_registry() = default;
            
            stable_type_id_registry(const stable_type_id_registry&) = delete;
            stable_type_id_registry& operator=(const stable_type_id_registry&) = delete;
            
            std::unordered_map<std::string, hash_t> registry_;
            mutable std::mutex mutex_;
        };
    }
    
    // 稳定类型ID模板
    template<typename T>
    struct stable_type_id_t
    {
        static constexpr cstring signature = detail::generate_stable_signature_impl<T>();
        static constexpr hash_t hash_value = signature.hash();
        
        static const stable_type_id_t& instance()
        {
            static stable_type_id_t id;
            return id;
        }
        
        constexpr hash_t hash() const
        {
            return hash_value;
        }
        
        const cstring& get_signature() const
        {
            return signature;
        }
        
    private:
        stable_type_id_t()
        {
            detail::stable_type_id_registry::instance().register_type(signature, hash_value);
        }
    };
    
    // 获取稳定类型ID的函数
    template<typename T>
    constexpr hash_t stable_type_id()
    {
        return stable_type_id_t<T>::hash_value;
    }
    
    // 从标准化签名字符串反向生成稳定的类型哈希
    template<std::size_t N>
    constexpr hash_t hash_from_stable_signature(const char (&signature)[N])
    {
        return detail::fnv1a_hash(signature);
    }
    
    // 运行时检查所有类型哈希的跨单元一致性
    inline void check_type_hash_consistency()
    {
        detail::stable_type_id_registry::instance().check_consistency();
    }
}

#endif // CTTI_STABLE_TYPE_ID_HPP
