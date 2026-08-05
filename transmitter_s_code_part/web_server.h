#ifndef WEB_SERVER_H
#define WEB_SERVER_H

void initWebServer();

void handleWebServer();
extern String savedName;
extern String savedType;
extern String savedMessage;
extern int savedPeople;

extern bool dataReady;
#endif
