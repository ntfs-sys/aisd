
project(lab2)
add_executable(lab2)
target_compile_features(lab2 PUBLIC cxx_std_23)

target_sources(lab2
	PRIVATE
		main.cpp
	PUBLIC
	FILE_SET "modules" TYPE CXX_MODULES FILES
	LinkedList.cppm
	Node.cppm
)