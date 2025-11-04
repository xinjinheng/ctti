#ifndef CTTI_CODEGEN_HPP
#define CTTI_CODEGEN_HPP

#include <ctti/model.hpp>
#include <ctti/symbol.hpp>
#include <ctti/detail/meta.hpp>
#include <ctti/name.hpp>
#include <string>
#include <vector>
#include <sstream>
#include <type_traits>

namespace ctti
{
    namespace meta
    {
        // 元数据导出模板
        template<typename T>
        struct export_type
        {
            static constexpr auto name = nameof<T>();
            static constexpr auto symbols = get_model<T>::symbols;
            static constexpr auto base_classes = get_model<T>::base_classes;
            
            // 生成类型元数据的字符串表示
            static std::string generate_metadata()
            {
                std::ostringstream oss;
                oss << "Type: " << name.str() << std::endl;
                
                oss << "Members: " << std::endl;
                meta::foreach<symbols>([&](auto symbol) {
                    using Symbol = decltype(symbol);
                    oss << "  - " << Symbol::name().str() << ": " << nameof<typename Symbol::type>().str() << std::endl;
                });
                
                oss << "Base Classes: " << std::endl;
                meta::foreach<base_classes>([&](auto base) {
                    using Base = decltype(base);
                    oss << "  - " << Base::name().str() << std::endl;
                });
                
                return oss.str();
            }
        };
    }
    
    namespace codegen
    {
        // 类型映射模板
        template<typename T>
        struct type_mapping
        {
            static constexpr auto name = nameof<T>();
            static constexpr auto mapped_name = name;
        };
        
        // 特殊类型的映射
        template<> struct type_mapping<std::string> { static constexpr auto mapped_name = cstring("PyUnicode"); };
        template<> struct type_mapping<int> { static constexpr auto mapped_name = cstring("PyLong"); };
        template<> struct type_mapping<double> { static constexpr auto mapped_name = cstring("PyFloat"); };
        
        // 代码生成模板基类
        template<typename T, template<typename> typename Generator>
        struct code_generator
        {
            static std::string generate()
            {
                return Generator<T>::generate();
            }
        };
        
        // Python绑定代码生成器示例
        template<typename T>
        struct python_binding_generator
        {
            static std::string generate()
            {
                std::ostringstream oss;
                auto type_name = nameof<T>().str();
                auto py_type_name = (type_name + "_Type").c_str();
                
                // 生成类型定义
                oss << "static PyTypeObject " << py_type_name << " = {" << std::endl;
                oss << "    PyVarObject_HEAD_INIT(NULL, 0)" << std::endl;
                oss << "    .tp_name = \"" << type_name << "\"," << std::endl;
                oss << "    .tp_doc = \"" << type_name << " type\"," << std::endl;
                oss << "    .tp_basicsize = sizeof(" << type_name << ")," << std::endl;
                oss << "    .tp_itemsize = 0," << std::endl;
                oss << "    .tp_flags = Py_TPFLAGS_DEFAULT," << std::endl;
                oss << "    .tp_new = PyType_GenericNew," << std::endl;
                oss << "};" << std::endl << std::endl;
                
                // 生成成员访问器
                meta::foreach<typename get_model<T>::symbols>([&](auto symbol) {
                    using Symbol = decltype(symbol);
                    auto member_name = Symbol::name().str();
                    auto member_type = nameof<typename Symbol::type>().str();
                    auto mapped_type = type_mapping<typename Symbol::type>::mapped_name.str();
                    
                    // 生成getter
                    oss << "static PyObject* " << type_name << "_get_" << member_name << "(PyObject* self, void* closure)" << std::endl;
                    oss << "{" << std::endl;
                    oss << "    " << type_name << "* obj = reinterpret_cast<" << type_name << "*>(self);" << std::endl;
                    oss << "    return " << mapped_type << "_From" << member_type << "(obj->" << member_name << ");" << std::endl;
                    oss << "}" << std::endl << std::endl;
                    
                    // 生成setter
                    oss << "static int " << type_name << "_set_" << member_name << "(PyObject* self, PyObject* value, void* closure)" << std::endl;
                    oss << "{" << std::endl;
                    oss << "    " << type_name << "* obj = reinterpret_cast<" << type_name << "*>(self);" << std::endl;
                    oss << "    if (!Py" << mapped_type << "_Check(value)) {" << std::endl;
                    oss << "        PyErr_Format(PyExc_TypeError, \"Expected a %s\", \"" << mapped_type << "\");" << std::endl;
                    oss << "        return -1;" << std::endl;
                    oss << "    }" << std::endl;
                    oss << "    obj->" << member_name << " = Py" << mapped_type << "_As" << member_type << "(value);" << std::endl;
                    oss << "    return 0;" << std::endl;
                    oss << "}" << std::endl << std::endl;
                });
                
                // 生成成员定义
                oss << "static PyGetSetDef " << type_name << "_getseters[] = {" << std::endl;
                meta::foreach<typename get_model<T>::symbols>([&](auto symbol) {
                    using Symbol = decltype(symbol);
                    auto member_name = Symbol::name().str();
                    
                    oss << "    {\"" << member_name << "\", (getter)&" << type_name << "_get_" << member_name << ", (setter)&" << type_name << "_set_" << member_name << ", \"" << member_name << "\", NULL}," << std::endl;
                });
                oss << "    {NULL}  /* Sentinel */" << std::endl;
                oss << "};" << std::endl << std::endl;
                
                // 生成模块初始化代码
                oss << "static PyModuleDef " << type_name << "_module = {" << std::endl;
                oss << "    PyModuleDef_HEAD_INIT," << std::endl;
                oss << "    .m_name = \"" << type_name << "\"," << std::endl;
                oss << "    .m_doc = \"" << type_name << " module\"," << std::endl;
                oss << "    .m_size = -1," << std::endl;
                oss << "};" << std::endl << std::endl;
                
                oss << "PyMODINIT_FUNC PyInit_" << type_name << "()" << std::endl;
                oss << "{" << std::endl;
                oss << "    PyObject* m;" << std::endl;
                oss << "    if (PyType_Ready(&" << py_type_name << ") < 0)" << std::endl;
                oss << "        return NULL;" << std::endl;
                oss << "    m = PyModule_Create(&" << type_name << "_module);" << std::endl;
                oss << "    if (m == NULL)" << std::endl;
                oss << "        return NULL;" << std::endl;
                oss << "    Py_INCREF(&" << py_type_name << ");" << std::endl;
                oss << "    if (PyModule_AddObject(m, \"" << type_name << "\", (PyObject*)&" << py_type_name << ") < 0)" << std::endl;
                oss << "    {" << std::endl;
                oss << "        Py_DECREF(&" << py_type_name << ");" << std::endl;
                oss << "        Py_DECREF(m);" << std::endl;
                oss << "        return NULL;" << std::endl;
                oss << "    }" << std::endl;
                oss << "    return m;" << std::endl;
                oss << "}" << std::endl;
                
                return oss.str();
            }
        };
    }
}

#endif // CTTI_CODEGEN_HPP
