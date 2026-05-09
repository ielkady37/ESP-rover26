#pragma once
#include <Arduino.h>
#include <Wire.h>

#define CONN_I2C_ADDRESS 0x10  // 7-bit slave address

#define CONN_CONTRACT_START 0xBC  // first byte of a contract packet
#define CONN_DATA_START 0xBB      // first byte of an actuator data packet

#define CONN_CONTRACT_SIZE 109  // total bytes including checksum
#define CONN_DATA_SIZE 19       // total bytes including checksum

#define CONN_FIELD_NAME_LEN 12
#define CONN_FIELD_COUNT 8

#pragma pack(push, 1)

struct ContractHeader {
  uint8_t start;              // 0xBC
  uint8_t field_count;        // expected: CONN_FIELD_COUNT
  uint16_t data_packet_size;  // expected: CONN_DATA_SIZE
};

struct ContractField {
  char name[CONN_FIELD_NAME_LEN];
  uint8_t bit_width;  // 8 = uint8, 32 = float
};

struct ActuatorData {
  uint8_t m1_dir;    // 0 = forward, 1 = reverse
  uint8_t m1_brake;  // 0 = coast,   1 = brake
  float m1_speed;    // 0.0 – 1.0
  uint8_t m2_dir;
  uint8_t m2_brake;
  float m2_speed;
  uint8_t laser;  // 0 = off, 1 = on
  float servo;    // degrees
};

#pragma pack(pop)


class Connection {
public:
  explicit Connection(uint8_t address = CONN_I2C_ADDRESS);

  void begin(int sda = 21, int scl = 22);

  bool contractReceived() const {
    return _contractReceived;
  }

  bool hasNewData();

  ActuatorData getData() const {
    return _latest;
  }

  void _onReceive(int numBytes);

private:
  uint8_t _address;
  bool _contractReceived;

  ActuatorData _pending;
  ActuatorData _latest;
  volatile bool _newData;
  portMUX_TYPE _mux;

  static uint8_t _xorChecksum(const uint8_t* buf, size_t len);
  bool _parseContract(const uint8_t* buf, size_t len);
  bool _parseData(const uint8_t* buf, size_t len);
};
