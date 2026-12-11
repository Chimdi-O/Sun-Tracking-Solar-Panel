
/*

// transmission.h - Bluetooth LE data link for the tracker. See transmission.cpp.
#pragma once

#include <math.h>
#include <stdint.h>

// Power channels carried in a packet.
enum Channel { TRK, FIX, ARD, NCH };

// One reading, filled in by the caller and handed to Transmission::update().
// Anything the caller does not have stays NAN (or -1 for the sun angle).
struct Packet {
  int16_t sun = -1;                    // sun angle, as Chimdi's code has it
  float mw[NCH] = {NAN, NAN, NAN};     // power per channel (mW): trk, fix, ard
  float volts = NAN;                   // supply voltage (V)
};

class Transmission {
 public:
  Transmission();
  // Starts the minute store and the Bluetooth link. false = no memory for the store.
  bool begin(const char* name);
  // Call with every new reading. Returns 1 if a phone is connected, else 0.
  int update(const Packet& packet);
  bool connected();
};

*/