#include "json_tests.h"

#include <veer/utility/json_parser.h>

namespace veer::tests
{
    bool test_json_value_equal(const utility::json_value& _lhs, const utility::json_value& _rhs)
    {
        if(_lhs.get_type() != _rhs.get_type())
            return false;
        
        switch (_lhs.get_type()) 
        {
        case utility::json_value::type::object:
        {
            const utility::json_object& lhs_object = _lhs.get_object();
            const utility::json_object& rhs_object = _rhs.get_object();
            if(lhs_object.size() != rhs_object.size())
                return false;

            utility::json_object::const_iterator lhs_it = lhs_object.cbegin();
            utility::json_object::const_iterator rhs_it = lhs_object.cbegin();
            while(lhs_it != lhs_object.cend() && rhs_it != rhs_object.cend())
            {
                if(lhs_it->m_key != rhs_it->m_key)
                    return false;

                if(!test_json_value_equal(lhs_it->m_value, rhs_it->m_value))
                    return false;

                ++lhs_it;
                ++rhs_it;
            }

            return true;
        }
        case utility::json_value::type::array:
        {
            const utility::json_array& lhs_array = _lhs.get_array();
            const utility::json_array& rhs_array = _rhs.get_array();
            if(lhs_array.size() != rhs_array.size())
                return false;

            for(size_t i = 0u; i < lhs_array.size(); ++i)
            {
                if(!test_json_value_equal(lhs_array[i], rhs_array[i]))
                    return false;
            }

            return true;
        }
        case utility::json_value::type::string:
            return _lhs.get_string() == _rhs.get_string();
        case utility::json_value::type::number:
            return _lhs.get_number() == _rhs.get_number();
        case utility::json_value::type::boolean:
            return _lhs.get_boolean() == _rhs.get_boolean();
        case utility::json_value::type::null:
            return true;
        }

        return false;
    }

    result json_all()
    {
        const char* s_test_json = R"(
{
    "name": "miette",
    "age": 27.92,
    "silly": true,
    "brain_ref": null,
    "current_debuffs": ["hungry", "cold", "tired"],
    "cat": { "name": "vulkan", "age": "3", "silly": true, "brain_ref": null }
}
    )";
        containers::span<const byte_t> span(reinterpret_cast<const byte_t*>(s_test_json), c_string_utils::length(s_test_json));

        utility::json_object ref_root_object;
        ref_root_object.insert({utility::json_string("name"), utility::json_value(utility::json_string("miette"))});
        ref_root_object.insert({utility::json_string("age"), utility::json_value(27.92)});
        ref_root_object.insert({utility::json_string("silly"), utility::json_value(true)});
        ref_root_object.insert({utility::json_string("brain_ref"), utility::json_value()});

        {
            utility::json_array ref_debuff_array;
            ref_debuff_array.emplace_back("hungry");
            ref_debuff_array.emplace_back("cold");
            ref_debuff_array.emplace_back("tired");
            ref_root_object.insert({utility::json_string("current_debuffs"), utility::json_value(std::move(ref_debuff_array))});
        }

        {
            utility::json_object ref_cat_object;
            ref_cat_object.insert({utility::json_string("name"), utility::json_value(utility::json_string("vulkan"))});
            ref_cat_object.insert({utility::json_string("age"), utility::json_value(3.0)});
            ref_cat_object.insert({utility::json_string("silly"), utility::json_value(true)});
            ref_cat_object.insert({utility::json_string("brain_ref"), utility::json_value()});

            ref_root_object.insert({utility::json_string("cat"), utility::json_value(std::move(ref_cat_object))});
        }

        // we expect the above json to yield the following json_value 
        utility::json_value ref_value(std::move(ref_root_object));

        // parsing
        utility::json_value parsed_json_value = utility::json_parser(span);

        // comparisons
        VEER_TEST_ASSERT(test_json_value_equal(parsed_json_value, ref_value));

        return result::succeeded;
    }
} // namespace veer::tests