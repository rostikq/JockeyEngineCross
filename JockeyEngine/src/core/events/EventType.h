//
// Created by rostikq on 7/12/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once

// MANDATORY to REGISTER YOUR event type in EventType in order to prevent dynamic_cast

namespace JE {
    enum class EventType {
        //General and core
        GENERIC_EVENT,
        VIEWPORT_CHANGE_EVENT,
        KEY_CHANGE_EVENT,
        CURSOR_POS_CHANGE_EVENT,
        MOUSE_BUTTON_CHANGE_EVENT,

        //Scene
        POSITION_NEW_EVENT,
        ROTATION_NEW_EVENT,
        SCALE_NEW_EVENT,
        TRANSFORM_MATRIX_CHANGE_EVENT,
    };
} // JE