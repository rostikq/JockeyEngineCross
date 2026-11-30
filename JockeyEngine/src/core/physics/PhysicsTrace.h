//
// Created by rostikq on 8/9/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include <cstdarg>
#include <cstdio>

#include "core/Logger.h"

namespace JE {
    static void PhysicsTrace(const char* inFmt, ...) {
        va_list list;
        va_start(list, inFmt);
        char buffer[1024];
        vsnprintf(buffer, 1024, inFmt, list);
        va_end(list);

        Logger::Info("[PhysicsTrace] ", buffer);
    }
} // JE