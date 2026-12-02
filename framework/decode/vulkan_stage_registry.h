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

#ifndef GFXRECON_DECODE_VULKAN_STAGE_REGISTRY_H
#define GFXRECON_DECODE_VULKAN_STAGE_REGISTRY_H

#include "decode/synthetic_id_allocator.h"
#include "decode/vulkan_consumer_stage_base.h"
#include "util/defines.h"

#include "nlohmann/json_fwd.hpp"

#include <memory>
#include <span>
#include <string_view>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

// What a create function gets to set up one stage.
struct StageContext
{
    // The params of the node. Null when the node has none.
    const nlohmann::json& params;

    // The allocator of the pipeline. A stage that adds handles takes their ids from it. It outlives the stage.
    SyntheticIdAllocator& id_allocator;
};

// Returns nullptr when the stage cannot be created.
using CreateStageFunc = std::unique_ptr<VulkanConsumerStageBase> (*)(const StageContext& context);

struct StageRegistryEntry
{
    // The name that a stage tree uses. It has only the characters a-z, 0-9, and _.
    const char* name;

    // One line for the usage text, that says what the stage does to the calls.
    const char* description;

    CreateStageFunc create;
};

// Every stage that a stage tree can name. Stages do not register themselves through static objects, because the
// linker drops the object files of a static library that nothing references, and the stage would silently
// disappear from the build.
std::span<const StageRegistryEntry> GetStageRegistry();

// Returns nullptr when no entry of the registry has the name.
const StageRegistryEntry* FindStage(std::span<const StageRegistryEntry> registry, std::string_view name);

// Looks the name up in GetStageRegistry().
const StageRegistryEntry* FindStage(std::string_view name);

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_DECODE_VULKAN_STAGE_REGISTRY_H
