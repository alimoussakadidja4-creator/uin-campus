add_executable(uin-campus main.cpp)
target_link_libraries(uin-campus PRIVATE uin::core uincampus_options)

install(TARGETS uin-campus RUNTIME DESTINATION bin)

# Tests unitaires

add_executable(test_poste test_poste.cpp)
target_link_libraries(test_poste PRIVATE uin::core uincampus_options)
add_test(NAME test_poste COMMAND test_poste)

add_executable(test_laboratoire test_laboratoire.cpp)
target_link_libraries(test_laboratoire PRIVATE uin::core uincampus_options)
add_test(NAME test_laboratoire COMMAND test_laboratoire)

add_executable(test_creneau test_creneau.cpp)
target_link_libraries(test_creneau PRIVATE uin::core uincampus_options)
add_test(NAME test_creneau COMMAND test_creneau)

add_executable(test_persistence test_persistence.cpp)
target_link_libraries(test_persistence PRIVATE uin::core uincampus_options)
add_test(NAME test_persistence COMMAND test_persistence)
add_executable(test_evaluation test_evaluation.cpp)
target_link_libraries(test_evaluation PRIVATE uin::core uincampus_options)
add_test(NAME test_evaluation COMMAND test_evaluation)
add_executable(test_gestion_academique test_gestion_academique.cpp)
target_link_libraries(test_gestion_academique PRIVATE uin::core uincampus_options)
add_test(NAME test_gestion_academique COMMAND test_gestion_academique)