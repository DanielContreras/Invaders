#ifndef TRANSFORM_H_
#define TRANSFORM_H_

#include <Eigen/Eigen>

struct Transform {
  Eigen::Vector3f position;
  Eigen::Vector3f rotation;
  Eigen::Vector3f scale;
};

#endif // TRANSFORM_H_
