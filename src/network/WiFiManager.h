//
// Created by raftdev on 25/05/26.
//

#ifndef SOURCESTACK_WIFIMANAGER_H
#define SOURCESTACK_WIFIMANAGER_H

#include <WiFiClient.h>


class WiFiManager {
public:
    static bool init();
    static bool update();
    static bool connected();

    static WiFiClient client();
};



#endif //SOURCESTACK_WIFIMANAGER_H
