#pragma once

#include <veer/core/core.h>
#include <veer/core/resource.h>
#include <veer/core/unique_ptr.h>

namespace veer
{
    class resource_loader
    {
    public:
        virtual ~resource_loader() = default;

        virtual unique_ptr<resource> operator()() const = 0;
    };

    template<typename RESOURCE_TYPE>
    class typed_resource_loader : public resource_loader
    {
    public:
        using resource_t = RESOURCE_TYPE;

        veer::unique_ptr<resource> operator()() const final
        {
            return veer::unique_ptr<resource_t>::make(load());
        }
    protected:
        virtual resource_t::object_t load() const = 0;
    };
}