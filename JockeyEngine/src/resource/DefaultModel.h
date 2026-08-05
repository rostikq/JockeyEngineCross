//
// Created by rostikq on 7/13/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "Model.h"
#include "core/ResourceManager.h"

namespace JE::Default {

        inline unsigned int GetSpriteVAO() {
                static unsigned int spriteVAO = 0;
                if (spriteVAO == 0) {
                        float vertices[] = {
                                -0.5f, -0.5f, 0, 0,
                                0.5f, -0.5f, 1, 0,
                                0.5f,  0.5f, 1, 1,
                                -0.5f,  -0.5f, 0,0,
                                0.5f,  0.5f, 1, 1,
                                -0.5f,  0.5f, 0, 1
                            };

                        glGenVertexArrays(1, &spriteVAO);
                        glBindVertexArray(spriteVAO);

                        unsigned int vbo = 0;
                        glGenBuffers(1, &vbo);
                        glBindBuffer(GL_ARRAY_BUFFER, vbo);
                        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
                        glEnableVertexAttribArray(0);
                        glEnableVertexAttribArray(1);

                        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
                        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));

                        glBindVertexArray(0);
                }
                return spriteVAO;
        }

        inline void LoadDefaultModels() {
                ResourceManager::GetInstance().AddResource("none_model", Model::LoadFromFile("resources/models/none.fbx"));
                ResourceManager::GetInstance().GetResource<Model>("none_model")->Init();
        }
} // JE