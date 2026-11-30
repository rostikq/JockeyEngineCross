//
// Created by rostikq on 8/1/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once

#include <misc/Vector.h>


struct PlayerInput {
public:
    Vector3 moveInput;
    Vector2 mouseInput;
    bool spacePressed;
    bool primaryActionPressed;
    bool secondaryActionPressed;
};