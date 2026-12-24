#include "json_object.h"

#include <veer/core/containers/resizable_array.h>
#include <veer/core/containers/stable_sorted_map.h>
#include <veer/core/containers/string.h>

namespace veer::utility
{
    json_value::json_value(json_object&& _object)
        : m_type{type::object}
        , m_object{std::move(_object)}
    {
    }

    json_value::json_value(json_array&& _array)
        : m_type{type::array}
        , m_array(std::move(_array))
    {
    }

    json_value::json_value(json_string&& _string)
        : m_type{type::string}
        , m_string{std::move(_string)}
    {
    }

    json_value::json_value(double _number)
        : m_type{type::number}
        , m_number{std::move(_number)}
    {
    }

    json_value::json_value(bool _boolean)
        : m_type{type::boolean}
        , m_boolean{std::move(_boolean)}
    {
    }

    json_value::json_value()
        : m_type{type::null}
        , m_null{nullptr}
    {
    }

    json_value::~json_value()
    {
        destroy();
    }

    json_value::json_value(json_value&& _other)
    {
        *this = std::move(_other);
    }

    json_value& json_value::operator=(json_value&& _other)
    {
        destroy();
        m_type = _other.m_type;

        // init non trivial members before moving into to avoid calling move ctor on uninit members
        switch (m_type)
        {
        case type::object:
            new (&m_object) json_string();
            m_object = std::move(_other.m_object);
            break;
        case type::array:
            new (&m_array) json_string();
            m_array = std::move(_other.m_array);
            break;
        case type::string:
            new (&m_string) json_string();
            m_string = std::move(_other.m_string);
            break;
        case type::number:
            m_number = std::move(_other.m_number);
            break;
        case type::boolean:
            m_boolean = std::move(_other.m_boolean);
            break;
        case type::null:
            m_null = std::move(_other.m_null);
            break;
        }

        _other.m_type = type::null;
        _other.m_null = nullptr;

        return *this;
    }

    void json_value::destroy()
    {
        switch (m_type)
        {
        case type::object:
            std::destroy_at(&m_object);
            break;
        case type::array:
            std::destroy_at(&m_array);
            break;
        case type::string:
            std::destroy_at(&m_string);
            break;
        default:
            break;
        }
        m_type = type::null;
    }

    json_value::type json_value::get_type() const
    {
        return m_type;
    }
    const json_object& json_value::get_object() const
    {
        VEER_ASSERT(m_type == type::object, "Calling json_value::get_object while not of object type. Undefined Behaviour");
        return m_object;
    }
    const json_array& json_value::get_array() const
    {
        VEER_ASSERT(m_type == type::array, "Calling json_value::get_array while not of array type. Undefined Behaviour");
        return m_array;
    }
    const json_string& json_value::get_string() const
    {
        VEER_ASSERT(m_type == type::string, "Calling json_value::get_string while not of string type. Undefined Behaviour");
        return m_string;
    }
    double json_value::get_number() const
    {
        VEER_ASSERT(m_type == type::number, "Calling json_value::get_number while not of number type. Undefined Behaviour");
        return m_number;
    }
    bool json_value::get_boolean() const
    {
        VEER_ASSERT(m_type == type::boolean, "Calling json_value::get_boolean while not of boolean type. Undefined Behaviour");
        return m_boolean;
    }
} // namespace veer::utility