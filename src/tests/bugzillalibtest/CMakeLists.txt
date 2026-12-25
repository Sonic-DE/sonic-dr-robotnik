add_executable(bugzillalibtest bugzillalibtest.cpp)
ecm_mark_as_test(bugzillalibtest)

target_link_libraries(bugzillalibtest KF6::KIOWidgets KF6::I18n qbugzilla DrKonqiInternal)
