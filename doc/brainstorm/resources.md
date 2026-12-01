# Resources

We get to the part where loading things from memory will start to make sense (starting with compiled shaders with their reflection metadata).  

On a high level, let's experiment with some API I'd like :  

data/engine/shader/blit.hd

```json
{
    "constant_buffers": 
    [
        {
            "name": "material_data",
            "elements":
            [
                { "name": "viewport_size", "type": "uint2" },
                { "name": "input_tex", "type": "DescriptorHandle<Texture2D>" }
            ]
        },
        {
            "name": "frame_data",
            "elements":
            [
                { "name": "camera_view", "type": "float4x4" },
                { "name": "camera_proj", "type": "float4x4" },
                { "name": "time", "type": "float" },
                // ...
                { "name": "window_size", "type": "uint2" }
            ],
        }
    ],
    "input_layout":
    [
        { "name": "pos", "type": "r32g32b32_float", "semantic": "POSITION" },
        { "name": "uv", "type": "r32g32_float", "semantic": "TEXCOORD" },
    ],
    "output_layout":
    [
        { "type": "r8g8b8a8_unorm" },
    ],
    "blend_state": 
    {
        "src_color": "one", "dst_color": "zero", "op_color": "add",
        "src_alpha": "one", "dst_alpha": "zero", "op_alpha": "add",
        "write_mask": "all"
    },
    "rasterizer_state": { "wireframe": false, "cull": "back" },
    "depth_state": { "access": "none", "func": "none" },
    "stencil_state": { /* */ },
    "passes" :
    [
        {
            "type": "vertex",
        },
        {
            "type": "pixel",
        }
    ],
}
```

## HxA

We have multiple file types. I am quite interested in HxA for the meshes and textures. Since it's (sort of) a binary format, I won't use it for everything, BUT the nice idea behind it is that it's also a memory layout. I can have things in clear .json or in .yml for metadata and load them with a json/yml loader, and output a HxA. Or just have raw meshes in gltf/obj/whatever and load them to HxA.  

Example : 

```txt
// mesh
teapot.obj

// texture
grid_texture.dds

// shader
placeholder_shader.meta.json
placeholder_shader.vs.bin
placeholder_shader.ps.bin
```

I could ask something like that on the low level loading part :  

```c++
veer::containers::path teapot_obj_path("teapot.obj");
veer::unique_ptr<veer::hxa_node> hxa_teapot = nullptr;

{
    veer::os::filesystem::mmap memory_mapped_file(teapot_obj_path)
    hxa_teapot = veer::whatever::parse_file(memory_mapped_file.get());
    // internally :
    {
        return get_parser_from_file(_file.get())(_file.get());
    }
}

// Or, more complete : 

veer::containers::path paths[] = {
    veer::containers::path("placeholder_shader.meta.json"),
    veer::containers::path("placeholder_shader.vs.bin"),
    veer::containers::path("placeholder_shader.ps.bin"),
};

veer::resizable_array<veer::unique_ptr<veer::hxa_node>> hxa_nodes;

for(auto& path : paths)
{
    veer::os::filesystem::mmap memory_mapped_file(path)
    hxa_nodes.push_back(veer::whatever::parse_file(memory_mapped_file.get()));
}
```

## Low level resource brainstorming 

```c++
veer::containers::path path("placeholder_shader.meta.json"),

veer::resource placeholder_shader_resource = veer::resource(path);

veer::resource placeholder_shader_resource = veer::resource(path);
```

A veer binary_object is raw data. 

```c++
namespace veer::serialization
{
    class binary_object
    {
    public:
        // the data will be copied
        binary_object(containers::span<byte_t> _buffer);

    public:
        containers::span<byte_t> get();

    private:
        containers::resizable_array<byte_t> m_data;
    };

    void example()
    {
        os::filesystem::mmap memory_mapped_file("some/path/to/a/file");
        serialization::binary_object file_blob(memory_mapped_file.get());

        const float array_of_floats[] = { 1.f, 1.f, 2.f, 3.f, 5.f, 8.f, 13.f /*...*/ };
        serialization::binary_object blob(
            containers::span<byte_t>(
                static_cast<byte_t*>(array_of_floats), 
                VEER_STATIC_ARRAY_SIZE(array_of_floats) * sizeof(float) 
            )
        );
    }
```

A veer resource is anything that has a limited lifetime. 

```c++
/*
    class graph_node
    {
    public:
        void add_edge(graph_node& _other);
        void remove_edge(graph_node& _other);
    };

    class directed_graph_node
    {
    public:
        void add_successor(directed_graph_node& _successor);
        void remove_successor(directed_graph_node& _successor);

        template<typename FUNC>
        void for_each_successor(FUNC fun);

    private:
        void add_predecessor(directed_graph_node& _predecessor);
        void remove_predecessor(directed_graph_node& _predecessor);

    private:
        using edge_t = graph_node*;
        containers::resizable_array<edge_t> m_edges;
    };

    class resource
    {
    private:
        directed_graph_node m_dependency_graph_node;

        // renaming passthrough for the graph successor/predecessor functions 
    public:
        void add_dependency(resource& _dependency);
        void remove_dependency(resource& _dependency);

        template<typename FUNC>
        void for_each_dependency(FUNC fun);

    private:
        // handled by dependent node
        void add_dependent(resource& _dependency);
        void remove_dependent(resource& _dependency);
    };
*/
```

```c++
    template<typename T>
    class loader
    {
        virtual T operator()() = 0;
    };

    class resource_base
    {
        virtual ~resource_base() = 0;
    };

    template<typename T>
    class resource_generic : public resource_base
    {
    public:
        resource_generic(T&& _object)
            : m_object{std::move(_object)}
        {

        }

    private:
        T m_object;
    };

    using binary_object_resource_t = resource_generic<binary_object>;

    class binary_object_file_loader : public loader<binary_object>
    {
        binary_object_file_loader(containers::path _path);

        virtual binary_object operator()() override
        {
            os::filesystem::mmap mmap(m_path);
            return binary_object(mmap.get());
        };

    private:
        containers::path m_path;
    };

    struct my_custom_type {};
    using my_custom_type_resource_t = typed_resource<my_custom_type>

    class resource_context
    {
    public:
        // Whatever, a bool, this, I don't know / care right now
        enum class state
        {
        };

        template<typename T>
        const typed_resource<T>& load_resource(const loader<T>& _loader)
        {
            veer::unique_ptr<typed_resource<T>> new_typed_resource = veer::unique_ptr<typed_resource<T>>::make(_loader);
            m_resource.push_back(static_cast<veer::unique_ptr<resource>>(new_typed_resource));
            return *m_resource.back();
        }

        void load()
        {
            for(veer::unique_ptr<resource>& res : m_resource)
            {
                res->load();
            }
        }

    private:
        // TODO : maybe a map or whatever
        containers::resizable_array<veer::unique_ptr<resource>> m_resources;
    };


    template<typename T>
    struct resource_and_loader
    {
        veer::unique_ptr<typed_resource<T>> m_resource;
        veer::unique_ptr<loader> m_loader;
    };

    class resource_context_filler
    {
        veer::unique_ptr<resource_context> 
    };

    void example()
    {
        resource_context custom_rc;

        binary_object_file_loader blob_from_file_loader("some/path/to/file");
        const binary_object_resource_t& blob_resource = custom_rc.create<binary_object>(blob_from_file_loader);

        // ... 
        // Is deferred loading really something we want ?

        custom_rc.load();

        blob_resource
    }
}
```

```c++
class resource
{
    resource(sdt::type_info& _object_type)
        : m_object_type{_object_type}
    {}

    virtual ~resource() = 0;

public:
    const std::type_info& get_object_type() { return m_object_type; }

private:
    const std::type_info& m_object_type;
};

// We could do this, but we can't expect to be able to modify each class we need as a resource
// and this can lead to mistakes when passing the typeid

class binary_object_resource : public resource
{
    binary_object_resource()
        : resource(typeid(binary_object_resource))
    { }
};

// CRTP at the rescue : 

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
    static constexpr bool is(const resource& _resource);
    {
        return _resource.get_object_type() == typeid(object_t)
    }

    static constexpr const typed_resource<object_>& as(const resource& _resource);
    {
        VEER_ASSERT(T::is(_resource), "Invalid resource cast");
        return static_cast<const typed_resource<object_t>&>(_resource);
    }

    template<typename T>
    static constexpr T& as(resource& _resource);
    {
        VEER_ASSERT(T::is(_resource), "Invalid resource cast");
        return static_cast<typed_resource<object_t>&>(_resource);
    }

private:
    object_t m_object;
};


// Now, we can create our type this way. Easier, faster, and safer : 

using binary_object_resource_t = typed_resource<binary_object>;

// Then if we add a loader class, we can start to do fun things :

class resource_loader
{
    virtual veer::unique_ptr<resource> operator()() = 0;
};

template<typename RESOURCE_TYPE>
class typed_resource_loader : public resource_loader
{
public:
    using resource_t = RESOURCE_TYPE;

    veer::unique_ptr<resource> operator()()
    {
        return veer::unique_ptr<resource_t>::make(load());
    }
protected:
    virtual resource_t::object_t load() = 0;
};

// We only need to implement the load() function that returns an object of the same type as the one contained in the resource

class binary_object_file_loader : public typed_resource_loader<binary_object_resource_t>
{
public:
    binary_object_file_loader(const containers::path& _path)
        : m_path(_path)
    { }

    virtual binary_object load() override
    {
        os::filesystem::mmap mmap(m_path);
        return binary_object(mmap.get());
    }

private:
    containers::path m_path;
};

// And finally, we could work only with the above constructs, but at one point handling multiple resources will get 
// tedious so we need a sort of resource collection that can handle all contained resources lifetime. 

class resource_context
{
    // template<typename T, typename ...ARGS>
    // const typed_resource<T>& create(const char* _name, ARGS&&... _args)
    // {
    //     m_resources[_name] = veer::unique_ptr<T>::make(_args);
    //     return get<T>(_name);
    // }

    template<typename T>
    T& create(const char* _name, const typed_resource_loader<T>& _loader)
    {
        return static_cast<T&>(create(_name, _loader));
    }

    const resource& create(const char* _name, const resource_loader& _loader)
    {
        // instant resource creation, nothing async or whatever
        m_resources[_name] = _loader();
        return get(_name);
    }

    template<typename T>
    typed_resource<T>& get(const char* _name) const
    {
        typed_resource<T>::as(get(_name));
    }

    resource& get(const char* _name) const
    {
        return m_resources[_name];
    }
    
protected:
    containers::map<const char*, veer::unique_ptr<resource>>& get_resources()
    {
        return m_resources;
    }

private:
    // Requires that each map node is stable in memory
    containers::map<const char*, veer::unique_ptr<resource>> m_resources;
};



void example()
{
    resource_context custom_rc;

    os::filesystem::path path("path/to/some/file/shader_vs.bin");
    // os::filesystem::mmap mmap(path);
    // const binary_object_resource_t& blob_resource = custom_rc.create<binary_object_resource_t>("shader_vs.bin", mmap.get());

    // Or with a loader

    binary_object_file_loader blob_from_file_loader(path);
    const binary_object_resource_t& blob_resource = custom_rc.create<binary_object_resource_t>("shader_vs.bin", blob_from_file_loader);

    // ...

    const binary_object_resource_t& blob_resource = custom_rc.get<binary_object_resource_t>("shader_vs.bin", mmap.get());
    const binary_object& blob = blob_resource.get();
}
```

Then we could work on this with things like this (NOTE: I don't like this very much because we could get a lot of problems by trying to get anything before calling update()) :  

```c++
class deferred_resource_context : public resource_context
{

    template<typename T>
    const T& push(const char* _name, const resource_loader<T>& _loader)
    {
        // instant resource creation, nothing async or whatever
        m_resource_loaders[_name] = veer::unique_ptr<resource_loader<T>>::make(_loader);
    }

    void update()
    {
        get_resources().clear();

        for(std::pair<const char*, veer::unique_ptr<resource_loader>>& kvp : m_resource_loaders)
        {
            create(kvp.first, *kvp.second);
        }
    }

private:
    containers::map<const char*, veer::unique_ptr<resource_loader>> m_resource_loaders;
};

void example()
{
    os::filesystem::path paths[] = {
        "data/engine/shader/cs_fft_radix_8_last.bin",
        "data/engine/shader/cs_fft_radix_8_main.bin",
        "data/engine/shader/cs_spectrum_animate.bin",
        "data/engine/shader/cs_spectrum_init.bin",
        "data/engine/shader/ps_blit.bin",
        "data/engine/shader/vs_blit.bin",
        // ...
    };

    deferred_resource_context shaders_rc;

    for (auto& path : paths)
    {
        shaders_rc.push(path.filename(), binary_object_file_loader(path));
    }

    // And then, when needed, we could load or reload all at once like so 
    shaders_rc.update();
}
```

Maybe make things clear that the state of a resource is uncertain in the deferred_resource_context by making 
the inheritance private and overloading get with a pointer/optional return value.

## Higher level stuff

```c++
struct json_object
{
    // something
};

using json_object_resource_t = typed_resource<json_object>;

class json_object_file_loader : public typed_resource_loader<json_object_resource_t>
{
    json_object_file_loader(const containers::path& _path)
        : m_path(_path)
    { }

public:
    virtual json_object load() override
    {
        os::filesystem::mmap mmap(m_path);
        return veer::parser::from_json(mmap.get())
    }

private:
    containers::path m_path;
};



struct shader_metadata
{
    constant_buffer_definition m_frame_cb_def;
    constant_buffer_definition m_material_cb_def;
    shader_signature m_signature;
    shader_render_state m_render_state;
};

using shader_metadata_resource_t = typed_resource<shader_metadata>;

class shader_metadata_loader : public typed_resource_loader<shader_metadata_resource_t>
{
    shader_metadata_loader(const containers::path& _path)
        : m_json_loader(_path)
    { }

public:
    virtual shader_metadata load() override
    {
        json_object json_shader_metadata = m_json_loader.load();
        shader_metadata metadata;
        // build shader metadata from json_object
        return metadata;
    }

private:
    json_object_file_loader m_json_loader;
};

void example()
{
    os::filesystem::path shader_reflection_path("data/engine/shader/blit.meta.json");
    shader_metadata_loader loader(shader_reflection_path);
}
```

There might be a bit too much template going on for nothing. It might make things more complicated. But by using composition instead of inheritance I can still make one loader from another and composition > inheritance anyway.   

I could even be crazy with this and create a full shader source loader that create a shader from a list of path :

```c++
// everithing needed to build a technique
struct shader_source
{
    shader_metadata m_metadata;
    shader_stage_source_container_t m_source_blobs;
};

using shader_source_resource_t = typed_resource<shader_source>;

class shader_source_file_loader : public typed_resource_loader<shader_source_resource_t>
{
    shader_source_file_loader(const os::filesystem::path& _dir, const char* _name)
    { }

public:
    virtual shader_source load() override
    {
        shader_source result;

        os::filesystem::path& metadata_path = build_metadata_path(_dir, _name);
        result.m_metadata = shader_metadata_loader(metadata_path)();

        if (result.m_metadata.has_pass(shader_stage_type::vertex))
        {
            os::filesystem::path& vs_path = build_vs_bin_path(_dir, _name);
            result.m_source_blobs[static_cast<size_t>(shader_stage_type::vertex)] = binary_object_loader(vs_path);
        }

        if (result.m_metadata.has_pass(shader_stage_type::pixel))
        {
            os::filesystem::path& ps_path = build_ps_bin_path(_dir, _name);
            result.m_source_blobs[static_cast<size_t>(shader_stage_type::pixel)] = binary_object_loader(ps_path);
        }

        if (result.m_metadata.has_pass(shader_stage_type::compute))
        {
            os::filesystem::path& cs_path = build_cs_bin_path(_dir, _name);
            result.m_source_blobs[static_cast<size_t>(shader_stage_type::compute)] = binary_object_loader(cs_path);
        }
    }

private:
    os::filesystem::path m_dir_path;
};

void example()
{
    os::filesystem::path shader_dir_path("data/engine/shader");
    containers::string shader_name("blit");

    shader_source_file_loader loader(shader_dir_path, shader_name.c_str());

    resource_context shader_rc;
    shader_source_resource_t blit_source = shader_rc.create<shader_source_resource_t>("blit", loader);

    // we can simply create a technique from blit now
}
```



## Ordered TODOs

### Low level resource system

* Implement a memory stable map / set (AVL tree or something like it)
* Add above classes (last code snippet from the low level resource brainstorming section) :
    * resource/typed_resource
    * resource_loader/typed_resource_loader
    * resource_context/deferred_resource_context
* Implement a test case (with shader sources loading):
    * os::filesystem::mmap (OS agnostic memory map tool)
    * (core) binary_object Binary object
    * os::filesystem::path class

