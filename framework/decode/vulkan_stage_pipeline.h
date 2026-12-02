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

#ifndef GFXRECON_DECODE_VULKAN_STAGE_PIPELINE_H
#define GFXRECON_DECODE_VULKAN_STAGE_PIPELINE_H

#include "decode/vulkan_consumer_stage_base.h"
#include "decode/vulkan_stage_registry.h"
#include "decode/vulkan_stage_spec.h"
#include "util/defines.h"

#include <memory>
#include <span>
#include <string>
#include <vector>

GFXRECON_BEGIN_NAMESPACE(gfxrecon)
GFXRECON_BEGIN_NAMESPACE(decode)

// Owns the stages of one replay and connects them into one chain that ends at the replay consumer:
//
//     decoder -> [stages of the tree, root first] -> replay consumer
//
// Each stage holds a raw pointer to the next consumer, so destroy the pipeline before the replay consumer.
class VulkanStagePipeline
{
  public:
    // Builds the stages of the tree, root first, and ends the chain at replay_consumer. A null tree gives no stages.
    // Each node gives a new stage object, so a stage name that appears twice gives two separate objects.
    //
    // Returns nullptr and logs an error when replay_consumer is null, when a node names a stage that is not in the
    // registry, when a node has more than one next, or when a create function fails. A node with more than one next
    // would send every call to the replay consumer twice.
    static std::unique_ptr<VulkanStagePipeline>
    Build(const StageNode*                    tree,
          VulkanConsumer*                     replay_consumer,
          std::span<const StageRegistryEntry> registry = GetStageRegistry());

    // The consumer to give to the decoder. It is the replay consumer when the tree is null.
    VulkanConsumer* Root() const { return root_; }

    // The chain as text, for the log. For example "isolate_render_pass -> isolate_command_buffer -> replay", or
    // "replay" when the pipeline has no stages.
    std::string Describe() const;

  private:
    struct Stage
    {
        // The registry name of the stage.
        std::string                              name;
        std::unique_ptr<VulkanConsumerStageBase> consumer;
    };

    VulkanStagePipeline() = default;

    // Shared by every stage of the pipeline. It is declared before stages_, so it outlives them.
    SyntheticIdAllocator id_allocator_;

    // In chain order. Each stage sends its calls to the stage after it, and the last one to the replay consumer.
    std::vector<Stage> stages_;
    VulkanConsumer*    root_ = nullptr;
};

GFXRECON_END_NAMESPACE(decode)
GFXRECON_END_NAMESPACE(gfxrecon)

#endif // GFXRECON_DECODE_VULKAN_STAGE_PIPELINE_H
