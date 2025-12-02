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

#ifndef _VFUINTRELU_H
#define _VFUINTRELU_H

#include <sst/core/component.h>
#include <sst/elements/golem/vfu/vfuReLU.h>

namespace SST {
namespace Golem {

class VFUIntReLU : public VFUReLU<int64_t> {
public:
    SST_ELI_REGISTER_SUBCOMPONENT(
        SST::Golem::VFUIntReLU,
        "golem",
        "VFUIntReLU",
        SST_ELI_ELEMENT_VERSION(1, 0, 0),
        "Implements a ReLU VFU with i64 representation",
        SST::Golem::VFUReLU<int64_t>)

    SST_ELI_DOCUMENT_PARAMS(
        {"vfuLatency",         "Latency of VFU computation, including all data conversion latencies", "100ns" },
        {"verbose",            "Set the verbosity of output for the component", "0" },
        {"max_instructions",   "Set the maximum number of instructions permitted in the queue", "8" },
        {"clock",              "Clock frequency for component TimeConverter", "1GHz"},
        {"mmioAddr",           "Address of MMIO interface"},
        {"numReLUs",            "Number of distinct VFUs in the tile", "1"},
        {"vfuInputSize",       "Length of input vector"},
        {"vfuOutputSize",      "Length of output vector"},
        {"inputOperandSize",   "Number of bytes in a single input value"},
        {"outputOperandSize",  "Number of bytes in a single output value"},
    )

    VFUIntReLU(ComponentId_t id, Params& params, TimeConverter* tc, Event::HandlerBase* handler)
        : VFUReLU<int64_t>(id, params, tc, handler) {
        // Constructor can be empty if no additional initialization is required
    }
};

} // namespace Golem
} // namespace SST

#endif /* _VFUINTRELU_H */
