cmake_minimum_required(VERSION 3.16)
project(CppFriendAndOperatorOverloading LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(EXAMPLES
    01_friend_function
    02_member_operator_plus
    03_friend_operator_plus
    04_stream_operators
    05_comparison_operator
    06_unary_operator
)

foreach(example IN LISTS EXAMPLES)
    add_executable(${example} examples/${example}.cpp)
    target_compile_options(${example} PRIVATE
        $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic>
    )
endforeach()
