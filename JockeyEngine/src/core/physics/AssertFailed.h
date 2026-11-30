//
// Created by rostikq on 8/9/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#ifndef JOCKEYENGINECROSS_ASSERTFAILED_H
#define JOCKEYENGINECROSS_ASSERTFAILED_H
#include <Jolt/Core/Core.h>

#include "core/Logger.h"

namespace JE {
    static bool PhysicsAssertFailed(const char* inExpression, const char* inMessage, const char* inFile, JPH::uint inLine) {
        Logger::Error(inFile, ":", inLine, ": (", inExpression, ") ", (inMessage ? inMessage : ""));

        return true;
    }
}

#endif //JOCKEYENGINECROSS_ASSERTFAILED_H