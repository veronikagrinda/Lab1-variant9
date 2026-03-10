cmake_minimum_required(VERSION 3.16)
project(Lab01_Variant09)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(Lab01
    main.cpp
    src/ConfigManager.cpp
    src/Logger.cpp
    src/EventDispatcher.cpp
    src/OrderValidator.cpp
    src/OrderProcessor.cpp
    src/StatisticsCollector.cpp
    src/ReportFactory.cpp
    src/SummaryReport.cpp
    src/DetailedReport.cpp
    src/CustomerReport.cpp
    src/PaymentMethodReport.cpp
)