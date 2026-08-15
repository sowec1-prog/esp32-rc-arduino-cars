#ifndef WEBSERVERHANDLER_H
#define WEBSERVERHANDLER_H

#include <Arduino.h>
#include <WebServer.h>
#include "Motors.h"

void setupServer(WebServer &server, CarMotors &motors);

#endif