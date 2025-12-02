// Copyright 2009-2025 NTESS. Under the terms
// of Contract DE-NA0003525 with NTESS, the U.S.
// Government retains certain rights in this software.
//
// Copyright (c) 2009-2025, NTESS
// All rights reserved.
//
// Portions are copyright of other developers:
// See the file CONTRIBUTORS.TXT in the top level directory
// of the distribution for more information.
//
// This file is part of the SST software package. For license
// information, see the LICENSE file in the top level directory of the
// distribution.

#ifndef _VFURELU_H
#define _VFURELU_H

#include <sst/elements/golem/vfu/vfu.h>

#include <type_traits>

namespace SST {
namespace Golem {

template <typename T>
class VFUReLU : public VFU {
public:
    SST_ELI_REGISTER_SUBCOMPONENT_DERIVED_API(
        SST::Golem::VFUReLU<T>,
        SST::Golem::VFU,
        TimeConverter *,
        Event::HandlerBase *
    )

    VFUReLU(ComponentId_t id, Params &params, TimeConverter *tc, Event::HandlerBase *handler)
        : VFU(id, params, tc, handler) {
        // Configure selfLink
        selfLink = configureSelfLink(
            "Self", *tc, new Event::Handler2<VFUReLU, &VFUReLU::handleSelfEvent>(this));
        selfLink->setDefaultTimeBase(*latencyTC);

        // Initialize vectors
        inputVectors.resize(numVFUs);
        outputVectors.resize(numVFUs);
        for (uint32_t i = 0; i < numVFUs; i++) {
            inputVectors[i].resize(vfuInputSize, T());
            outputVectors[i].resize(vfuOutputSize, T());
        }
    }

    virtual void beginComputation(uint32_t vfuID) override {
        SimTime_t latency = getVfuLatency(vfuID);
        VfuEvent *ev = new VfuEvent(vfuID);
        selfLink->send(latency, ev);
    }

    virtual void handleSelfEvent(Event *ev) override {
        VfuEvent *aev = static_cast<VfuEvent *>(ev);
        uint32_t vfuID = aev->getVfuID();

        compute(vfuID);

        (*tileHandler)(ev);
    }

    virtual void setVectorItem(int32_t vfuID, int32_t index, double value) override {
        inputVectors[vfuID][index] = static_cast<T>(value);
    }

    virtual void compute(uint32_t vfuID) override {
        auto &inputVector = inputVectors[vfuID];
        auto &outputVector = outputVectors[vfuID];

        // Ensure output vector is correctly sized
        outputVector.resize(vfuOutputSize);

        // Initialize output vector to zero
        std::fill(outputVector.begin(), outputVector.end(), T());

        // Print input vector
        out.verbose(CALL_INFO, 2, 0, "ReLU for VFU %u:\n\n", vfuID);
        for (uint32_t col = 0; col < vfuInputSize; col++) {
            printValue(inputVector[col]);
        }
        out.verbose(CALL_INFO, 2, 0, "\n\n");

        // Perform ReLU operation
        for (uint32_t i = 0; i < vfuInputSize; i++) {
            outputVector[i] = std::max(static_cast<T>(0), inputVector[i]);
            printValue(outputVector[i]);
        }
        out.verbose(CALL_INFO, 2, 0, "\n");
    }

    virtual SimTime_t getVfuLatency(uint32_t vfuID) override { return 1; }

    virtual void *getInputVector(uint32_t vfuID) override {
        return static_cast<void *>(&inputVectors[vfuID]);
    }

    virtual void *getOutputVector(uint32_t vfuID) override {
        return static_cast<void *>(&outputVectors[vfuID]);
    }

protected:
    std::vector<std::vector<T>> inputVectors;
    std::vector<std::vector<T>> outputVectors;

    void printValue(const T &value) {
        if constexpr (std::is_same<T, int8_t>::value) {
            out.verbose(CALL_INFO, 2, 0, "%d ", value);
        } else if constexpr (std::is_same<T, int64_t>::value) {
            out.verbose(CALL_INFO, 2, 0, "%" PRId64 " ", value);
        } else if constexpr (std::is_same<T, float>::value) {
            out.verbose(CALL_INFO, 2, 0, "%f ", value);
        }
    }
};

}  // namespace Golem
}  // namespace SST

#endif /* _VFURELU_H */
