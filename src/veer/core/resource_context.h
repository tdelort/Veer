#pragma once

#include <veer/core/core.h>
#include <veer/core/resource.h>
#include <veer/core/resource_loader.h>

#include <veer/core/containers/stable_sorted_map.h>

namespace veer
{
    class resource_context
    {
    public:
        template<typename T>
        T& create(const char* _name, const typed_resource_loader<T>& _loader)
        {
            return static_cast<T&>(create(_name, _loader));
        }

        const resource& create(const char* _name, const resource_loader& _loader);

        template<typename T>
        typed_resource<T>* get(const char* _name) const
        {
            return typed_resource<T>::as(get(_name));
        }

        resource* get(const char* _name) const;
        
    protected:
        using resource_map_t = containers::stable_sorted_map<const char*, veer::unique_ptr<resource>>;
        resource_map_t& get_resources();

    private:
        resource_map_t m_resources;
    };

    class deferred_resource_context : public resource_context
    {
        template<typename T>
        void push(const char* _name, const typed_resource_loader<T>& _loader)
        {
            m_resource_loaders.insert({_name, unique_ptr<typed_resource_loader<T>>::make(_loader)});
        }

        void update();

    private:
        using loader_map_t = containers::stable_sorted_map<const char*, veer::unique_ptr<resource_loader>> ;
        loader_map_t m_resource_loaders;
    };
}
