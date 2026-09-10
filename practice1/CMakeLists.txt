
project(practice1)
add_executable(practice1)
target_compile_features(practice1 PUBLIC cxx_std_23)

target_sources(practice1
	PRIVATE
		"main.cpp"
)