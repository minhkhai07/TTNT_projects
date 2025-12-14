import paho.mqtt.client as mqtt
import json
import time

# =====================================================
# CORE-IOT GATEWAY CONFIG
# =====================================================
THINGSBOARD_HOST = "app.coreiot.io"
THINGSBOARD_PORT = 1883
GATEWAY_TOKEN = "pX3LuNTjtoRAVGTr5Rr6"
GATEWAY_TOPIC = "v1/gateway/telemetry"

# =====================================================
# TINYMQTT CONFIG
# =====================================================
LOCAL_BROKER = "127.0.0.1"
LOCAL_PORT = 1883
LOCAL_TOPIC = "home/+/dht11"

# =====================================================
# CORE-IOT CLIENT
# =====================================================
coreiot_client = mqtt.Client(client_id="Python-Gateway")
coreiot_client.username_pw_set(GATEWAY_TOKEN)

def on_coreiot_connect(client, userdata, flags, rc):
    if rc == 0:
        print("Connected to Core-IoT Gateway")
    else:
        print("Core-IoT connect failed:", rc)

coreiot_client.on_connect = on_coreiot_connect
coreiot_client.connect(THINGSBOARD_HOST, THINGSBOARD_PORT, 60)
coreiot_client.loop_start()

# =====================================================
# TINYMQTT CLIENT
# =====================================================
def on_local_connect(client, userdata, flags, rc):
    print("Connected to TinyMQTT")
    client.subscribe(LOCAL_TOPIC)

def on_local_message(client, userdata, msg):
    """
    Topic: tinymqtt/ESP32_001/telemetry
    Payload: {"temperature":28,"humidity":60}
    """
    try:
        payload = json.loads(msg.payload.decode())
        device_name = msg.topic.split("/")[1]

        gateway_payload = {
            device_name: [
                {
                    "ts": int(time.time() * 1000),
                    "values": payload
                }
            ]
        }

        coreiot_client.publish(
            GATEWAY_TOPIC,
            json.dumps(gateway_payload),
            qos=1
        )

        print(f"Forwarded {device_name} → Core-IoT")

    except Exception as e:
        print("Error:", e)

local_client = mqtt.Client(client_id="TinyMQTT-Subscriber")
local_client.on_connect = on_local_connect
local_client.on_message = on_local_message

local_client.connect(LOCAL_BROKER, LOCAL_PORT, 60)
local_client.loop_forever()
