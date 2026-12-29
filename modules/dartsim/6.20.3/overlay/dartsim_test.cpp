#include <dart/dynamics/FreeJoint.hpp>
#include <dart/dynamics/Skeleton.hpp>
#include <dart/simulation/World.hpp>

int main() {
  auto world = dart::simulation::World::create();
  auto skel = dart::dynamics::Skeleton::create("test");
  skel->createJointAndBodyNodePair<dart::dynamics::FreeJoint>();
  world->addSkeleton(skel);
  world->step();
  Eigen::VectorXd positions;
  skel->getPositions(positions);
  return positions.size() == 6 ? 0 : 1;
}
