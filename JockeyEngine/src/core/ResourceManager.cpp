//
// Created by rostikq on 6/7/2026.
//

#include "ResourceManager.h"

JE::ResourceManager &JE::ResourceManager::GetInstance() {
    static ResourceManager instance;
    return instance;
}


JE::ResourceManager::ResourceManager() {
    std::cout << "ResourceManager initialized" << std::endl;
}

JE::ResourceManager::~ResourceManager() {
    std::cout << "ResourceManager destroyed" << std::endl;
}
