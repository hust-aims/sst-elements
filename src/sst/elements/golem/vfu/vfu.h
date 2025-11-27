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

#ifndef _VFU_H
#define _VFU_H

#include <sst/core/component.h>
#include <sst/core/event.h>
#include <sst/core/link.h>
#include <sst/core/output.h>
#include <sst/core/subcomponent.h>
#include <sst/core/timeConverter.h>

#include <vector>

namespace SST {
namespace Golem {

class ArrayEvent : public SST::Event {
public:
    ArrayEvent() {}  // For serialization only
    ArrayEvent(uint32_t array) : SST::Event(), arrayID(array) {}

    uint32_t getArrayID() { return arrayID; };

protected:
    uint32_t arrayID;

    void serialize_order(SST::Core::Serialization::serializer &ser) override {
        Event::serialize_order(ser);
        SST_SER(arrayID);
    }
    ImplementSerializable(SST::Golem::ArrayEvent);
};

class VFU : public SST::SubComponent {
public:
    SST_ELI_REGISTER_SUBCOMPONENT_API(
        SST::Golem::VFU,
        TimeConverter *,
        Event::HandlerBase *
    )

    SST_ELI_DOCUMENT_PARAMS(
        {"verbose", "Verbosity of outputs", "1"},
        {"vfuLatency", "Latency of vfu operation", "100ns"},
        {"numVFUs", "Number of VFUs", "1"},
        {"vfuInputSize", "Input size of VFUs", "1"},
        {"vfuOutputSize", "Output size of VFUs", "1"},
        {"inputOperandSize", "Size of input operands", "1"},
        {"outputOperandSize", "Size of output operands", "1"},
    )

    VFU(ComponentId_t id, Params &params, TimeConverter *tc,
        Event::HandlerBase *handler)
        : SubComponent(id), out("", params.find<int>("verbose", 1), 0, Output::STDOUT),
          tileHandler(handler) {
      // Initialize parameters
      vfuLatency = params.find<UnitAlgebra>("vfuLatency", "100ns");
      latencyTC = getTimeConverter(vfuLatency);

      numVFUs = params.find<uint64_t>("numVFUs", 1);
      vfuInputSize = params.find<uint64_t>("vfuInputSize", 1);
      vfuOutputSize = params.find<uint64_t>("vfuOutputSize", 1);
      inputOperandSize = params.find<uint64_t>("inputOperandSize", 1);
      outputOperandSize = params.find<uint64_t>("outputOperandSize", 1);
    }

    virtual ~VFU() {}

    virtual void init(unsigned int phase) override {}
    virtual void setup() override {}
    virtual void finish() override {}
    virtual void emergencyShutdown() override {}

    virtual void beginComputation(uint32_t arrayID) = 0;
    virtual void handleSelfEvent(Event *ev) = 0;
    virtual SimTime_t getArrayLatency(uint32_t arrayID) = 0;
    virtual void setMatrixItem(int32_t arrayID, int32_t index, double value) = 0;
    virtual void setVectorItem(int32_t arrayID, int32_t index, double value) = 0;
    virtual void compute(uint32_t arrayID) = 0;
    virtual void moveOutputToInput(uint32_t srcArrayID, uint32_t destArrayID) = 0;
    virtual void *getInputVector(uint32_t arrayID) = 0;
    virtual void *getOutputVector(uint32_t arrayID) = 0;

protected:
    SST::Output out;
    SST::Link *selfLink = nullptr;
    SST::Event::HandlerBase *tileHandler = nullptr;
    UnitAlgebra vfuLatency;
    TimeConverter *latencyTC = nullptr;

    uint64_t numVFUs;
    uint64_t vfuInputSize;
    uint64_t vfuOutputSize;
    uint64_t inputOperandSize;
    uint64_t outputOperandSize;
};

}  // namespace Golem
}  // namespace SST

#endif /* _VFU_H */
