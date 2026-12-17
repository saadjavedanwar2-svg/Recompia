// SPDX-License-Identifier: GPL-3.0-or-later
// Bigger bag (pkp_inf_bag.cpp): bag stacks up to [pkp] bag_max_stack (at most 255, a slot's count is a byte) and every one of the bag's
// 120 slots open ([pkp] bag_all_slots). [pkp] infinite_bag switches both. Offline only: the game's own values during Link Play.
#pragma once
#include "core/pkp_feature.h"

namespace nxrt::games::pkp {

extern const Feature kInfBagFeature;

}  // namespace nxrt::games::pkp
