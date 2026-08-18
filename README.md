# STM32 + FreeRTOS + ESP8266 IoT System

An embedded IoT networking project based on **STM32**, **FreeRTOS**, and **ESP8266**.

The system provides a lightweight HTTP WebServer for browser-based LED control, Flash configuration persistence, and a Paho MQTT adaptation layer.

## Features

* STM32 + FreeRTOS multitasking
* ESP8266 Wi-Fi communication through AT commands
* UART2 + DMA data reception
* Custom AT command and Socket abstraction
* Embedded HTTP WebServer
* Browser-based LED control and blink-interval configuration
* Flash configuration persistence
* Paho MQTT client adaptation and publish/subscribe test code
* Multi-connection packet buffering based on ESP8266 link IDs

## System Architecture

```text
Web Browser
    ↓ Wi-Fi / TCP
ESP8266
    ↓ USART2
STM32 + FreeRTOS
    ↓
LED / Flash
```

Software layers:

```text
Application
├── WebServer
└── MQTT Test

Protocol Layer
├── HTTP
└── Paho MQTT

Socket Abstraction
    ↓
ESP8266 AT Layer
    ↓
UART Device Layer
    ↓
STM32 HAL / DMA
```

## Main Runtime Flow

```text
System startup
→ Initialize GPIO / DMA / UART / FreeRTOS
→ Initialize application services
→ Connect ESP8266 to Wi-Fi
→ Start TCP server on port 80
→ Browser sends HTTP request
→ ESP8266 forwards data to STM32
→ AT/Socket layer dispatches received data
→ WebServer parses request
→ LED configuration is updated
→ Configuration is saved to Flash
→ HTTP response is returned to browser
```

## Key Implementation

A browser may open multiple TCP connections and send HTTP data immediately after connection establishment.

To avoid losing packets before `accept()` recognizes the new connection, the ESP8266 receive layer creates the corresponding software Socket when an early `+IPD` packet arrives and caches the payload in the Socket receive queue. The later `accept()` call reuses the same connection according to the ESP8266 link ID.

## Project Structure

```text
Core/
├── Src/
│   ├── main.c
│   ├── freertos.c
│   ├── uart_device.c
│   ├── webserver.c
│   ├── mqttclient_test.c
│   ├── ee_config.c
│   └── stm_flash.c
│
Drivers/
│
Lib/
│
Middlewares/
├── Third_Party/
│   ├── FreeRTOS/
│   ├── socket/
│   └── paho_mqtt/
│
MDK-ARM/
└── freertos_uart.uvprojx
```

## Development Environment

* MCU: STM32F407
* RTOS: FreeRTOS
* Wi-Fi module: ESP8266
* IDE: Keil MDK
* Configuration: STM32CubeMX
* Compiler: ARM Compiler 5

## Configuration

Before running the project, replace the placeholder Wi-Fi credentials:

```c
at_connect_ap("YOUR_WIFI_SSID", "YOUR_WIFI_PASSWORD");
```

For the MQTT test, also configure:

```c
data.username.cstring = "YOUR_MQTT_USERNAME";
data.password.cstring = "YOUR_MQTT_PASSWORD";
```
