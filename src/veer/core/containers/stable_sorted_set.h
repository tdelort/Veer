#pragma once

#include <veer/core/concepts.h>
#include <veer/core/core.h>
#include <veer/core/math/math.h>
#include <veer/core/veer_system_allocator.h>

namespace veer::containers
{
    template <typename TREE_TYPE>
    class tree_iterator_base
    {
    public:
        tree_iterator_base(TREE_TYPE::node_type* _node)
            : m_node(_node)
        {
        }

        tree_iterator_base& operator--()
        {
            m_node = TREE_TYPE::s_get_prev_node(m_node);
            return *this;
        }

        tree_iterator_base& operator++()
        {
            m_node = TREE_TYPE::s_get_next_node(m_node);
            return *this;
        }

        const tree_iterator_base& operator--(int)
        {
            auto tmp = *this;
            --*this;
            return tmp;
        }

        const tree_iterator_base& operator++(int)
        {
            auto tmp = *this;
            --*this;
            return tmp;
        }

        bool operator==(const tree_iterator_base<TREE_TYPE>& _other) const
        {
            return (get_node() == _other.get_node());
        }

        bool operator!=(const tree_iterator_base<TREE_TYPE>& _other) const
        {
            return !(this == _other);
        }

    protected:
        TREE_TYPE::node_type* get_node() const
        {
            return m_node;
        };

    private:
        TREE_TYPE::node_type* m_node{nullptr};
    };

    template <typename TREE_TYPE>
    class tree_iterator : public tree_iterator_base<TREE_TYPE>
    {
    public:
        TREE_TYPE::value_type& operator*() const
        {
            return get_node()->m_data;
        }
    };

    template <typename TREE_TYPE>
    class tree_const_iterator : public tree_iterator_base<TREE_TYPE>
    {
    public:
        const TREE_TYPE::value_type& operator*() const
        {
            return get_node()->m_data;
        }
    };

    template <typename T, typename C = veer::less<T>, SystemAllocator ALLOCATOR = veer::veer_system_allocator>
    class stable_sorted_set
    {
        enum class direction : uint8_t
        {
            left = 0u,
            right = 1u
        };

        static direction s_get_other_direction(direction _direction)
        {
            return static_cast<direction>(1u - static_cast<uint8_t>(_direction));
        }

        struct node
        {
            node(T&& _data, node* _parent)
                : m_data(std::move(_data))
                , m_parent(_parent)
            {
            }

            node*& get_children(direction _direction)
            {
                return m_children[static_cast<size_t>(_direction)];
            }

            uint8_t get_children_height(direction _direction)
            {
                return get_children(_direction) != nullptr ? get_children(_direction) : 0u;
            }

            void recompute_height_from_direct_children()
            {
                m_height = 1u + math::max(get_children_height(direction::left), get_children_height(direction::right));
            }

            int8_t get_balance()
            {
                return static_cast<int8_t>(get_children_height(direction::right)) - static_cast<int8_t>(get_children_height(direction::left));
            }

            T m_data;

            node* m_parent{nullptr};
            node* m_children[2] = {nullptr, nullptr};
            // ISTG the person who came up with the "left/right" words did not think of programmers or else
            // they would match in length. At least in french "gauche/droite" both have 6 chars.

            uint8_t m_height{1u}; // ye, maximum height of 256 for a partially balanced tree should be enough
        };

    public:
        using node_type = node;

        using value_type = T;
        using pointer = T*;
        using const_pointer = const T*;
        using reference = T&;
        using const_reference = const T&;
        using iterator = tree_iterator<stable_sorted_set<T, C, ALLOCATOR>>;
        using const_iterator = tree_const_iterator<stable_sorted_set<T, C, ALLOCATOR>>;

    public:
        stable_sorted_set();
        ~stable_sorted_set();

        stable_sorted_set(const stable_sorted_set<T, C, ALLOCATOR>& _other);
        stable_sorted_set& operator=(const stable_sorted_set<T, C, ALLOCATOR>& _other);
        stable_sorted_set(stable_sorted_set<T, C, ALLOCATOR>&& _other);
        stable_sorted_set& operator=(stable_sorted_set<T, C, ALLOCATOR>&& _other);

    public:
        // That's all you get / need

        std::pair<iterator, bool> insert(T&& _val);

        iterator get(const T& _val);

        void clear();

    private:
        node*& get_internal(const T& _val, node*& _parent);
        node*& get_node_ref_in_parent(node* _node);

        static node* s_get_next_node(node* _node);
        static node* s_get_prev_node(node* _node);

        static void s_simple_rotation(node*& _node_ref_in_parent, direction _direction);
        static void s_double_rotation(node*& _node_ref_in_parent, direction _direction);
        static node* s_get_following_node_in_direction(node* _node, node::direction _direction);
    private:
        node* m_root{nullptr};
        ALLOCATOR m_allocator;
    };
} // namespace veer::containers

#include "stable_sorted_set.hpp"