find_package(PahoMqttCpp REQUIRED)

add_executable(server src/main.cpp)
target_compile_options(server PRIVATE -Wall -Wextra -Wpedantic)
target_link_libraries(server PRIVATE PahoMqttCpp::paho-mqttpp3)
