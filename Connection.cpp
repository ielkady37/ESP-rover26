#include "Connection.h"


static Connection* _connInstance = nullptr;

static void _wireReceiveCb(int numBytes) {
  if (_connInstance) {
    _connInstance->_onReceive(numBytes);
  }
}

static void _wireRequestCb() {
  Wire.write(0x00);
}


Connection::Connection(uint8_t address)
  : _address(address),
    _contractReceived(false),
    _pending{},
    _latest{},
    _newData(false),
    _mux(portMUX_INITIALIZER_UNLOCKED) {}


void Connection::begin(int sda, int scl) {
  _connInstance = this;
  Wire.begin(_address);
  Wire.onReceive(_wireReceiveCb);
  Wire.onRequest(_wireRequestCb);
}

bool Connection::hasNewData() {
  if (!_newData) return false;

  taskENTER_CRITICAL(&_mux);
  _latest = _pending;
  _newData = false;
  taskEXIT_CRITICAL(&_mux);

  return true;
}

// Wire callback

void Connection::_onReceive(int numBytes) {
  uint8_t buf[CONN_CONTRACT_SIZE];
  size_t n = 0;

  while (Wire.available() && n < sizeof(buf)) {
    buf[n++] = (uint8_t)Wire.read();
  }
  while (Wire.available()) Wire.read();  // flush any excess

  Serial.printf("[conn] onReceive: %d bytes, first=0x%02X\n", (int)n, n > 0 ? buf[0] : 0);

  if (n == 0) return;

  if (!_contractReceived && n == CONN_CONTRACT_SIZE && buf[0] == CONN_CONTRACT_START) {
    bool ok = _parseContract(buf, n);
    Serial.printf("[conn] contract parse -> %s\n", ok ? "OK" : "FAIL (bad checksum or fields)");
  } else if (_contractReceived && n == CONN_DATA_SIZE && buf[0] == CONN_DATA_START) {
    bool ok = _parseData(buf, n);
    Serial.printf("[conn] data parse -> %s\n", ok ? "OK" : "FAIL (bad checksum)");
  } else {
    Serial.printf("[conn] ignored: contractReceived=%d, n=%d, start=0x%02X\n",
                  (int)_contractReceived, (int)n, buf[0]);
  }
}

uint8_t Connection::_xorChecksum(const uint8_t* buf, size_t len) {
  uint8_t cs = 0;
  for (size_t i = 0; i < len; i++) cs ^= buf[i];
  return cs;
}

bool Connection::_parseContract(const uint8_t* buf, size_t len) {
  uint8_t calc = _xorChecksum(buf, len - 1);
  if (calc != buf[len - 1]) {
    Serial.printf("[conn] contract checksum FAIL: got 0x%02X expected 0x%02X\n", calc, buf[len - 1]);
    return false;
  }

  ContractHeader hdr;
  memcpy(&hdr, buf, sizeof(hdr));

  Serial.printf("[conn] contract hdr: start=0x%02X fields=%d pkt_size=%d\n",
                hdr.start, hdr.field_count, hdr.data_packet_size);

  if (hdr.start != CONN_CONTRACT_START) return false;
  if (hdr.field_count != CONN_FIELD_COUNT) return false;
  if (hdr.data_packet_size != CONN_DATA_SIZE) return false;

  _contractReceived = true;
  return true;
}

bool Connection::_parseData(const uint8_t* buf, size_t len) {
  uint8_t calc = _xorChecksum(buf, len - 1);
  if (calc != buf[len - 1]) {
    Serial.printf("[conn] data checksum FAIL: got 0x%02X expected 0x%02X\n", calc, buf[len - 1]);
    return false;
  }

  size_t offset = 1;

  ActuatorData d;
  d.m1_dir = buf[offset++];
  d.m1_brake = buf[offset++];
  memcpy(&d.m1_speed, buf + offset, sizeof(float));
  offset += sizeof(float);
  d.m2_dir = buf[offset++];
  d.m2_brake = buf[offset++];
  memcpy(&d.m2_speed, buf + offset, sizeof(float));
  offset += sizeof(float);
  d.laser = buf[offset++];
  memcpy(&d.servo, buf + offset, sizeof(float));

  Serial.printf("[conn] data: m1(dir=%d brk=%d spd=%.2f) m2(dir=%d brk=%d spd=%.2f) laser=%d servo=%.1f\n",
                d.m1_dir, d.m1_brake, d.m1_speed,
                d.m2_dir, d.m2_brake, d.m2_speed,
                d.laser, d.servo);

  taskENTER_CRITICAL(&_mux);
  _pending = d;
  _newData = true;
  taskEXIT_CRITICAL(&_mux);

  return true;
}
