set(BACKTRACEPARSER_SRCS
    backtraceparser.cpp
    backtraceparsergdb.cpp
    backtraceparsernull.cpp
    backtraceparserlldb.cpp
    backtraceparser.h
    backtraceparsergdb.h
    backtraceparsernull.h
    backtraceparserlldb.h
)

add_library(drkonqi_backtrace_parser STATIC ${BACKTRACEPARSER_SRCS})
target_link_libraries(drkonqi_backtrace_parser PUBLIC Qt::Core drkonqi-logging)
