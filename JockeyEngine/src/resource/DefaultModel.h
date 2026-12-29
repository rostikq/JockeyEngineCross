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

        inline unsigned int GetBillboardVAO() {
                static unsigned int billboardVAO = 0;
                if (billboardVAO == 0) {
                        float vertices[] = {
                                //      Pos         Uv     Normal
                                -0.5f, -0.5f, 0.0f, 0, 0, 0.0f, 0.0f, 1.0f,
                                0.5f, -0.5f, 0.0f, 1, 0, 0.0f, 0.0f, 1.0f,
                                0.5f,  0.5f, 0.0f, 1, 1, 0.0f, 0.0f, 1.0f,
                                -0.5f,  -0.5f, 0.0f, 0,0, 0.0f, 0.0f, 1.0f,
                                0.5f,  0.5f, 0.0f, 1, 1, 0.0f, 0.0f, 1.0f,
                                -0.5f,  0.5f, 0.0f, 0, 1, 0.0f, 0.0f, 1.0f
                            };

                        glGenVertexArrays(1, &billboardVAO);
                        glBindVertexArray(billboardVAO);

                        unsigned int vbo = 0;
                        glGenBuffers(1, &vbo);
                        glBindBuffer(GL_ARRAY_BUFFER, vbo);
                        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
                        glEnableVertexAttribArray(0);
                        glEnableVertexAttribArray(1);
                        glEnableVertexAttribArray(2);

                        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
                        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
                        glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(5 * sizeof(float)));

                        glBindVertexArray(0);
                }
                return billboardVAO;
        }

        inline unsigned int GetSkyboxVAO() {
                static unsigned int skyboxVAO = 0;
                if (skyboxVAO == 0) {
                        float skyboxVertices[] = {
                                -1.0f,  1.0f, -1.0f,
                                -1.0f, -1.0f, -1.0f,
                                 1.0f, -1.0f, -1.0f,
                                 1.0f, -1.0f, -1.0f,
                                 1.0f,  1.0f, -1.0f,
                                -1.0f,  1.0f, -1.0f,

                                -1.0f, -1.0f,  1.0f,
                                -1.0f, -1.0f, -1.0f,
                                -1.0f,  1.0f, -1.0f,
                                -1.0f,  1.0f, -1.0f,
                                -1.0f,  1.0f,  1.0f,
                                -1.0f, -1.0f,  1.0f,

                                 1.0f, -1.0f, -1.0f,
                                 1.0f, -1.0f,  1.0f,
                                 1.0f,  1.0f,  1.0f,
                                 1.0f,  1.0f,  1.0f,
                                 1.0f,  1.0f, -1.0f,
                                 1.0f, -1.0f, -1.0f,

                                -1.0f, -1.0f,  1.0f,
                                -1.0f,  1.0f,  1.0f,
                                 1.0f,  1.0f,  1.0f,
                                 1.0f,  1.0f,  1.0f,
                                 1.0f, -1.0f,  1.0f,
                                -1.0f, -1.0f,  1.0f,

                                -1.0f,  1.0f, -1.0f,
                                 1.0f,  1.0f, -1.0f,
                                 1.0f,  1.0f,  1.0f,
                                 1.0f,  1.0f,  1.0f,
                                -1.0f,  1.0f,  1.0f,
                                -1.0f,  1.0f, -1.0f,

                                -1.0f, -1.0f, -1.0f,
                                -1.0f, -1.0f,  1.0f,
                                 1.0f, -1.0f, -1.0f,
                                 1.0f, -1.0f, -1.0f,
                                -1.0f, -1.0f,  1.0f,
                                 1.0f, -1.0f,  1.0f
                            };
                        unsigned int skyboxVBO;

                        glGenVertexArrays(1, &skyboxVAO);
                        glBindVertexArray(skyboxVAO);
                        glGenBuffers(1, &skyboxVBO);
                        glBindBuffer(GL_ARRAY_BUFFER, skyboxVBO);
                        glBufferData(GL_ARRAY_BUFFER, sizeof(skyboxVertices), &skyboxVertices, GL_STATIC_DRAW);
                        glEnableVertexAttribArray(0);
                        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
                        glBindVertexArray(0);
                }
                return skyboxVAO;
        }

        inline void LoadDefaultModels() {
                ResourceManager::GetInstance().AddResource("none_model", Model::LoadFromFile("resources/models/none.fbx"));
        }
} // JE