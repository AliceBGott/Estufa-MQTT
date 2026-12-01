import numpy as np
import matplotlib as mp
import matplotlib.pyplot as plt
import paho.mqtt.client as paho
import time


TOPIC_ESP32 = "wokwi_demo_9876/esp32/out"


last_temp = None
last_hum = None


def on_subscribe(client, userdata, mid, granted_qos):
  print("Subscribed: "+str(mid)+" "+str(granted_qos))

def on_message(client, userdata, msg):
  global last_temp, last_hum
  print(msg.topic+" "+str(msg.qos)+" "+str(msg.payload)) 
  payload = msg.payload.decode("utf-8", errors="replace").strip()

  # O .ino envia "temp,hum,ldrRaw" -> índice [0] é a temperatura
  partes = [p.strip() for p in payload.split(",")]
  try:
    temperatura = float(partes[0])
    last_temp = temperatura
    print(f"Temperatura recebida do .ino: {temperatura:.2f} °C (payload completo: '{payload}')")
  except (ValueError, IndexError):
    print(f"Não foi possível ler a temperatura de: '{payload}'")
    
client = paho.Client()
client.on_subscribe = on_subscribe
client.on_message = on_message
client.connect('broker.mqttdashboard.com', 1883, keepalive=60)
client.subscribe('encyclopedia/#', qos=1)

client.loop_forever()