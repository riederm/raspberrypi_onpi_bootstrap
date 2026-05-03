#!/usr/bin/env python3
"""MQTT client for the bootstrap server: publishes a message and prints the echo."""

import argparse
import sys

import paho.mqtt.client as mqtt

TOPIC_IN = "bootstrap/in"
TOPIC_OUT = "bootstrap/out"


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--host", default="127.0.0.1", help="MQTT broker host")
    parser.add_argument("--port", type=int, default=1883, help="MQTT broker port")
    parser.add_argument("--message", default="hello from python", help="Message to send")
    args = parser.parse_args()

    received: list[str] = []

    def on_connect(client, _userdata, _flags, rc):
        if rc != 0:
            print(f"connect failed: rc={rc}", file=sys.stderr)
            client.disconnect()
            return
        client.subscribe(TOPIC_OUT, qos=1)
        client.publish(TOPIC_IN, args.message, qos=1)

    def on_message(client, _userdata, msg):
        received.append(msg.payload.decode("utf-8", errors="replace"))
        client.disconnect()

    client = mqtt.Client(client_id="bootstrap-client")
    client.on_connect = on_connect
    client.on_message = on_message
    client.connect(args.host, args.port, keepalive=30)
    client.loop_forever()

    if not received:
        print("no response", file=sys.stderr)
        return 1
    print(received[0])
    return 0


if __name__ == "__main__":
    sys.exit(main())
