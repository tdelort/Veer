#pragma once

#include "stable_sorted_set.h"

#if defined(_DEBUG)
#include <veer/core/containers/resizable_array.h>
#include <veer/core/containers/string.h>
#endif // defined(_DEBUG)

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

        // TODO : add bulk operations
        for (const auto& value : _other)
        {
            insert(value);
        }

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
    stable_sorted_set<T, C, ALLOCATOR>::inserted_iterator stable_sorted_set<T, C, ALLOCATOR>::insert(const T& _val)
    {
        T copy = _val;
        return insert(std::move(copy));
    }

    template <typename T, typename C, SystemAllocator ALLOCATOR>
    stable_sorted_set<T, C, ALLOCATOR>::inserted_iterator stable_sorted_set<T, C, ALLOCATOR>::insert(T&& _val)
    {
        // find
        node_in_parent node_in_parent;
        const bool found = try_get(_val, node_in_parent);

        node* inserted_or_found_node = node_in_parent.get(m_root);

        // if not found, insert rebalance etc
        if (!found)
        {
            node* inserted = static_cast<node*>(m_allocator.allocate(sizeof(node)));
            new (inserted) node(std::move(_val), node_in_parent.m_parent);

            // set new node where it belongs
            if (node_in_parent.m_parent == nullptr)
            {
                m_root = inserted;
            }
            else
            {
                node_in_parent.m_parent->set_children(inserted, node_in_parent.m_direction);
            }

            m_size++;

            rebalance(inserted);

            inserted_or_found_node = inserted;
        }

        return inserted_iterator{.m_iterator = iterator(inserted_or_found_node), .m_inserted = !found};
    }

    template <typename T, typename C, SystemAllocator ALLOCATOR>
    stable_sorted_set<T, C, ALLOCATOR>::iterator stable_sorted_set<T, C, ALLOCATOR>::erase(iterator _it)
    {
        if (_it == end())
            return end();

        node* to_delete = _it.get_node();
        node_in_parent to_delete_in_parent = get_node_in_parent(to_delete);

        const node* right_child = to_delete->get_children(direction::right);
        const node* left_child = to_delete->get_children(direction::left);
        const size_t right_height = to_delete->get_children_height(direction::right);
        const size_t left_height = to_delete->get_children_height(direction::left);
        const direction highest_direction = right_height > left_height ? direction::right : direction::left;
        const direction lowest_direction = s_get_other_direction(highest_direction);

        node* lowest_imbalance = to_delete_in_parent.m_parent;

        if (right_child == nullptr && left_child == nullptr)
        {
            // leaf
            if (to_delete_in_parent.m_parent == nullptr)
                m_root = nullptr;
            else
                to_delete_in_parent.m_parent->set_children(nullptr, to_delete_in_parent.m_direction);
        }
        else if (right_child == nullptr || left_child == nullptr)
        {
            // one child
            node* child = to_delete->get_children(highest_direction);
            if (to_delete_in_parent.m_parent == nullptr)
            {
                m_root = child;
                child->m_parent = nullptr;
            }
            else
            {
                to_delete_in_parent.m_parent->set_children(child, to_delete_in_parent.m_direction);
            }
        }
        else
        {
            // two children
            node* to_swap = s_get_following_node_in_direction(to_delete, highest_direction);

            lowest_imbalance = to_swap;

            if(to_swap->m_parent != to_delete)
            {
                to_swap->m_parent->set_children(to_swap->get_children(highest_direction), lowest_direction);
                lowest_imbalance = to_swap->m_parent;
            }

            if (to_delete_in_parent.m_parent == nullptr)
            {
                m_root = to_swap;
                to_swap->m_parent = nullptr;
            }
            else
            {
                to_delete_in_parent.m_parent->set_children(to_swap, to_delete_in_parent.m_direction);
            }

            if(to_delete->get_children(lowest_direction) != to_swap)
                to_swap->set_children(to_delete->get_children(lowest_direction), lowest_direction);

            if(to_delete->get_children(highest_direction) != to_swap)
                to_swap->set_children(to_delete->get_children(highest_direction), highest_direction);
        }

        m_size--;

        std::destroy_at(to_delete);
        m_allocator.deallocate(to_delete);

        rebalance(lowest_imbalance);

        return iterator(to_delete_in_parent.m_parent);
    }

    template <typename T, typename C, SystemAllocator ALLOCATOR>
    stable_sorted_set<T, C, ALLOCATOR>::iterator stable_sorted_set<T, C, ALLOCATOR>::get(const T& _val)
    {
        node_in_parent node_in_parent;
        if (try_get(_val, node_in_parent))
            return iterator(node_in_parent.get(m_root));

        return iterator(nullptr);
    }

    template <typename T, typename C, SystemAllocator ALLOCATOR>
    stable_sorted_set<T, C, ALLOCATOR>::const_iterator stable_sorted_set<T, C, ALLOCATOR>::get(const T& _val) const
    {
        node_in_parent node_in_parent;
        if (try_get(_val, node_in_parent))
            return const_iterator(node_in_parent.get(m_root));

        return const_iterator(nullptr);
    }

    template <typename T, typename C, SystemAllocator ALLOCATOR>
    void stable_sorted_set<T, C, ALLOCATOR>::clear()
    {
        node* current = m_root;
        while (current != nullptr)
        {
            node* left = current->get_children(direction::left);
            node* right = current->get_children(direction::right);

            if (left != nullptr)
            {
                current = left;
            }
            else if (right != nullptr)
            {
                current = left;
            }
            else // (left == nullptr && right == nullptr)
            {
                node* to_delete = current;
                node_in_parent node_to_delete_in_parent = get_node_in_parent(to_delete);
                current = current->m_parent;

                {
                    std::destroy_at(to_delete);
                    m_allocator.deallocate(to_delete);
                }

                if (node_to_delete_in_parent.m_parent == nullptr)
                {
                    m_root = nullptr;
                }
                else
                {
                    node_to_delete_in_parent.m_parent->set_children(nullptr, node_to_delete_in_parent.m_direction);
                }
            }
        }

        m_root = nullptr;
        m_size = 0u;
    }

    template <typename T, typename C, SystemAllocator ALLOCATOR>
    size_t stable_sorted_set<T, C, ALLOCATOR>::size() const
    {
        return m_size;
    }

    template <typename T, typename C, SystemAllocator ALLOCATOR>
    stable_sorted_set<T, C, ALLOCATOR>::iterator stable_sorted_set<T, C, ALLOCATOR>::begin() const
    {
        return iterator{get_first_node()};
    }

    template <typename T, typename C, SystemAllocator ALLOCATOR>
    stable_sorted_set<T, C, ALLOCATOR>::const_iterator stable_sorted_set<T, C, ALLOCATOR>::cbegin() const
    {
        return const_iterator{get_first_node()};
    }

    template <typename T, typename C, SystemAllocator ALLOCATOR>
    stable_sorted_set<T, C, ALLOCATOR>::iterator stable_sorted_set<T, C, ALLOCATOR>::end() const
    {
        return iterator(nullptr);
    }

    template <typename T, typename C, SystemAllocator ALLOCATOR>
    stable_sorted_set<T, C, ALLOCATOR>::const_iterator stable_sorted_set<T, C, ALLOCATOR>::cend() const
    {
        return const_iterator(nullptr);
    }

    template <typename T, typename C, SystemAllocator ALLOCATOR>
    bool stable_sorted_set<T, C, ALLOCATOR>::try_get(const T& _val, node_in_parent& _node_in_parent) const
    {
        static constexpr C comp = C();

        _node_in_parent = {};

        node* current = m_root;
        while (current != nullptr)
        {
            if (comp(_val, current->m_data))
            {
                _node_in_parent.m_parent = current;
                _node_in_parent.m_direction = direction::left;
                current = current->get_children(direction::left);
            }
            else if (comp(current->m_data, _val))
            {
                _node_in_parent.m_parent = current;
                _node_in_parent.m_direction = direction::right;
                current = current->get_children(direction::right);
            }
            else
            {
                return true;
            }
        }

        return false;
    }

    template <typename T, typename C, SystemAllocator ALLOCATOR>
    stable_sorted_set<T, C, ALLOCATOR>::node_in_parent stable_sorted_set<T, C, ALLOCATOR>::get_node_in_parent(node* _node)
    {
        if (_node->m_parent == nullptr)
            return node_in_parent();

        return node_in_parent{.m_parent = _node->m_parent, .m_direction = _node == _node->m_parent->get_children(direction::right) ? direction::right : direction::left};
    }

    template <typename T, typename C, SystemAllocator ALLOCATOR>
    void stable_sorted_set<T, C, ALLOCATOR>::rebalance(node* _start)
    {
        while (_start != nullptr)
        {
            _start->recompute_height_from_direct_children();

            const int8_t balance = _start->get_balance();
            if (balance < -1 || balance > 1)
            {
                // rebalance
                const direction current_balance_direction = (balance < 0 ? direction::left : direction::right);
                node*& higher_child = _start->get_children(current_balance_direction);
                const int8_t higher_child_balance = higher_child->get_balance();
                const direction higher_child_balance_direction = (higher_child_balance < 0 ? direction::left : direction::right);

                const node_in_parent current_in_parent = get_node_in_parent(_start);
                node*& current_ref_in_parent = current_in_parent.m_parent == nullptr ? m_root : current_in_parent.m_parent->get_children(current_in_parent.m_direction);

                if (current_balance_direction == higher_child_balance_direction)
                {
                    s_simple_rotation(current_ref_in_parent, current_in_parent.m_parent, current_balance_direction);
                }
                else
                {
                    s_double_rotation(current_ref_in_parent, current_in_parent.m_parent, current_balance_direction);
                }
            }
            _start = _start->m_parent;
        }
    }

    template <typename T, typename C, SystemAllocator ALLOCATOR>
    stable_sorted_set<T, C, ALLOCATOR>::node* stable_sorted_set<T, C, ALLOCATOR>::get_first_node() const
    {
        node* prev = m_root;
        node* current = m_root;
        while (current != nullptr)
        {
            prev = current;
            current = current->get_children(direction::left);
        }
        return prev;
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
    void stable_sorted_set<T, C, ALLOCATOR>::s_simple_rotation(node*& _node_ref_in_parent, node* _parent, direction _direction)
    {
        const direction other_direction = s_get_other_direction(_direction);
        node* x = _node_ref_in_parent;
        node* z = x->get_children(_direction);

        x->set_children(z->get_children(other_direction), _direction);
        z->set_children(x, other_direction);

        _node_ref_in_parent = z;
        z->m_parent = _parent;

        x->recompute_height_from_direct_children();
        z->recompute_height_from_direct_children();
    }

    template <typename T, typename C, SystemAllocator ALLOCATOR>
    void stable_sorted_set<T, C, ALLOCATOR>::s_double_rotation(node*& _node_ref_in_parent, node* _parent, direction _direction)
    {
        const direction other_direction = s_get_other_direction(_direction);

        node* x = _node_ref_in_parent;
        node* z = x->get_children(_direction);
        node* y = z->get_children(other_direction);

        x->set_children(y->get_children(other_direction), _direction);
        z->set_children(y->get_children(_direction), other_direction);

        y->set_children(z, _direction);
        y->set_children(x, other_direction);

        _node_ref_in_parent = y;
        y->m_parent = _parent;

        x->recompute_height_from_direct_children();
        z->recompute_height_from_direct_children();
        y->recompute_height_from_direct_children();
    }

    template <typename T, typename C, SystemAllocator ALLOCATOR>
    stable_sorted_set<T, C, ALLOCATOR>::node* stable_sorted_set<T, C, ALLOCATOR>::s_get_next_node(node* _node)
    {
        return s_get_following_node_in_direction(_node, direction::right);
    }

    template <typename T, typename C, SystemAllocator ALLOCATOR>
    stable_sorted_set<T, C, ALLOCATOR>::node* stable_sorted_set<T, C, ALLOCATOR>::s_get_prev_node(node* _node)
    {
        return s_get_following_node_in_direction(_node, direction::left);
    }

    template <typename T, typename C, SystemAllocator ALLOCATOR>
    stable_sorted_set<T, C, ALLOCATOR>::node* stable_sorted_set<T, C, ALLOCATOR>::s_get_following_node_in_direction(node* _node, direction _direction)
    {
        const direction other_direction = s_get_other_direction(_direction);

        node* child_in_direction = _node->get_children(_direction);
        if (child_in_direction != nullptr)
        {
            node* prev = _node;
            node* current = child_in_direction;

            while (current != nullptr)
            {
                prev = current;
                current = current->get_children(other_direction);
            }

            return prev;
        }

        node* prev = _node;
        node* current = _node->m_parent;

        while (current != nullptr && (current->get_children(_direction) == prev))
        {
            prev = current;
            current = current->m_parent;
        }

        return current;
    }

#if defined(_DEBUG)
    template <typename T, typename C, SystemAllocator ALLOCATOR>
    void stable_sorted_set<T, C, ALLOCATOR>::print_as_dot()
        requires Arithmetic<T>
    {
        containers::string output(
            "digraph G {\n"
            "graph [ordering=\"out\"]\n"
        );

        auto print_edge = [&](node* _from, node* _to, direction _dir)
        {
            output += "\"";
            output += _from == nullptr ? "root" : std::to_string(_from->m_data).c_str();
            output += "\"";

            output += " -> ";

            output += "\"";
            output += _to == nullptr ? "????" : std::to_string(_to->m_data).c_str();
            output += "\"";

            if (_from != nullptr)
            {
                output += "[label=\"";
                output += _dir == direction::left ? "l" : "r";
                output += "\"]";
            }
            output += "\n";
        };

        containers::resizable_array<std::pair<node*, direction>> stack;
        stack.emplace_back(m_root, direction::left);

        while (!stack.empty())
        {
            std::pair<node*, direction> top_of_stack = stack.back();
            stack.pop_back();

            if (top_of_stack.first)
            {
                print_edge(top_of_stack.first->m_parent, top_of_stack.first, top_of_stack.second);

                stack.emplace_back(top_of_stack.first->get_children(direction::right), direction::right);
                stack.emplace_back(top_of_stack.first->get_children(direction::left), direction::left);
            }
        }

        output += "}";

        VEER_LOG(output.c_str());
    }

    template <typename T, typename C, SystemAllocator ALLOCATOR>
    bool stable_sorted_set<T, C, ALLOCATOR>::validate()
    {
        containers::resizable_array<const node*> stack;
        stack.emplace_back(m_root);

        static constexpr C comp = C();

        size_t visited_nodes = 0u;
        while (!stack.empty())
        {
            const node* top_of_stack = stack.back();
            stack.pop_back();

            if (top_of_stack)
            {
                ++visited_nodes;
                // check order
                const node* left = top_of_stack->get_children(direction::left);
                if (left != nullptr && !comp(left->m_data, top_of_stack->m_data))
                {
                    VEER_LOG_ERROR("Wrong order");
                    VEER_BREAKPOINT();
                    return false;
                }

                const node* right = top_of_stack->get_children(direction::right);
                if (right != nullptr && !comp(top_of_stack->m_data, right->m_data))
                {
                    VEER_LOG_ERROR("Wrong order");
                    VEER_BREAKPOINT();
                    return false;
                }

                // check balance
                if (top_of_stack->get_balance() > 1 || top_of_stack->get_balance() < -1)
                {
                    VEER_LOG_ERROR("Wrong balance");
                    VEER_BREAKPOINT();
                    return false;
                }

                stack.emplace_back(top_of_stack->get_children(direction::right));
                stack.emplace_back(top_of_stack->get_children(direction::left));
            }
        }

        if (visited_nodes != size())
        {
            VEER_LOG_ERROR("Wrong number of nodes");
            VEER_BREAKPOINT();
            return false;
        }
        return true;
    }
#endif // defined(_DEBUG)
} // namespace veer::containers