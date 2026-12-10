#pragma once

#include <veer/core/core.h>
#include <veer/core/resource.h>
#include <veer/core/resource_loader.h>

#include <veer/core/containers/stable_sorted_map.h>

namespace veer
{
    class resource_context
    {
        template<typename T>
        T& create(const char* _name, const typed_resource_loader<T>& _loader)
        {
            return static_cast<T&>(create(_name, _loader));
        }

        const resource& create(const char* _name, const resource_loader& _loader)
        {
            // instant resource creation, nothing async or whatever
            auto [it, _] = m_resources.insert({_name, _loader()});
            return *(it->m_value);
        }

        template<typename T>
        typed_resource<T>* get(const char* _name) const
        {
            typed_resource<T>::as(get(_name));
        }

        resource* get(const char* _name) const
        {
            resource_map_t::iterator it = m_resources.get(_name);
            if(it == m_resources.end())
                return nullptr;
            return it->m_value.get();
        }
        
    protected:
        using resource_map_t = containers::stable_sorted_map<const char*, veer::unique_ptr<resource>>;
        resource_map_t& get_resources()
        {
            return m_resources;
        }

    private:
        resource_map_t m_resources;
    };
}
