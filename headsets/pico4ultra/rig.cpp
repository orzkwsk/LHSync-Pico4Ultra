// PicoLHSync A9210 profiles, including those cached by the standalone APK.
#include <cmath>
#include <string>

#include "core/rig/camera_list.h"
#include "core/rig/registry.h"
#include "core/rig/rig.h"

namespace {

using namespace lhsync;

bool Accepts(const JVal &root) {
  const JVal *kind = root.get("kind"), *dev = root.get("Device");
  const JVal *type = dev ? dev->get("DeviceType") : nullptr;
  return kind && kind->s == "pico" && type && type->s == "A9210";
}

bool Numbers(const JVal *a, size_t count) {
  if (!a || a->t != JVal::Arr || a->a.size() != count) return false;
  for (const auto &v : a->a)
    if (v.t != JVal::Num || !std::isfinite(v.n)) return false;
  return true;
}

bool Parse(const JVal &root, CameraRig &rig, RigTraits &traits, std::string *error) {
  const JVal *cams = root.get("PicoCameraCalibration");
  if (!cams || cams->t != JVal::Arr || cams->a.size() != 4) {
    if (error) *error = "A9210 requires four tracking cameras";
    return false;
  }
  bool seen[4] = {};
  for (const auto &c : cams->a) {
    const JVal *id = c.get("Id"), *size = c.get("ImageSize"), *dist = c.get("Distortion");
    const JVal *projection = c.get("Projection");
    double i = id ? id->num(-1) : -1;
    if (!(i >= 0 && i < 4) || i != (int)i || seen[(int)i] ||
        !Numbers(size, 2) || size->a[0].n != 640 || size->a[1].n != 480 ||
        !Numbers(c.get("DeviceFromCamera"), 16) || !projection || !Numbers(projection->get("Coefficients"), 4) ||
        !dist || !Numbers(dist->get("Coefficients"), 8)) {
      if (error) *error = "invalid A9210 camera id, size, transform or lens parameters";
      return false;
    }
    seen[(int)i] = true;
  }
  if (!ParseCameraList(*cams, rig, error)) return false;

  // The APK has applied config_head.txt. Remove the profile offsets once,
  // then rotate IMU axes (up, left, back) into head axes (right, up, back).
  constexpr M3 head_from_imu{{{0, -1, 0}, {1, 0, 0}, {0, 0, 1}}};
  constexpr V3 offset{-0.02, 0.05, 0.04};
  for (int i = 0; i < 4; i++) {
    RigCamera &c = rig.cams[i];
    if (!c.valid || c.lens.model != LensModel::PinholeXY) {
      if (error) *error = "A9210 requires four PinholeXY cameras";
      return false;
    }
    c.R = head_from_imu * c.R;
    c.t = head_from_imu * (c.t - offset);
    c.lens.fx /= 1 - 0.0058;
    c.lens.fy /= 1 - 0.0058;
    c.lens.cy -= 1;
  }
  rig.model = "PICO 4 Ultra";
  rig.codename = "A9210";
  traits = RigTraits();
  traits.exact_time = true;
  traits.dim_dots = true;
  return true;
}

}  // namespace

extern const lhsync::RigParser kRig_pico4ultra = {"pico4ultra", Accepts, Parse};
