# Each test is a small program that drives the library from C
add_executable(gsc_smoke run.c)
target_link_libraries(gsc_smoke PRIVATE libgsc)
add_test(NAME smoke COMMAND gsc_smoke WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})
set_target_properties(gsc_smoke PROPERTIES
	# next to the DLL on Windows
	RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
