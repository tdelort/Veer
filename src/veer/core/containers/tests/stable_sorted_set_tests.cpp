#include "stable_sorted_set_tests.h"

#include <veer/tests/test.h>

#include <veer/core/containers/stable_sorted_set.h>
#include <veer/core/containers/stable_sorted_map.h>

#include <random>

namespace veer::tests
{
    result stable_sorted_set_all()
    {
        containers::stable_sorted_set<int> int_set;

        for(size_t i = 0u; i < 16u; ++i)
        {
            int_set.insert(i);
            VEER_TEST_ASSERT(int_set.validate());
        }

        // int_set.print_as_dot();

        VEER_TEST_ASSERT(int_set.size() == 16u);

        auto it_inserted_pair = int_set.insert(8u);
        VEER_TEST_ASSERT(int_set.validate());
        VEER_TEST_ASSERT(int_set.size() == 16u);
        VEER_TEST_ASSERT(it_inserted_pair.m_inserted == false);

        int_set.clear();
        VEER_TEST_ASSERT(int_set.validate());

        // int_set.print_as_dot();

        {
            std::mt19937 rng;
            std::uniform_int_distribution<int> u_distribution(-128, 128);

            for(size_t i = 0u; i < 512u; ++i)
            {
                int value = u_distribution(rng);
                if (value >= 0)
                    int_set.insert(value);
                else
                    int_set.erase(int_set.get(-value));

                VEER_TEST_ASSERT(int_set.validate());
            }

            // test uniqueness and order in one shot
            int prev_value = std::numeric_limits<int>::min();
            for(auto& value : int_set)
            {
                VEER_TEST_ASSERT(prev_value < value);
                prev_value = value;
            }

            // int_set.print_as_dot();
        }

        {
            containers::stable_sorted_map<char, containers::string> test_map;

            test_map.insert({'c', "cee"});
            test_map.insert({'n', "ehn"});
            test_map.insert({'p', "pee"});
            test_map.insert({'k', "kay"});
            test_map.insert({'l', "el"});
            test_map.insert({'o', "oh"});
            
            auto [it_b, inserted_b] = test_map.insert({'b', "bee"});
            VEER_TEST_ASSERT(inserted_b);
            VEER_TEST_ASSERT(it_b->m_key == 'b' && it_b->m_value.compare("bee") == 0u);

            auto [_, inserted] = test_map.insert({'o', "eau"});
            VEER_TEST_ASSERT(!inserted);
            VEER_TEST_ASSERT(test_map.size() == 7u);
            VEER_TEST_ASSERT(test_map.validate());

        }

        return result::succeeded;
    }
}; // namespace veer::tests