if(BUILD_TESTS)
	target_sources(veer
		PRIVATE
		json_tests.cpp
	)
endif()