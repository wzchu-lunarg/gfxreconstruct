/*
** Copyright (c) 2026 LunarG, Inc.
**
** Permission is hereby granted, free of charge, to any person obtaining a
** copy of this software and associated documentation files (the "Software"),
** to deal in the Software without restriction, including without limitation
** the rights to use, copy, modify, merge, publish, distribute, sublicense,
** and/or sell copies of the Software, and to permit persons to whom the
** Software is furnished to do so, subject to the following conditions:
**
** The above copyright notice and this permission notice shall be included in
** all copies or substantial portions of the Software.
**
** THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
** IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
** FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
** AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
** LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
** FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
** DEALINGS IN THE SOFTWARE.
*/

#ifndef GFXRECON_DECODE_SYNTHETIC_ID_ALLOCATOR_H
#define GFXRECON_DECODE_SYNTHETIC_ID_ALLOCATOR_H

#include "format/format.h"
#include "util/defines.h"

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

// Hands out the ids of the handles that stages add to the capture, such as the command buffers that
// VulkanStageIsolateRenderPass allocates. All the stages of a pipeline take their ids from one allocator, so two
// stages, or two copies of one stage, never hand out the same id.
//
// The allocator is not thread-safe. The stages of a pipeline run on the thread that decodes the capture.
class SyntheticIdAllocator
{
  public:
    // Synthetic ids set the top bit. Capture ids count up from 1 and never reach it, so the two never collide.
    static constexpr format::HandleId kSyntheticBit = 1ull << 63;

    static constexpr bool IsSynthetic(format::HandleId id) { return (id & kSyntheticBit) != 0; }

    // Returns a new synthetic id.
    format::HandleId Allocate() { return kSyntheticBit | next_id_++; }

  private:
    format::HandleId next_id_ = 0;
};

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_DECODE_SYNTHETIC_ID_ALLOCATOR_H
