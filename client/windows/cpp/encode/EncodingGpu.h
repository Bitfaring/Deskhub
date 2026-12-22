#pragma once
#include "gpu/GpuSelect.h"

bool ChooseEncodingGpu(GpuChoice& out);
bool OpenSameGpu(const GpuChoice& chosen, GpuChoice& out);
