#include "resizable_array_tests.h"

#include <veer/tests/test.h>

#include <veer/core/containers/resizable_array.h>

namespace veer::tests
{
    template<typename T>
    void print_resizable_array(containers::resizable_array<T> _resizable_array)
    {
        VEER_LOG("resizable_array(size " << _resizable_array.size() << ")");
        for(size_t i = 0; i < _resizable_array.size(); ++i)
        {
            VEER_LOG("\t [" << i << "] = " << _resizable_array[i]);
        }
    }

    result resizable_array_all()
    {

        {
            containers::resizable_array<float> float_data{
                {1.f, 2.f, 3.f, 4.f, 5.f}
            };
            VEER_TEST_ASSERT(float_data.size() == 5u);
            VEER_TEST_ASSERT(float_data[0] == 1.f);
            VEER_TEST_ASSERT(float_data[4] == 5.f);

            float_data.push_back(6.f);
            VEER_TEST_ASSERT(float_data.size() == 6u);

            float_data.pop_back();
            float_data.pop_back();
            VEER_TEST_ASSERT(float_data.size() == 4u);
            VEER_TEST_ASSERT(float_data.back() == 4.f);

            float_data.emplace_back(-5.f);
            VEER_TEST_ASSERT(float_data.size() == 5u);
            VEER_TEST_ASSERT(float_data.back() == -5.f);

            float more_data[]{-6.f, -7.f, -8.f, -9.f};
            float_data.add(more_data, more_data + VEER_STATIC_ARRAY_SIZE(more_data));
            VEER_TEST_ASSERT(float_data.size() == 9u);
            VEER_TEST_ASSERT(float_data.back() == -9.f);

            // removes 3.f
            float_data.erase(&float_data[2u]);
            VEER_TEST_ASSERT(float_data[2u] == 4.f);
            VEER_TEST_ASSERT(float_data.size() == 8u);
            VEER_TEST_ASSERT(float_data.back() == -9.f);
            
            float_data.insert(&float_data[2u], 3.f);
            VEER_TEST_ASSERT(float_data[2u] == 3.f);
            VEER_TEST_ASSERT(float_data[3u] == 4.f);
            VEER_TEST_ASSERT(float_data.size() == 9u);
            VEER_TEST_ASSERT(float_data.back() == -9.f);

            float_data.clear();
            VEER_TEST_ASSERT(float_data.size() == 0u);

            float_data.push_back(1.f);
            float_data.push_back(5.f);

            float middle_data[] = {2.f, 3.f, 4.f};
            float_data.insert(&float_data[1u], middle_data, middle_data + VEER_STATIC_ARRAY_SIZE(middle_data));
            VEER_TEST_ASSERT(float_data.size() == 5u);
            VEER_TEST_ASSERT(float_data[0u] == 1.f);
            VEER_TEST_ASSERT(float_data[1u] == 2.f);
            VEER_TEST_ASSERT(float_data[2u] == 3.f);
            VEER_TEST_ASSERT(float_data[3u] == 4.f);
            VEER_TEST_ASSERT(float_data[4u] == 5.f);

            // algos

            auto* it = containers::find(float_data.begin(), float_data.end(), 3.f);
            VEER_TEST_ASSERT(it != float_data.end());

            auto* it_lo = containers::find(float_data.begin(), it, 3.f);
            VEER_TEST_ASSERT(it_lo == it);

            auto* it_hi = containers::find(it + 1, float_data.end(), 3.f);
            VEER_TEST_ASSERT(it_hi == float_data.end());

            std::function<bool(const float&)> predicate = [](const float& _val) { return _val > 1.f; };
            it = containers::find_if(float_data.begin(), float_data.end(), predicate);
            VEER_TEST_ASSERT(it != nullptr);
            VEER_TEST_ASSERT(it == &float_data[1u]);
            VEER_TEST_ASSERT(*it == 2.f);
        }

        {
            struct A
            {
                A()
                {
                }

                int m_a{};
                uint64_t m_b{};
                float m_c{};
            };
            
            containers::resizable_array<A> a_data;
            a_data.reserve(32u);
            VEER_TEST_ASSERT(a_data.capacity() >= 32u);

            a_data.resize(16u);
            VEER_TEST_ASSERT(a_data.size() == 16u);

            a_data.destroy();
            VEER_TEST_ASSERT(a_data.size() == 0u);
            VEER_TEST_ASSERT(a_data.size() == 0u);
        }

        return result::succeeded;
    }
}; // namespace veer::tests