#ifndef CONFIG_H
#define CONFIG_H

// Wi-Fi
extern const char* WIFI_SSID ;
extern const char* WIFI_PASSWORD ;

// ThingsBoard MQTT
extern const char* TB_SERVER;
extern const int   TB_PORT;
extern const char* TB_TOKEN;

// UART
extern const int UART_RX_PIN;
extern const int UART_TX_PIN;
extern const int UART_BAUD;

#endif