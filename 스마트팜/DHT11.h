// dht11.h
#ifndef DHT11_H_
#define DHT11_H_

#define DHT11_PIN  PD6    // DHT11 데이터 핀

typedef struct {
	uint8_t temperature;
	uint8_t humidity;
} DHT11_DATA;

void DHT11_init(void);
uint8_t DHT11_read(DHT11_DATA* data);

#endif