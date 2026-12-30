add_executable(tst_database tst_database.cpp)
target_link_libraries(tst_database PRIVATE Qt6::Test Qt6::Sql photolib_db)
add_test(NAME database COMMAND tst_database)
