#include <Arduino.h>

constexpr uint8_t GREEN_LED  = 2;
constexpr uint8_t YELLOW_LED = 17;
constexpr uint8_t RED_LED    = 18;

constexpr uint32_t GREEN_TIME        = 7000;
constexpr uint32_t GREEN_BLINK_TIME  = 3000;
constexpr uint32_t YELLOW_TIME       = 3000;
constexpr uint32_t RED_TIME          = 7000;
constexpr uint32_t RED_YELLOW_TIME   = 2000;
constexpr uint32_t BLINK_INTERVAL    = 500;

typedef enum
{
  SIGNAL_GREEN = 0,
  SIGNAL_GREEN_BLINK,
  SIGNAL_YELLOW,
  SIGNAL_RED,
  SIGNAL_RED_YELLOW,
  SIGNAL_YELLOW_BLINK
} trafficSignal;

typedef struct
{
  trafficSignal currentSignal;
  uint32_t lastChange;
  uint32_t lastBlink;
  bool blinkOn;
} signalManager;

signalManager manager;

void setLeds(bool red, bool yellow, bool green);
uint32_t signalDuration(trafficSignal s);
trafficSignal nextSignal(trafficSignal s);
void enterSignal(trafficSignal s);
bool checkChangeTime();
bool checkBlinkTime();
void manageSignal();

void setup()
{
  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  Serial.begin(115200);

  enterSignal(SIGNAL_RED);
}

void loop()
{
  manageSignal();
}

void setLeds(bool red, bool yellow, bool green)
{
  digitalWrite(RED_LED, red ? HIGH : LOW);
  digitalWrite(YELLOW_LED, yellow ? HIGH : LOW);
  digitalWrite(GREEN_LED, green ? HIGH : LOW);
}

uint32_t signalDuration(trafficSignal s)
{
  switch (s)
  {
  case SIGNAL_GREEN:       return GREEN_TIME;
  case SIGNAL_GREEN_BLINK: return GREEN_BLINK_TIME;
  case SIGNAL_YELLOW:      return YELLOW_TIME;
  case SIGNAL_RED:         return RED_TIME;
  case SIGNAL_RED_YELLOW:  return RED_YELLOW_TIME;
  default:                 return 0;
  }
}

trafficSignal nextSignal(trafficSignal s)
{
  switch (s)
  {
  case SIGNAL_GREEN:       return SIGNAL_GREEN_BLINK;
  case SIGNAL_GREEN_BLINK: return SIGNAL_YELLOW;
  case SIGNAL_YELLOW:      return SIGNAL_RED;
  case SIGNAL_RED:         return SIGNAL_RED_YELLOW;
  case SIGNAL_RED_YELLOW:  return SIGNAL_GREEN;
  default:                 return SIGNAL_RED;
  }
}

void enterSignal(trafficSignal s)
{
  manager.currentSignal = s;
  manager.lastChange = millis();
  manager.lastBlink = manager.lastChange;
  manager.blinkOn = true;

  switch (s)
  {
  case SIGNAL_GREEN:
  case SIGNAL_GREEN_BLINK:  setLeds(false, false, true);  break;
  case SIGNAL_YELLOW:
  case SIGNAL_YELLOW_BLINK: setLeds(false, true, false);  break;
  case SIGNAL_RED:          setLeds(true, false, false);  break;
  case SIGNAL_RED_YELLOW:   setLeds(true, true, false);   break;
  }
}

bool checkChangeTime()
{
  return millis() - manager.lastChange >= signalDuration(manager.currentSignal);
}

bool checkBlinkTime()
{
  return millis() - manager.lastBlink >= BLINK_INTERVAL;
}

void manageSignal()
{
  if (manager.currentSignal == SIGNAL_YELLOW_BLINK)
  {
    if (checkBlinkTime())
    {
      manager.lastBlink = millis();
      manager.blinkOn = !manager.blinkOn;
      setLeds(false, manager.blinkOn, false);
    }
    return;
  }

  if (checkChangeTime())
  {
    enterSignal(nextSignal(manager.currentSignal));
    return;
  }

  if (manager.currentSignal == SIGNAL_GREEN_BLINK && checkBlinkTime())
  {
    manager.lastBlink = millis();
    manager.blinkOn = !manager.blinkOn;
    setLeds(false, false, manager.blinkOn);
  }
}