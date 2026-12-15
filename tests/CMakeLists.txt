# One small console program per test file. Run them all with:  ctest --test-dir build
foreach(name tst_cwaparser tst_geoprojection)
    qt_add_executable(${name} ${name}.cpp)
    target_link_libraries(${name} PRIVATE core Qt6::Test)
    add_test(NAME ${name} COMMAND ${name})
endforeach()
