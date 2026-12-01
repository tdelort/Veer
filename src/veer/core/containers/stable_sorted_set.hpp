#pragma once

#include "stable_sorted_set.h"

namespace veer::containers
{
    template <typename T, typename C, SystemAllocator ALLOCATOR>
    stable_sorted_set<T, C, ALLOCATOR>::stable_sorted_set()
    {
    }

    template <typename T, typename C, SystemAllocator ALLOCATOR>
    stable_sorted_set<T, C, ALLOCATOR>::~stable_sorted_set()
    {
        clear();
    }

    template <typename T, typename C, SystemAllocator ALLOCATOR>
    stable_sorted_set<T, C, ALLOCATOR>::stable_sorted_set(const stable_sorted_set<T, C, ALLOCATOR>& _other)
    {
        *this = _other;
    }

    template <typename T, typename C, SystemAllocator ALLOCATOR>
    stable_sorted_set<T, C, ALLOCATOR>::stable_sorted_set& stable_sorted_set<T, C, ALLOCATOR>::operator=(const stable_sorted_set<T, C, ALLOCATOR>& _other)
    {
        clear();

        // TODO : copy all (requires bulk operations)
        VEER_ASSERT(false, "Not implemented")

        return *this;
    }

    template <typename T, typename C, SystemAllocator ALLOCATOR>
    stable_sorted_set<T, C, ALLOCATOR>::stable_sorted_set(stable_sorted_set<T, C, ALLOCATOR>&& _other)
    {
        *this = std::move(_other);
    }

    template <typename T, typename C, SystemAllocator ALLOCATOR>
    stable_sorted_set<T, C, ALLOCATOR>::stable_sorted_set& stable_sorted_set<T, C, ALLOCATOR>::operator=(stable_sorted_set<T, C, ALLOCATOR>&& _other)
    {
        clear();

        //     _              MINE!
        //    |O< MINE!             MINE!
        //  -_]|        MINE!
        //  \V_/

        m_root = _other.m_root;
        _other.m_root = nullptr;

        return *this;
    }

    template <typename T, typename C, SystemAllocator ALLOCATOR>
    std::pair<typename stable_sorted_set<T, C, ALLOCATOR>::iterator, bool> stable_sorted_set<T, C, ALLOCATOR>::insert(T&& _val)
    {
        // find
        node* parent = nullptr;
        node*& current = get_internal(_val, parent);

        // insert
        if (current != nullptr)
            return std::make_pair(iterator(current), false);

        node* inserted = m_allocator.allocate(sizeof(node));
        new(inserted) node(std::move(_val), parent);

        current = inserted;

        // rebalance
        while(current != nullptr)
        {
            current->recompute_height_from_direct_children();

            const int8_t balance = current->get_balance();
            if (balance < -1 || balance > 1)
            {
                // rebalance
                const direction current_balance_direction = node::s_get_balance_direction(balance);
                node*& higher_child = current->get_children(current_balance_direction);
                const int8_t higher_child_balance = higher_child->get_balance();
                const direction higher_child_balance_direction = node::s_get_balance_direction(higher_child_balance);

                node*& current_ref_in_parent = s_get_node_ref_in_parent(current);

                if (current_balance_direction == higher_child_balance_direction)
                {
                    s_simple_rotation(current_ref_in_parent, current_balance_direction);
                }
                else 
                {
                    s_double_rotation(current_ref_in_parent, current_balance_direction);
                }

                break;
            }
            current = current->m_parent;
        }

        return std::make_pair(iterator(inserted), true);
    }

    template <typename T, typename C, SystemAllocator ALLOCATOR>
    stable_sorted_set<T, C, ALLOCATOR>::iterator stable_sorted_set<T, C, ALLOCATOR>::get(const T& _val)
    {
        node* dummy = nullptr;
        return iterator(get_internal(_val, dummy));
    }

    template <typename T, typename C, SystemAllocator ALLOCATOR>
    void stable_sorted_set<T, C, ALLOCATOR>::clear()
    {
    }

    template <typename T, typename C, SystemAllocator ALLOCATOR>
    stable_sorted_set<T, C, ALLOCATOR>::node*& stable_sorted_set<T, C, ALLOCATOR>::get_internal(const T& _val, node*& _parent)
    {
        static constexpr C comp = C();

        _parent = nullptr;
        node*& current = m_root;

        while (current != nullptr)
        {
            if (comp(_val, current))
            {
                _parent = current;
                current = current->get_children(node::direction::left);
            }
            else if (comp(current, _val))
            {
                _parent = current;
                current = current->get_children(node::direction::right);
            }
            else
            {
                break;
            }
        }

        return current;
    }

    template <typename T, typename C, SystemAllocator ALLOCATOR>
    stable_sorted_set<T, C, ALLOCATOR>::node*& stable_sorted_set<T, C, ALLOCATOR>::get_node_ref_in_parent(node* _node)
    {
        if (_node->m_parent == nullptr)
            return m_root;

        node*& right = _node->m_parent->get_children(direction::right);
        node*& left = _node->m_parent->get_children(direction::left);
        return _node == right ? right : left;
    }

    template <typename T, typename C, SystemAllocator ALLOCATOR>
    stable_sorted_set<T, C, ALLOCATOR>::node* stable_sorted_set<T, C, ALLOCATOR>::s_get_next_node(node* _node)
    {
        s_get_following_node_in_direction(_node, node::direction::right);
    }

    template <typename T, typename C, SystemAllocator ALLOCATOR>
    stable_sorted_set<T, C, ALLOCATOR>::node* stable_sorted_set<T, C, ALLOCATOR>::s_get_prev_node(node* _node)
    {
        s_get_following_node_in_direction(_node, node::direction::left);
    }

    // Basically the wikipedia diagrams
    //         right right          |          right left           |
    //     |        >       |       |    |          >       |       |
    //     X        >       Z       |    X          >       Y       |
    //    / \       >      / \      |   / \         >      / \      |
    //   /   \      >     /   \     |  /   \        >     /   \     |
    //  t1    Z     >    X    t4    | t1    Z       >    X     Z    |
    //       / \    >   / \         |      / \      >   / \   / \   |
    //     t23 t4   >  t1 t23       |     Y  t4     >  t1 t2 t3 t4  |
    //              >               |    / \        >               |
    //              >               |   t2 t3       >               |

    template <typename T, typename C, SystemAllocator ALLOCATOR>
    void stable_sorted_set<T, C, ALLOCATOR>::s_simple_rotation(node*& _node_ref_in_parent, direction _direction)
    {
        const direction other_direction = s_get_other_direction(_direction);
        const node* x = _node_ref_in_parent;
        const node* z = x->get_children(_direction);

        x->get_children(_direction) = z->get_children(other_direction);
        z->get_children(other_direction) = x;
        _node_ref_in_parent = z;
    }

    template <typename T, typename C, SystemAllocator ALLOCATOR>
    void stable_sorted_set<T, C, ALLOCATOR>::s_double_rotation(node*& _node_ref_in_parent, direction _direction)
    {
        const direction other_direction = s_get_other_direction(_direction);

        const node* x = _node_ref_in_parent;
        const node* z = x->get_children(_direction);
        const node* y = z->get_children(other_direction);

        x->get_children(_direction) = y->get_children(other_direction);
        z->get_children(other_direction) = y->get_children(_direction);

        y->get_children(_direction) = z;
        y->get_children(other_direction) = x;

        _node_ref_in_parent = y;
    }

    template <typename T, typename C, SystemAllocator ALLOCATOR>
    stable_sorted_set<T, C, ALLOCATOR>::node* stable_sorted_set<T, C, ALLOCATOR>::s_get_following_node_in_direction(node* _node, node::direction _direction)
    {
        const node::direction other_direction = _direction == node::direction::left ? node::direction::right : node::direction::left;

        node* child_in_direction = _node->get_children(_direction);
        if (child_in_direction != nullptr)
        {
            node* prev = _node;
            node* current = child_in_direction;

            while (current != nullptr)
                current = current->get_children(other_direction);

            return current;
        }

        node* prev = _node;
        node* current = _node->m_parent;

        while (current != nullptr && (current->get_children(_direction) == prev))
            current = current->m_parent;

        return current;
    }

} // namespace veer::containers