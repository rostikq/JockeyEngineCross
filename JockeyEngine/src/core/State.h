//
// Created by rostikq on 6/7/2026.
//

#ifndef JOCKEYENGINECROSS_STATE_H
#define JOCKEYENGINECROSS_STATE_H
#include "JEngineDLL.h"

namespace JE {
    class Engine;

    class JE_API State {
    protected:
        Engine& m_engine;
        bool m_initialized = false;
    public:
        State(Engine& engine) : m_engine(engine) {}
        virtual ~State() = default;

        virtual void Initialize() {
            m_initialized = true;
        }
        virtual void Update(double deltaTime) = 0 ;
        virtual void Render() = 0;

        bool IsInitialized() const { return m_initialized; }
    };
} // JE

#endif //JOCKEYENGINECROSS_STATE_H