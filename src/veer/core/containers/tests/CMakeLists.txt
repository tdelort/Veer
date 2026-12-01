if(BUILD_TESTS)
	target_sources(veer
		PRIVATE
		resizable_array_tests.cpp
		stable_sorted_set_tests.cpp
	)
endif()