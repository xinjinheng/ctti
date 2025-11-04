#ifndef CTTI_CODEGEN_HPP
#define CTTI_CODEGEN_HPP

#include <ctti/model.hpp>
#include <ctti/symbol.hpp>
#include <ctti/detail/meta.hpp>
#include <ctti/name.hpp>
#include <string>
#include <sstream>
#include <tuple>

namespace ctti
{
    namespace codegen
    {
        // 元数据导出模板
        template<typename T>
            requires has_model<T>::value
        struct export_meta
        {
            static constexpr auto generate()
            {
                std::stringstream ss;
                
                // 生成类型元数据
                ss << "Type: " << nameof<T>().str() << "\n";
                ss << "Members:\n";
                
                // 生成成员元数据
                generate_members(ss, typename get_model<T>::symbols{});
                
                return ss.str();
            }
            
        private:
            // 生成成员元数据的辅助函数
            template<typename... Symbols>
            static void generate_members(std::stringstream& ss, meta::list<Symbols...>)
            {
                (generate_member<Symbols>(ss), ...);
            }
            
            // 生成单个成员元数据的辅助函数
            template<typename Symbol>
            static void generate_member(std::stringstream& ss)
            {
                using T = std::decay_t<decltype(Symbol::template get_member<T>())>;
                ss << "  - " << Symbol::template member_name<T>().str() << ": " 
                   << nameof<T>().str() << "\n";
            }
        };
        
        // 类型映射模板
        template<typename CppType, typename TargetType>
        struct type_map
        {
            static constexpr const char* target_type_name = nameof<TargetType>().str();
            
            static std::string convert(const CppType& value)
            {
                std::stringstream ss;
                ss << value;
                return ss.str();
            }
        };
        
        // 代码生成模板基类
        template<typename T, typename TargetLanguage>
            requires has_model<T>::value
        struct code_generator
        {
            static constexpr auto generate()
            {
                std::stringstream ss;
                
                // 生成目标语言的绑定代码
                generate_header(ss);
                generate_body(ss);
                generate_footer(ss);
                
                return ss.str();
            }
            
        protected:
            static void generate_header(std::stringstream& ss) {}
            static void generate_body(std::stringstream& ss) {}
            static void generate_footer(std::stringstream& ss) {}
            
            // 生成成员访问代码的辅助函数
            template<typename... Symbols>
            static void generate_member_access(std::stringstream& ss, meta::list<Symbols...>)
            {
                (generate_member_access_impl<Symbols>(ss), ...);
            }
            
            // 生成单个成员访问代码的辅助函数
            template<typename Symbol>
            static void generate_member_access_impl(std::stringstream& ss)
            {
                using MemberType = typename Symbol::template value_type<T>;
                
                ss << "  // Accessor for member: " << Symbol::template member_name<T>().str() << "\n";
                ss << "  " << type_map<MemberType, typename TargetLanguage::template get_type<MemberType>>::target_type_name 
                   << " get_" << Symbol::template member_name<T>().str() << "() const { return " 
                   << type_map<MemberType, typename TargetLanguage::template get_type<MemberType>>::convert(value.*Symbol::template get_member<T>()) 
                   << "; }\n";
            }
        };
        
        // Python绑定代码生成器示例
        struct python_language
        {
            template<typename T>
            struct get_type { using type = T; };
            
            template<> struct get_type<std::string> { using type = PyObject*; };
            template<> struct get_type<int> { using type = PyObject*; };
            template<> struct get_type<double> { using type = PyObject*; };
        };
        
        template<typename T>
            requires has_model<T>::value
        struct python_code_generator : code_generator<T, python_language>
        {
        protected:
            static void generate_header(std::stringstream& ss)
            {
                ss << "#include <Python.h>\n";
                ss << "#include <string>\n";
                ss << "\n";
                ss << "extern \"C\" {\n";
                ss << "\n";
            }
            
            static void generate_body(std::stringstream& ss)
            {
                ss << "// Python wrapper for class: " << nameof<T>().str() << "\n";
                ss << "static PyObject* " << nameof<T>().str() << "_new(PyTypeObject* type, PyObject* args, PyObject* kwds)\n";
                ss << "{\n";
                ss << "  " << nameof<T>().str() << "* self = new " << nameof<T>().str() << "();\n";
                ss << "  return PyType_GenericNew(type, args, kwds);\n";
                ss << "}\n";
                ss << "\n";
                
                // 生成成员访问器
                code_generator<T, python_language>::generate_member_access(ss, typename get_model<T>::symbols{});
            }
            
            static void generate_footer(std::stringstream& ss)
            {
                ss << "\n";
                ss << "static PyMethodDef " << nameof<T>().str() << "_methods[] = {\n";
                ss << "  { NULL }  /* Sentinel */\n";
                ss << "};\n";
                ss << "\n";
                ss << "static PyTypeObject " << nameof<T>().str() << "_type = {\n";
                ss << "  PyVarObject_HEAD_INIT(NULL, 0)\n";
                ss << "  .tp_name = \"" << nameof<T>().str() << "\",\n";
                ss << "  .tp_doc = \"" << nameof<T>().str() << " object\",\n";
                ss << "  .tp_basicsize = sizeof(" << nameof<T>().str() << "),\n";
                ss << "  .tp_itemsize = 0,\n";
                ss << "  .tp_flags = Py_TPFLAGS_DEFAULT,\n";
                ss << "  .tp_new = " << nameof<T>().str() << "_new,\n";
                ss << "};\n";
                ss << "\n";
                ss << "PyMODINIT_FUNC PyInit_" << nameof<T>().str() << "()\n";
                ss << "{\n";
                ss << "  PyObject* m;\n";
                ss << "  if (PyType_Ready(&" << nameof<T>().str() << "_type) < 0)\n";
                ss << "    return NULL;\n";
                ss << "\n";
                ss << "  m = PyModule_Create(&" << nameof<T>().str() << "_module);\n";
                ss << "  if (m == NULL)\n";
                ss << "    return NULL;\n";
                ss << "\n";
                ss << "  Py_INCREF(&" << nameof<T>().str() << "_type);\n";
                ss << "  PyModule_AddObject(m, \"" << nameof<T>().str() << "\", (PyObject*)&" << nameof<T>().str() << "_type);\n";
                ss << "\n";
                ss << "  return m;\n";
                ss << "}\n";
                ss << "\n";
                ss << "static PyModuleDef " << nameof<T>().str() << "_module = {\n";
                ss << "  PyModuleDef_HEAD_INIT,\n";
                ss << "  \"" << nameof<T>().str() << "\",\n";
                ss << "  NULL,\n";
                ss << "  -1,\n";
                ss << "  " << nameof<T>().str() << "_methods,\n";
                ss << "};\n";
                ss << "\n";
                ss << "}"\n";
            }
        };
    }
}

#endif // CTTI_CODEGEN_HPP
