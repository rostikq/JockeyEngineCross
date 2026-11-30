//
// Created by rostikq on 6/9/2026.
//

#ifndef JOCKEYENGINECROSS_VECTOR_H
#define JOCKEYENGINECROSS_VECTOR_H
#include "glm/fwd.hpp"
#include "glm/vec2.hpp"
#include "glm/vec3.hpp"
#include "glm/gtx/quaternion.hpp"
#include <glm/glm.hpp>
#include <glm/gtx/norm.hpp>

using Vector2 = glm::vec2;
using Vector3 = glm::vec3;
using Vector4 = glm::vec4;
using Matrix4x4 = glm::mat4;
using Quaternion = glm::quat;

#define SqrLength(vec) glm::length2(vec)

#endif //JOCKEYENGINECROSS_VECTOR_H