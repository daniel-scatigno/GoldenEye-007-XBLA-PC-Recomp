// ge_true_sight.cpp
//
// Mods > True Line of Sight. A guard sees Bond, and may shoot him, only when a
// straight walk over the level's floor tiles leads from the guard to the tile
// Bond is on (sub_82112020, N64 stanTestLineUnobstructed). Where the floor does
// not join up (an open stair, a balcony, a tower) he cannot, though nothing is
// in the way. Perfect Dark tests the line itself; so does this:
//  - sub_82122E28 (chrCanSeeBond) and sub_8212C908 (is the shot clear, from the
//    gun) say no: the line is traced in 3D and may turn that into a yes;
//  - a guard's bullet (sub_8212D5F0) that ends where the floor does goes on to
//    what it really hits, or it would never reach Bond.
// The line is traced against the level's own collision mesh, as the player's
// bullets are (sub_8209BED8), and against the doors, objects and guards the
// game's walk would stop at: their outline (sub_820CDF80) from bottom to top.
// How far guards see, where they look and how well they aim is not changed.
// Single player only.

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <unordered_map>

#include "ge_coop.h"  // GuestFrame
#include "ge_init.h"  // PPCContext + generated function decls

#include <rex/cvar.h>
#include <rex/hook.h>
#include <rex/logging/api.h>
#include <rex/runtime.h>

REXCVAR_DEFINE_BOOL(ge_mod_true_sight, false, "Mods",
                    "Single player: guards see and shoot Bond whenever nothing is in the way, also across "
                    "open stairs and from balconies");

namespace {
inline uint32_t LD32(const uint8_t* b, uint32_t ga) {
  uint32_t v; std::memcpy(&v, b + ga, 4); return __builtin_bswap32(v);
}
inline void ST32(uint8_t* b, uint32_t ga, uint32_t val) {
  const uint32_t v = __builtin_bswap32(val); std::memcpy(b + ga, &v, 4);
}
inline float LDF(const uint8_t* b, uint32_t ga) {
  const uint32_t v = LD32(b, ga); float f; std::memcpy(&f, &v, 4); return f;
}
inline void STF(uint8_t* b, uint32_t ga, float f) {
  uint32_t v; std::memcpy(&v, &f, 4); ST32(b, ga, v);
}

constexpr uint32_t kPlayers = 0x82F1FA98u;      // four player pointers
constexpr uint32_t kNetGame = 0x8307C894u;
constexpr uint32_t kOldGraphics = 0x82F0DF11u;  // byte: each graphics mode has its own collision mesh
constexpr uint32_t kTraceUnit = 0x82000F40u;    // f32: times sub_821130E0(), one trace unit in world units
constexpr uint32_t kPropList = 0x82F3038Cu;     // props in play, the next at +40
constexpr uint32_t kLevelTime = 0x82F1E718u;    // frames, as the guards' own notes use it
constexpr uint32_t kWalkProp = 0x82F65314u;     // what the last floor walk stopped at (0 = the floor's edge)
constexpr uint32_t kWalkPart = 0x82F65318u;     // f32: how much of the way it got
constexpr uint32_t kSightStops = 283;           // what stops sight: the game's own flags for it
constexpr uint32_t kBulletStops = 27;           // ... and for a guard's bullet
constexpr uint32_t kGuardBulletWalk = 0x8212D958u;  // the walk of sub_8212D5F0 that is the bullet

struct Vec { float x, y, z; };
Vec LoadVec(const uint8_t* base, uint32_t at) { return {LDF(base, at), LDF(base, at + 4), LDF(base, at + 8)}; }

bool Solo(const uint8_t* base) {
  int players = 0;
  for (uint32_t i = 0; i < 4; ++i) players += LD32(base, kPlayers + i * 4u) != 0;
  return players == 1 && LD32(base, kNetGame) == 0;
}
bool Active(const uint8_t* base) { return REXCVAR_GET(ge_mod_true_sight) && Solo(base); }

// How much of the way from a to b (0-1) is clear of the level's walls and
// floors; 1 = all of it, below 0 = there is no mesh to ask.
float LevelClear(PPCContext& ctx, uint8_t* base, const Vec& a, const Vec& b) {
  ge::coop::GuestFrame frame(ctx);
  sub_821130E0(ctx, base);
  const float unit = static_cast<float>(ctx.f1.f64) * LDF(base, kTraceUnit);
  ctx.r3.u64 = base[kOldGraphics];
  sub_821131A8(ctx, base);
  const uint32_t mesh = ctx.r3.u32;
  if (mesh == 0 || !(unit > 0.0f)) return -1.0f;
  const uint32_t from = frame.args, to = from + 16, hit = from + 32, normal = from + 48, kind = from + 64;
  STF(base, from, a.x / unit), STF(base, from + 4, a.y / unit), STF(base, from + 8, a.z / unit);
  STF(base, to, b.x / unit), STF(base, to + 4, b.y / unit), STF(base, to + 8, b.z / unit);
  ctx.r3.u64 = mesh;
  ctx.r4.u64 = from;
  ctx.r5.u64 = to;
  ctx.r6.u64 = hit;
  ctx.r7.u64 = normal;
  ctx.r8.u64 = 0;
  ctx.r9.u64 = 0;
  ctx.r10.u64 = kind;
  sub_8209BED8(ctx, base);
  if ((ctx.r3.u32 & 0xFFu) == 0) return 1.0f;
  const Vec h = LoadVec(base, hit);
  const float dx = b.x - a.x, dy = b.y - a.y, dz = b.z - a.z;
  const float all = dx * dx + dy * dy + dz * dz;
  if (all <= 0.0f) return 1.0f;
  return std::clamp(((h.x * unit - a.x) * dx + (h.y * unit - a.y) * dy + (h.z * unit - a.z) * dz) / all, 0.0f, 1.0f);
}

// The first prop on the way from a to b that the game's walk with these flags
// would stop at; `part` = how far along (unchanged when none is nearer).
uint32_t PropOnTheWay(PPCContext& ctx, uint8_t* base, const Vec& a, const Vec& b, uint32_t stops, uint32_t skip1,
                      uint32_t skip2, float& part) {
  constexpr float kReach = 600.0f;  // no outline reaches further from its prop's place
  const float dx = b.x - a.x, dy = b.y - a.y, dz = b.z - a.z;
  const float across = dx * dx + dz * dz;
  uint32_t found = 0;
  ge::coop::GuestFrame frame(ctx);
  uint32_t prop = LD32(base, kPropList);
  for (int n = 0; prop != 0 && n < 3000; ++n, prop = LD32(base, prop + 40u)) {
    if (prop == skip1 || prop == skip2 || LD32(base, prop + 8u) == 0) continue;
    const float px = LDF(base, prop + 12u) - a.x, pz = LDF(base, prop + 20u) - a.z;
    const float near = across > 0.0f ? std::clamp((px * dx + pz * dz) / across, 0.0f, part) : 0.0f;
    const float ox = px - near * dx, oz = pz - near * dz;
    if (ox * ox + oz * oz > kReach * kReach) continue;
    ctx.r3.u64 = prop;
    ctx.r4.u64 = stops;
    sub_820CE830(ctx, base);
    if (ctx.r3.u32 == 0) continue;
    const uint32_t args = frame.args;
    ctx.r3.u64 = prop;
    ctx.r4.u64 = args;        // -> its corners (x, z)
    ctx.r5.u64 = args + 4u;   // -> how many
    ctx.r6.u64 = args + 8u;   // -> top
    ctx.r7.u64 = args + 12u;  // -> bottom
    sub_820CDF80(ctx, base);
    const uint32_t corners = LD32(base, args), count = LD32(base, args + 4u);
    if (corners == 0 || count < 2 || count > 64) continue;
    const float top = LDF(base, args + 8u), bottom = LDF(base, args + 12u);
    // Where the line, seen from above, is over the outline: first to last.
    float in = 2.0f, out = -1.0f;
    bool inside_a = false, inside_b = false;
    for (uint32_t i = 0, j = count - 1; i < count; j = i++) {
      const float x1 = LDF(base, corners + j * 8u) - a.x, z1 = LDF(base, corners + j * 8u + 4u) - a.z;
      const float x2 = LDF(base, corners + i * 8u) - a.x, z2 = LDF(base, corners + i * 8u + 4u) - a.z;
      const float ex = x2 - x1, ez = z2 - z1;
      if ((z1 > 0.0f) != (z2 > 0.0f) && 0.0f < x1 - z1 * ex / ez) inside_a = !inside_a;
      if ((z1 > dz) != (z2 > dz) && dx < x1 + (dz - z1) * ex / ez) inside_b = !inside_b;
      const float cross = dx * ez - dz * ex;
      if (cross == 0.0f) continue;
      const float along = (x1 * ez - z1 * ex) / cross, edge = (x1 * dz - z1 * dx) / cross;
      if (along < 0.0f || along > 1.0f || edge < 0.0f || edge > 1.0f) continue;
      in = std::min(in, along);
      out = std::max(out, along);
    }
    if (inside_a) in = 0.0f, out = std::max(out, 0.0f);
    if (inside_b) in = std::min(in, 1.0f), out = 1.0f;
    if (out < in) continue;
    // ... and of that, where it is between bottom and top.
    if (dy != 0.0f) {
      const float t1 = (bottom - a.y) / dy, t2 = (top - a.y) / dy;
      in = std::max(in, std::min(t1, t2));
      out = std::min(out, std::max(t1, t2));
    } else if (a.y < bottom || a.y > top) {
      continue;
    }
    if (out < in || in >= part) continue;
    part = in;
    found = prop;
  }
  return found;
}

bool ClearTo(PPCContext& ctx, uint8_t* base, const Vec& a, const Vec& b, uint32_t guard, uint32_t bond) {
  if (LevelClear(ctx, base, a, b) < 1.0f) return false;
  float part = 1.0f;
  return PropOnTheWay(ctx, base, a, b, kSightStops, guard, bond, part) == 0;
}

uint32_t BondProp(PPCContext& ctx, uint8_t* base) {
  ge::coop::GuestFrame frame(ctx);
  sub_820B3C98(ctx, base);
  return ctx.r3.u32;
}
bool BondCanBeSeen(PPCContext& ctx, uint8_t* base) {
  ge::coop::GuestFrame frame(ctx);
  sub_820B3D78(ctx, base);
  return ctx.r3.u32 != 0;
}

void Note(const uint8_t* base, uint32_t chr, const char* what, const Vec& a, const Vec& b) {
  static std::unordered_map<uint32_t, uint32_t> last;  // one line of each kind a guard every ten seconds
  const uint32_t now = LD32(base, kLevelTime);
  const uint32_t key = chr + (what[0] == 's');
  const auto it = last.find(key);
  if (it != last.end() && now >= it->second && now - it->second < 600u) return;
  if (last.size() > 1000) last.clear();
  last[key] = now;
  REXKRNL_INFO("GESIGHT guard {} {} Bond off the floor's path, {:.0f} away, {:.0f} up",
               static_cast<int16_t>(LD32(base, chr) >> 16), what, std::hypot(b.x - a.x, b.z - a.z), b.y - a.y);
}
}  // namespace

// chrCanSeeBond: r3 chr -> r3.
extern "C" REX_FUNC(sub_82122E28) {
  const uint32_t chr = ctx.r3.u32;
  __imp__sub_82122E28(ctx, base);
  if (ctx.r3.u32 != 0 || !Active(base) || !BondCanBeSeen(ctx, base)) return;
  const uint32_t prop = LD32(base, chr + 24u), bond = BondProp(ctx, base);
  if (prop == 0 || bond == 0) return;
  // Eye to eye: he sees Bond where Bond could see him. +172 the floor under
  // him, +40 his height; Bond's prop is at his eyes.
  const Vec eye = {LDF(base, prop + 12u), LDF(base, chr + 172u) + LDF(base, chr + 40u) * 0.9f, LDF(base, prop + 20u)};
  const Vec to = LoadVec(base, bond + 12u);
  if (!ClearTo(ctx, base, eye, to, prop, bond)) return;
  ST32(base, chr + 232u, LD32(base, kLevelTime));  // when he last saw Bond
  Note(base, chr, "sees", eye, to);
  ctx.r3.u64 = 1;
}

// Is the shot clear: r3 chr, r4 where the gun is -> r3.
extern "C" REX_FUNC(sub_8212C908) {
  const uint32_t chr = ctx.r3.u32, gun = ctx.r4.u32;
  __imp__sub_8212C908(ctx, base);
  if (ctx.r3.u32 != 0 || !Active(base) || !BondCanBeSeen(ctx, base)) return;
  const uint32_t target = base[chr + 7u] == 8 ? LD32(base, chr + 76u) : 1u;
  if (!(target & 1u)) return;  // not at Bond
  const uint32_t prop = LD32(base, chr + 24u), bond = BondProp(ctx, base);
  if (prop == 0 || bond == 0) return;
  const Vec from = LoadVec(base, gun);
  Vec to = LoadVec(base, bond + 12u);
  if (!ClearTo(ctx, base, from, to, prop, bond)) {  // his head, or else his chest
    to.y -= 50.0f;
    if (!ClearTo(ctx, base, from, to, prop, bond)) return;
  }
  ST32(base, chr + 232u, LD32(base, kLevelTime));
  Note(base, chr, "can hit", from, to);
  ctx.r3.u64 = 1;
}

// A walk over the floor: f1, f2 from x, z; f3, f4 to x, z; f5, f7 the heights.
// Only a guard's bullet that stopped at the floor's edge matters here: when
// that is no wall it flies on, and its end (r1+112 of sub_8212D5F0, 12 below
// the tile r3 points at) is put where it really stops.
extern "C" REX_FUNC(sub_82112020) {
  if (static_cast<uint32_t>(ctx.lr) != kGuardBulletWalk || !Active(base)) {
    __imp__sub_82112020(ctx, base);
    return;
  }
  const uint32_t tile = ctx.r3.u32;
  const auto f = [](const PPCRegister& r) { return static_cast<float>(r.f64); };
  const Vec a = {f(ctx.f1), f(ctx.f5), f(ctx.f2)}, b = {f(ctx.f3), f(ctx.f7), f(ctx.f4)};
  __imp__sub_82112020(ctx, base);
  if (ctx.r3.u32 != 0 || LD32(base, kWalkProp) != 0) return;
  float part = LevelClear(ctx, base, a, b);
  if (part < 0.0f) return;
  const float length = std::sqrt((b.x - a.x) * (b.x - a.x) + (b.y - a.y) * (b.y - a.y) + (b.z - a.z) * (b.z - a.z));
  const float walked = LDF(base, kWalkPart);
  const uint32_t prop = PropOnTheWay(ctx, base, a, b, kBulletStops, 0, 0, part);
  if ((part - walked) * length < 50.0f) return;  // a wall at the floor's edge: as the game has it
  ST32(base, kWalkProp, prop);
  STF(base, tile - 12u, a.x + (b.x - a.x) * part);
  STF(base, tile - 8u, a.y + (b.y - a.y) * part);
  STF(base, tile - 4u, a.z + (b.z - a.z) * part);
  ctx.r3.u64 = 1;
}
