#pragma once
#include "pet_types.h"

namespace desktop_cat {

void LoadCatSprite(PetState& pet);
void ReleaseCatSprite(PetState& pet);
void RenderFrame(HWND hwnd, const PetState& pet);

} // namespace desktop_cat