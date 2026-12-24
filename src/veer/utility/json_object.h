#pragma once

#include <veer/core/containers/string.h>
#include <veer/core/containers/resizable_array.h>
#include <veer/core/containers/stable_sorted_map.h>

namespace veer::utility
{
    struct json_value;

    using json_string = containers::string;
    using json_array = containers::resizable_array<json_value>;
    using json_object = containers::stable_sorted_map<json_string, json_value>;

    class json_value
    {
    public:
        enum class type
        {
            object,
            array,
            string,
            number,
            boolean,
            null,
        };

    public:
        json_value(json_object&& _object);
        json_value(json_array&& _array);
        json_value(json_string&& _string);
        json_value(double _number);
        json_value(bool _boolean);
        json_value();
        ~json_value();

        json_value(const json_value&) = delete;
        json_value& operator=(const json_value&) = delete;
        json_value(json_value&&);
        json_value& operator=(json_value&&);

    public:
        type get_type() const;
        const json_object& get_object() const;
        const json_array& get_array() const;
        const json_string& get_string() const;
        double get_number() const;
        bool get_boolean() const;

    private:
        void destroy();

    private:
        union
        {
            json_object m_object;
            json_array m_array;
            json_string m_string;
            double m_number;
            bool m_boolean;
            nullptr_t m_null;
        };

        type m_type;
    };
}