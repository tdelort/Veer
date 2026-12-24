add_subdirectory(tests)

target_sources(veer
	PRIVATE
        json_loader.cpp
        json_parser.cpp
        json_object.cpp
)