#include <IotWebConf.h>
#include "ESP8266mDNS.h"

void web_loop();
void web_init();

void web_handle_root();

String web_get(const char* url);