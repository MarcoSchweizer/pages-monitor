#pragma once
#include <Arduino.h>
#include <vector>

struct Departure {
  String line;
  String destination;
  String stationCode;
  int minutesUntil;
  bool isRealtime;
};

class KvvClient {
public:
  void fetchDepartures(std::vector<Departure>& outDepartures);

private:
  time_t parseIsoTime(const char* isoStr);
};