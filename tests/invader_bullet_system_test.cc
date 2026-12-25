#include <catch2/catch_test_macros.hpp>

#include "components/invader.h"
#include "components/invader_bullet.h"
#include "core/coordinator.h"
#include "systems/invader_bullet_system.h"

using namespace invaders;

TEST_CASE("destroy_all destroys every invader bullet and nothing else", "[invader_bullet]") {
  Coordinator coordinator;
  coordinator.register_component<Invader>();
  coordinator.register_component<InvaderBullet>();
  auto& system =
    coordinator.register_system<InvaderBulletSystem>(coordinator.make_signature<InvaderBullet>());

  const Entity invader = coordinator.create_entity();
  coordinator.add_component(invader, Invader{});
  for (int i = 0; i < 3; ++i) {
    coordinator.add_component(coordinator.create_entity(), InvaderBullet{});
  }
  REQUIRE(system.entities_.size() == 3);

  system.destroy_all(coordinator);

  REQUIRE(system.entities_.empty());
  REQUIRE(coordinator.has_component<Invader>(invader));
}
