#include <mqtt/async_client.h>

#include <atomic>
#include <chrono>
#include <csignal>
#include <iostream>
#include <string>

namespace {
constexpr const char* kDefaultBroker = "tcp://localhost:1883";
constexpr const char* kClientId = "bootstrap-server";
constexpr const char* kTopicIn = "bootstrap/in";
constexpr const char* kTopicOut = "bootstrap/out";
constexpr int kQos = 1;

std::atomic<bool> g_stop{false};
}  // namespace

int main(int argc, char** argv) {
    const std::string broker = (argc >= 2) ? argv[1] : kDefaultBroker;

    std::signal(SIGINT, [](int) { g_stop = true; });
    std::signal(SIGTERM, [](int) { g_stop = true; });

    mqtt::async_client client(broker, kClientId);
    auto conn_opts = mqtt::connect_options_builder().clean_session().finalize();

    std::cout << "connecting to " << broker << "..." << std::endl;
    client.start_consuming();
    client.connect(conn_opts)->wait();
    client.subscribe(kTopicIn, kQos)->wait();
    std::cout << "subscribed to '" << kTopicIn << "', echoing to '" << kTopicOut << "'" << std::endl;

    while (!g_stop) {
        auto msg = client.try_consume_message_for(std::chrono::milliseconds(200));
        if (!msg) continue;
        std::cout << "[" << msg->get_topic() << "] " << msg->to_string() << std::endl;
        client.publish(mqtt::make_message(kTopicOut, msg->get_payload(), kQos, false));
    }

    std::cout << "shutting down" << std::endl;
    client.unsubscribe(kTopicIn)->wait();
    client.stop_consuming();
    client.disconnect()->wait();
    return 0;
}
