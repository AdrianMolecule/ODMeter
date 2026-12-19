#pragma once

#include <Arduino.h>

uint32_t readLight(int times);
void calibrate(uint32_t sampleLux);
String getFormatedTimeSinceStart();
void checkForCommand();
void executeCommand(char *token);
void setbuffer();
void ledon();
void ledoff();
void help();
void instructions();
