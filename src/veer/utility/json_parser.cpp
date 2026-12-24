#include "json_parser.h"

#include <veer/core/containers/span.h>
#include <veer/core/containers/static_array.h>
#include <veer/core/core.h>
#include <veer/utility/json_object.h>

namespace veer::utility
{
    namespace
    {
        static constexpr byte_t s_left_square_bracket = 0x5B;
        static constexpr byte_t s_left_curly_bracket = 0x7B;
        static constexpr byte_t s_right_square_bracket = 0x5D;
        static constexpr byte_t s_right_curly_bracket = 0x7D;
        static constexpr byte_t s_quotation_mark = 0x22;
        static constexpr byte_t s_escape = 0x5C;
        static constexpr byte_t s_colon = 0x3A;
        static constexpr byte_t s_comma = 0x2C;
        static constexpr byte_t s_digit_0 = 0x30;
        static constexpr byte_t s_digit_9 = 0x39;
        static constexpr byte_t s_char_A = 0x41;
        static constexpr byte_t s_char_F = 0x46;
        static constexpr byte_t s_char_a = 0x61;
        static constexpr byte_t s_char_f = 0x66;
    } // namespace

    void s_get_line_and_col(const containers::span<const byte_t> _buffer, size_t _pos, size_t& _line, size_t& _col)
    {
        _line = 1u;
        _col = 0u;
        for (size_t i = 0; i < math::min(_pos, _buffer.size()); ++i)
        {
            if (_buffer[i] == static_cast<byte_t>('\n'))
            {
                _line++;
                _col = 0u;
            }
            else
            {
                _col++;
            }
        }
    }

#define JSON_PARSER_LOG_ERROR(_buffer, _pos, _msg)                                                                                                                                 \
    {                                                                                                                                                                              \
        size_t line, col;                                                                                                                                                          \
        s_get_line_and_col((_buffer), (_pos), line, col);                                                                                                                          \
        VEER_LOG_ERROR("JSON Parser Error at line" << line << " char " << col << " : " << _msg)                                                                                    \
        VEER_BREAKPOINT();                                                                                                                                                         \
    }

#define INC_POS_SAFE_RETURN(_pos, _inc, _buffer, _return)                                                                                                                          \
    if (_pos + (_inc) >= (_buffer).size())                                                                                                                                         \
    {                                                                                                                                                                              \
        JSON_PARSER_LOG_ERROR(_buffer, _pos, "End of file reached unexpectedly");                                                                                                  \
        return _return;                                                                                                                                                            \
    }                                                                                                                                                                              \
    _pos += (_inc);

#define INC_POS_SAFE(_pos, _inc, _buffer) INC_POS_SAFE_RETURN(_pos, _inc, _buffer, false)

    bool is_same(const containers::span<const byte_t> _lhs, const containers::span<const byte_t> _rhs)
    {
        if (_lhs.size() != _rhs.size())
            return false;

        for (size_t i = 0u; i < _lhs.size(); ++i)
        {
            if (_lhs[i] != _rhs[i])
                return false;
        }
        return true;
    }

    bool is_any(const byte_t _byte, containers::span<const byte_t> _char_to_test)
    {
        for (const byte_t test : _char_to_test)
        {
            if (_byte == test)
                return true;
        }
        return false;
    }

    bool is_whitespace(const byte_t _byte)
    {
        //  ws = *(
        //      %x20 /              ; Space
        //      %x09 /              ; Horizontal tab
        //      %x0A /              ; Line feed or New line
        //      %x0D )              ; Carriage return
        static constexpr containers::static_array<byte_t, 4u> s_white_space = {0x20, 0x09, 0x0A, 0x0D};
        return is_any(_byte, s_white_space.as_cspan());
    }

    bool is_unescaped_char(const byte_t _byte)
    {
        //  unescaped = %x20-21 / %x23-5B / %x5D-10FFFFk
        //  escape = %x5C              ; '\'
        //  quotation-mark = %x22      ; "
        static constexpr containers::static_array<byte_t, 4u> s_force_escape = {s_quotation_mark, s_escape};
        static constexpr byte_t s_lower_bound = 0x20;
        return _byte >= s_lower_bound && !is_any(_byte, s_force_escape.as_cspan());
    }

    bool is_word(const containers::span<const byte_t> _binary_data, size_t& _pos, const containers::span<const byte_t> _word)
    {
        if(_pos + _word.size() >= _binary_data.size())
            return false;

        return is_same(containers::span<const byte_t>(&_binary_data[_pos], _word.size()), _word);
    }


    uint8_t digit_to_uint(const byte_t _byte)
    {
        return static_cast<unsigned int>(_byte - s_digit_0);
    }

    bool is_digit(const byte_t _byte)
    {
        return _byte >= s_digit_0 && _byte <= s_digit_9;
    }

    uint8_t hex_digit_to_uint(const byte_t _byte)
    {
        static constexpr uint8_t s_ten = 10u;
        if (_byte >= s_char_A && _byte <= s_char_F)
            return s_ten + static_cast<unsigned int>(_byte - s_char_A);

        if (_byte >= s_char_a && _byte <= s_char_f)
            return s_ten + static_cast<unsigned int>(_byte - s_char_a);

        return static_cast<unsigned int>(_byte - s_digit_0);
    }

    size_t digits_to_uint(const containers::span<const byte_t> _binary_data, size_t& _pos)
    {
        size_t result = 0u;
        static constexpr size_t s_base = 10u;
        while (is_digit(_binary_data[_pos]))
        {
            const uint8_t digit_value = digit_to_uint(_binary_data[_pos]);

            result *= s_base;
            result += digit_value;

            INC_POS_SAFE(_pos, 1u, _binary_data)
        }
        return result;
    }

    void skip_whitespaces(const containers::span<const byte_t> _binary_data, size_t& _pos)
    {
        while (is_whitespace(_binary_data[_pos]) && (_pos + 1 < _binary_data.size()))
        {
            _pos++;
        }
    }

    // try_parse functions

    bool try_parse_value(const containers::span<const byte_t> _binary_data, size_t& _pos, json_value& _value);

    bool try_parse_string(const containers::span<const byte_t> _binary_data, size_t& _pos, json_string& _string)
    {
        //  string = quotation-mark *char quotation-mark
        //
        //  char = unescaped /
        //  escape (
        //      %x22 /          ; "    quotation mark  U+0022
        //      %x5C /          ; \    reverse solidus U+005C
        //      %x2F /          ; /    solidus         U+002F
        //      %x62 /          ; b    backspace       U+0008
        //      %x66 /          ; f    form feed       U+000C
        //      %x6E /          ; n    line feed       U+000A
        //      %x72 /          ; r    carriage return U+000D
        //      %x74 /          ; t    tab             U+0009
        //      %x75 4HEXDIG )  ; uXXXX                U+XXXX
        //
        //  escape = %x5C              ; '\'
        //  quotation-mark = %x22      ; "
        //  unescaped = %x20-21 / %x23-5B / %x5D-10FFFFk

        VEER_ASSERT(
            _binary_data[_pos] == s_quotation_mark,
            "Failed to parse json string. First char should be a " << (char)s_quotation_mark << " but found " << (char)_binary_data[_pos] << " instead"
        );

        // eat the quotation mark
        INC_POS_SAFE(_pos, 1u, _binary_data)

        while (_pos <= _binary_data.size()) // basically a safer while(true)
        {
            if (is_unescaped_char(_binary_data[_pos]))
            {
                _string.append(static_cast<char>(_binary_data[_pos]));
            }
            else if (_binary_data[_pos] == s_quotation_mark)
            {
                break; // Yay, we parsed the string
            }
            else if (_binary_data[_pos] == s_escape)
            {
                INC_POS_SAFE(_pos, 1u, _binary_data)

                static constexpr byte_t s_u = 0x75;

                if (_binary_data[_pos] == s_u)
                {
                    //      %x75 4HEXDIG )  ; uXXXX                U+XXXX
                    INC_POS_SAFE(_pos, 4u, _binary_data)

                    // one hex digit -> 0-16 (4 bits)   2 hex digits -> a byte
                    const byte_t first_char = (hex_digit_to_uint(_binary_data[_pos - 3]) << 4u) + hex_digit_to_uint(_binary_data[_pos - 2]);
                    _string.append(static_cast<char>(first_char));
                    const byte_t second_char = (hex_digit_to_uint(_binary_data[_pos - 1]) << 4u) + hex_digit_to_uint(_binary_data[_pos]);
                    _string.append(static_cast<char>(second_char));
                }
                else
                {
                    //      %x62 /          ; b    backspace       U+0008
                    //      %x66 /          ; f    form feed       U+000C
                    //      %x6E /          ; n    line feed       U+000A
                    //      %x72 /          ; r    carriage return U+000D
                    //      %x74 /          ; t    tab             U+0009
                    //      %x22 /          ; "    quotation mark  U+0022
                    //      %x5C /          ; \    reverse solidus U+005C
                    //      %x2F /          ; /    solidus         U+002F
                    static constexpr containers::static_array<byte_t, 8u> s_to_convert_from = {0x62, 0x66, 0x6E, 0x72, 0x74, 0x22, 0x5C, 0x2F};
                    static constexpr containers::static_array<byte_t, 8u> s_to_convert_to = {0x08, 0x0C, 0x0A, 0x0D, 0x09, 0x22, 0x5C, 0x2F};
                    bool found = false;
                    for (size_t i = 0u; i < s_to_convert_from.size(); ++i)
                    {
                        if (_binary_data[_pos] == s_to_convert_from[i])
                        {
                            _string.append(static_cast<char>(s_to_convert_to[i]));
                            found = true;
                            break;
                        }
                    }

                    if (!found)
                    {
                        JSON_PARSER_LOG_ERROR(_binary_data, _pos, "Failed to parse string, unsupported escape sequence " << (char)_binary_data[_pos]);
                        return false;
                    }
                }
            }
            else
            {
                JSON_PARSER_LOG_ERROR(_binary_data, _pos, "Unexpected unescaped char " << (char)_binary_data[_pos]);
            }

            INC_POS_SAFE(_pos, 1u, _binary_data)
        }

        if (_binary_data[_pos] != s_quotation_mark)
        {
            JSON_PARSER_LOG_ERROR(_binary_data, _pos, "Unexpected error while parsing string (most likely a missing \" at the end of a string)");
            return false;
        }

        // eat quotation mark
        INC_POS_SAFE(_pos, 1u, _binary_data)

        return true;
    }

    bool try_parse_number(const containers::span<const byte_t> _binary_data, size_t& _pos, double& _number)
    {
        //  number = [ minus ] int [ frac ] [ exp ]

        static constexpr byte_t s_minus = 0x2D;
        //  minus = %x2D               ; -
        double sign_value = 1.0;
        if (_binary_data[_pos] == s_minus)
        {
            INC_POS_SAFE(_pos, 1u, _binary_data)
            sign_value = -1.0;
        }

        //  int = zero / ( digit1-9 *DIGIT )
        //  zero = %x30                ; 0
        //  digit1-9 = %x31-39         ; 1-9
        const size_t int_value = digits_to_uint(_binary_data, _pos);

        //  frac = decimal-point 1*DIGIT
        //  decimal-point = %x2E       ; .
        static constexpr byte_t s_decimal_point = 0x2E;
        static constexpr double s_base_10_double = 10.0;
        double frac_value = 0.0;
        if (_binary_data[_pos] == s_decimal_point)
        {
            INC_POS_SAFE(_pos, 1u, _binary_data)

            double decimal = 1.0;
            while (is_digit(_binary_data[_pos]))
            {
                const uint8_t digit_value = digit_to_uint(_binary_data[_pos]);

                decimal /= s_base_10_double;
                frac_value += static_cast<double>(digit_value) * decimal;

                INC_POS_SAFE(_pos, 1u, _binary_data)
            }
        }

        //  e = %x65 / %x45            ; e E
        static constexpr containers::static_array<byte_t, 2u> s_e = {0x45, 0x65};
        //  exp = e [ minus / plus ] 1*DIGIT
        //  plus = %x2B                ; +
        int exp_value = 0;
        if (is_any(_binary_data[_pos], s_e.as_cspan()))
        {
            INC_POS_SAFE(_pos, 1u, _binary_data)

            static constexpr byte_t s_plus = 0x2B;

            int exp_sign = 1;
            if (_binary_data[_pos] == s_minus)
            {
                INC_POS_SAFE(_pos, 1u, _binary_data)
                exp_sign = -1;
            }

            if (_binary_data[_pos] == s_plus)
            {
                INC_POS_SAFE(_pos, 1u, _binary_data)
            }

            const size_t exp = digits_to_uint(_binary_data, _pos);

            exp_value = exp_sign * static_cast<int>(exp);
        }

        _number = sign_value * (static_cast<double>(int_value) + frac_value) * std::pow(s_base_10_double, exp_value);
        return true;
    }

    bool try_parse_object(const containers::span<const byte_t> _binary_data, size_t& _pos, json_object& _object)
    {
        skip_whitespaces(_binary_data, _pos);

        //  object = begin-object [ member *( value-separator member ) ] end-object
        //  begin-object    = ws %x7B ws  ; { left curly bracket
        //  end-object      = ws %x7D ws  ; } right curly bracket
        //  member = string name-separator value
        //  value-separator = ws %x2C ws  ; , comma

        if (_binary_data[_pos] != s_left_curly_bracket)
        {
            JSON_PARSER_LOG_ERROR(_binary_data, _pos, "Object should start with \"{\"");
            return false;
        }

        // eat the '{'
        INC_POS_SAFE(_pos, 1u, _binary_data)

        while (_binary_data[_pos] != s_right_curly_bracket)
        {
            skip_whitespaces(_binary_data, _pos);

            json_string member_name;
            if (!try_parse_string(_binary_data, _pos, member_name))
            {
                JSON_PARSER_LOG_ERROR(_binary_data, _pos, "Failed to parse object member name");
                return false;
            }

            skip_whitespaces(_binary_data, _pos);

            if (_binary_data[_pos] != s_colon)
            {
                JSON_PARSER_LOG_ERROR(_binary_data, _pos, "Object member name and value should be separated with \":\"");
                return false;
            }

            // eat the ':'
            INC_POS_SAFE(_pos, 1u, _binary_data)

            skip_whitespaces(_binary_data, _pos);

            json_value member_value;
            if (!try_parse_value(_binary_data, _pos, member_value))
            {
                JSON_PARSER_LOG_ERROR(_binary_data, _pos, "Failed to parse object member value");
                return false;
            }

            _object.insert({std::move(member_name), std::move(member_value)});

            skip_whitespaces(_binary_data, _pos);

            // check from comma
            if (_binary_data[_pos] == s_comma)
            {
                INC_POS_SAFE(_pos, 1u, _binary_data)
            }
            else if (_binary_data[_pos] != s_right_curly_bracket)
            {
                JSON_PARSER_LOG_ERROR(_binary_data, _pos, "Missing comma between object values");
                return false;
            }

            skip_whitespaces(_binary_data, _pos);
        }

        // eat the '}'
        INC_POS_SAFE(_pos, 1u, _binary_data)

        skip_whitespaces(_binary_data, _pos);

        return true;
    }

    bool try_parse_array(const containers::span<const byte_t> _binary_data, size_t& _pos, json_array& _array)
    {
        skip_whitespaces(_binary_data, _pos);

        //  array = begin-array [ value *( value-separator value ) ] end-array
        //  begin-array     = ws %x5B ws  ; [ left square bracket
        //  end-array       = ws %x5D ws  ; ] right square bracket

        if (_binary_data[_pos] != s_left_square_bracket)
        {
            JSON_PARSER_LOG_ERROR(_binary_data, _pos, "Array should start with \"[\"");
            return false;
        }

        // eat the '['
        INC_POS_SAFE(_pos, 1u, _binary_data)

        while (_binary_data[_pos] != s_right_square_bracket)
        {
            skip_whitespaces(_binary_data, _pos);

            json_value new_value;
            if (!try_parse_value(_binary_data, _pos, new_value))
            {
                JSON_PARSER_LOG_ERROR(_binary_data, _pos, "Failed to parse array value")
                return false;
            }
            _array.push_back(std::move(new_value));

            skip_whitespaces(_binary_data, _pos);

            // check from comma
            if (_binary_data[_pos] == s_comma)
            {
                INC_POS_SAFE(_pos, 1u, _binary_data)
            }
            else if (_binary_data[_pos] != s_right_square_bracket)
            {
                JSON_PARSER_LOG_ERROR(_binary_data, _pos, "Missing comma between array values");
                return false;
            }
        }

        // eat the ']'
        INC_POS_SAFE(_pos, 1u, _binary_data)

        skip_whitespaces(_binary_data, _pos);

        return true;
    }

    bool try_parse_value(const containers::span<const byte_t> _binary_data, size_t& _pos, json_value& _value)
    {
        skip_whitespaces(_binary_data, _pos);

        // value = false / null / true / object / array / number / string

        //  object = begin-object [ member *( value-separator member ) ] end-object
        if (_binary_data[_pos] == s_left_curly_bracket)
        {
            json_object object;
            if (try_parse_object(_binary_data, _pos, object))
            {
                _value = json_value(std::move(object));
                return true;
            }
        }

        //  array = begin-array [ value *( value-separator value ) ] end-array
        if (_binary_data[_pos] == s_left_square_bracket)
        {
            json_array array;
            if (try_parse_array(_binary_data, _pos, array))
            {
                _value = json_value(std::move(array));
                return true;
            }
        }

        //  string = quotation-mark *char quotation-mark
        if (_binary_data[_pos] == s_quotation_mark)
        {
            json_string string;
            if (try_parse_string(_binary_data, _pos, string))
            {
                _value = json_value(std::move(string));
                return true;
            }
        }

        //  false = %x66.61.6c.73.65   ; false
        //  true  = %x74.72.75.65      ; true
        //  null  = %x6e.75.6c.6c      ; null
        static constexpr containers::static_array<byte_t, 5u> s_false = {0x66, 0x61, 0x6C, 0x73, 0x65};
        static constexpr containers::static_array<byte_t, 4u> s_true = {0x74, 0x72, 0x75, 0x65};
        static constexpr containers::static_array<byte_t, 4u> s_null = {0x6E, 0x75, 0x6C, 0x6C};
        
        if(is_word(_binary_data, _pos, s_false.as_cspan()))
        {
            INC_POS_SAFE(_pos, s_false.size(), _binary_data)
            _value = json_value(false);
            return true;
        }

        if(is_word(_binary_data, _pos, s_true.as_cspan()))
        {
            INC_POS_SAFE(_pos, s_true.size(), _binary_data)
            _value = json_value(true);
            return true;
        }

        if(is_word(_binary_data, _pos, s_null.as_cspan()))
        {
            INC_POS_SAFE(_pos, s_null.size(), _binary_data)
            _value = json_value();
            return true;
        }

        //  number = [ minus ] int [ frac ] [ exp ]
        {
            double number = 0.0;
            if (try_parse_number(_binary_data, _pos, number))
            {
                _value = json_value(number);
                return true;
            }
        }

        JSON_PARSER_LOG_ERROR(_binary_data, _pos, "Failed to parse JSON value");

        return false;
    }

    json_value json_parser(const containers::span<const byte_t> _binary_data)
    {
        //  JSON Grammar extracted from : https://www.rfc-editor.org/info/rfc8259/
        //
        //  JSON-text       = ws value ws
        //
        //  begin-array     = ws %x5B ws  ; [ left square bracket
        //  begin-object    = ws %x7B ws  ; { left curly bracket
        //  end-array       = ws %x5D ws  ; ] right square bracket
        //  end-object      = ws %x7D ws  ; } right curly bracket
        //  name-separator  = ws %x3A ws  ; : colon
        //  value-separator = ws %x2C ws  ; , comma
        //
        //  ws = *(
        //      %x20 /              ; Space
        //      %x09 /              ; Horizontal tab
        //      %x0A /              ; Line feed or New line
        //      %x0D )              ; Carriage return
        //
        //  value = false / null / true / object / array / number / string
        //  false = %x66.61.6c.73.65   ; false
        //  null  = %x6e.75.6c.6c      ; null
        //  true  = %x74.72.75.65      ; true
        //  object = begin-object [ member *( value-separator member ) ] end-object
        //  member = string name-separator value
        //  array = begin-array [ value *( value-separator value ) ] end-array
        //
        //  number = [ minus ] int [ frac ] [ exp ]
        //  decimal-point = %x2E       ; .
        //  digit1-9 = %x31-39         ; 1-9
        //  e = %x65 / %x45            ; e E
        //  exp = e [ minus / plus ] 1*DIGIT
        //  frac = decimal-point 1*DIGIT
        //  int = zero / ( digit1-9 *DIGIT )
        //  minus = %x2D               ; -
        //  plus = %x2B                ; +
        //  zero = %x30                ; 0
        //
        //  string = quotation-mark *char quotation-mark
        //
        //  char = unescaped /
        //  escape (
        //      %x22 /          ; "    quotation mark  U+0022
        //      %x5C /          ; \    reverse solidus U+005C
        //      %x2F /          ; /    solidus         U+002F
        //      %x62 /          ; b    backspace       U+0008
        //      %x66 /          ; f    form feed       U+000C
        //      %x6E /          ; n    line feed       U+000A
        //      %x72 /          ; r    carriage return U+000D
        //      %x74 /          ; t    tab             U+0009
        //      %x75 4HEXDIG )  ; uXXXX                U+XXXX
        //
        //  escape = %x5C              ; '\'
        //  quotation-mark = %x22      ; "
        //  unescaped = %x20-21 / %x23-5B / %x5D-10FFFFk

        //  JSON-text       = ws value ws
        size_t pos = 0u;

        json_value root_value;
        if (!try_parse_value(_binary_data, pos, root_value))
        {
            JSON_PARSER_LOG_ERROR(_binary_data, pos, "Failed to parse json");
            return json_value();
        }

        return root_value;
    }

#undef INC_POS_SAFE
#undef INC_POS_SAFE_RETURN
#undef JSON_PARSER_LOG_ERROR
} // namespace veer::utility