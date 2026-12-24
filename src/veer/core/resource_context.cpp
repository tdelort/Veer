#include "resource_context.h"

#include <veer/core/containers/stable_sorted_map.h>

namespace veer
{
    const resource& resource_context::create(const char* _name, const resource_loader& _loader)
    {
        // instant resource creation, nothing async or whatever
        auto [it, _] = m_resources.insert({_name, _loader()});
        return *(it->m_value);
    }

    resource* resource_context::get(const char* _name) const
    {
        resource_map_t::const_iterator it = m_resources.get(_name);
        if(it == m_resources.end())
            return nullptr;
        return it->m_value.get();
    }
        
    resource_context::resource_map_t& resource_context::get_resources()
    {
        return m_resources;
    }

    void deferred_resource_context::update()
    {
        get_resources().clear();

        for(auto& [key, value] : m_resource_loaders)
        {
            create(key, *value);
        }
    }
}
