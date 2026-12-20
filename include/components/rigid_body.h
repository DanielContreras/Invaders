#ifndef RIGID_BODY_H_
#define RIGID_BODY_H_

#include <Eigen/Eigen>

struct RigidBody {
  Eigen::Vector3f velocity;
  Eigen::Vector3f acceleration;
};

#endif // RIGID_BODY_H_
