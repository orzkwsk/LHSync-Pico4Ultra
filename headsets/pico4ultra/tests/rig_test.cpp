#include "tests/unit/core_rig/rig_checks.h"

using namespace lhsync;
using namespace lhsync::rig_checks;

TEST_CASE("PicoLHSync: recover A9210 head coordinates and intrinsics") {
  CameraRig rig;
  RigTraits traits;
  std::string err;
  REQUIRE_MESSAGE(ParseRig(Fixture("pico4ultra"), rig, traits, &err), err);
  CHECK(rig.model == "PICO 4 Ultra");
  CHECK(rig.codename == "A9210");
  CHECK(traits.exact_time);
  CHECK(traits.dim_dots);
  REQUIRE(rig.Count() == 4);
  for (int i = 0; i < 4; i++) {
    REQUIRE(rig.Used(i));
    const auto &c = rig.cams[i];
    CHECK(c.lens.model == LensModel::PinholeXY);
    CHECK(c.lens.fx == doctest::Approx(250));
    CHECK(c.lens.fy == doctest::Approx(300));
    CHECK(c.lens.p[0] == 0.001);
    CHECK(c.lens.p[1] == -0.002);
    V3 o, d;
    REQUIRE(rig.Ray(i, 320, 240, o, d));
    CHECK(norm(o - V3{-0.03 + 0.02 * i, 0.01, -0.03}) < 1e-10);
    CHECK(norm(d - V3{0, 0, 1}) < 1e-10);
    CHECK(norm(c.R.col(0) - V3{0, 1, 0}) < 1e-10);
    CHECK(norm(c.R.col(1) - V3{-1, 0, 0}) < 1e-10);
  }
}

TEST_CASE("PicoLHSync: reject other devices and invalid camera sets") {
  CameraRig rig;
  RigTraits traits;
  auto rejects = [&](std::string from, std::string to) {
    std::string s = Fixture("pico4ultra");
    REQUIRE(s.find(from) != std::string::npos);
    s.replace(s.find(from), from.size(), to);
    CHECK_FALSE(ParseRig(s, rig, traits, nullptr));
  };
  rejects("A9210", "A8110");
  rejects("\"Id\":0", "\"Id\":1");
  rejects("640,480", "640,481");
  rejects("PinholeXY", "Pinhole");
  rejects("248.55", "0");
  rejects("320,241", "null,241");
}
