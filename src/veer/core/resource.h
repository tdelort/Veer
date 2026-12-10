#pragma once

#include <veer/core/core.h>
#include <veer/core/debug.h>

namespace veer
{
    class resource
    {
    public:
        resource(const std::type_info& _object_type)
            : m_object_type{_object_type}
        {}

        virtual ~resource() = 0;

    public:
        const std::type_info& get_object_type() const { return m_object_type; }

    private:
        const std::type_info& m_object_type;
    };

    template<typename T>
    class typed_resource : public resource
    {
    public:
        using object_t = T; 

    public:
        typed_resource(object_t&& _object)
            : resource(typeid(object_t))
            , m_object{std::move(_object)}
        {

        }

        const object_t& get() const { return m_object; }
        object_t& get() { return m_object; }

    public:
        static constexpr bool is(const resource& _resource)
        {
            return _resource.get_object_type() == typeid(object_t);
        }

        static constexpr const typed_resource<object_t>* as(const resource& _resource)
        {
            if(!T::is(_resource))
                return static_cast<const typed_resource<object_t>&>(_resource);
            return nullptr;
        }

        static constexpr typed_resource<object_t>* as(resource& _resource)
        {
            if(!T::is(_resource))
                return static_cast<typed_resource<object_t>&>(_resource);
            return nullptr;
        }

    private:
        object_t m_object;
    };
}