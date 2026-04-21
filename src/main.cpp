#include <Arduino.h>
#include <HardwareSerial.h>

// HardwareSerial Serial2(2);  // Use UART2 (TX=17, RX=16 if needed)


#include "sbus.h"

// struct SbusData data;

/* SBUS object, reading SBUS */
bfs::SbusRx sbus_rx(&Serial2,16,17,true);
/* SBUS object, writing SBUS */
bfs::SbusTx sbus_tx(&Serial2,16,17,true);
/* SBUS data */
bfs::SbusData data;

void setup() {
  /* Serial to display data */
  Serial.begin(115200);
  while (!Serial) {}
  /* Begin the SBUS communication */
  sbus_rx.Begin();
  sbus_tx.Begin();
}

void loop () {
  
  data.ch[0] = 1000;  // Set channel 1 to 1000
  data.ch[1] = 1500;  // Set channel 2 to 1500
  data.ch[2] = 2000;  // Set channel 3 to 2000 
  data.ch[3] = 1500;  // Set channel 4 to 1500  

  /* Set the SBUS TX data to the received data */
  sbus_tx.data(data);
  /* Write the data to the servos */
  sbus_tx.Write();
  
}
