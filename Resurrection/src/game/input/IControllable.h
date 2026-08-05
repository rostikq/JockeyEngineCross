//
// Created by rostikq on 8/1/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once


struct PlayerInput;

class IControllable {
public:
    virtual ~IControllable() = default;

    virtual void UpdateInput(PlayerInput input) = 0;
};
