#pragma once
#include <EspNow.h>

typedef struct __attribute__((__packed__)) {
  bool state;
} dataStruct;

dataStruct sendStruct; // for send
dataStruct recvStruct; // for receive

void OnDataSent(const uint8_t* macAddr, esp_now_send_status_t status);
void OnDataRecv(const uint8_t* macAddr, const uint8_t* data, int len);
