//
// Created by raftdev on 24/05/26.
//

#ifndef SOURCESTACK_SYSTEMCORE_H
#define SOURCESTACK_SYSTEMCORE_H

#include "M5Unified.h"

class SystemCore {
public:
    [[noreturn]] static void halt();

    static void serviceLog(String message);
    static void serviceLogStatus(bool success);
    static void warnLog(String message);
};



#endif //SOURCESTACK_SYSTEMCORE_H
