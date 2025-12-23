// -*- mode: c++ -*-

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


#ifndef COMPONENTS_MERLIN_TARGET_GENERATOR_CUSTOM_H
#define COMPONENTS_MERLIN_TARGET_GENERATOR_CUSTOM_H

#include <sst/elements/merlin/target_generator/target_generator.h>

#include <sst/core/rng/mersenne.h>
#include <sst/core/rng/uniform.h>


namespace SST {
namespace Merlin {


class CustomDist : public TargetGenerator {

public:

    SST_ELI_REGISTER_SUBCOMPONENT(
        CustomDist,
        "merlin",
        "targetgen.custom",
        SST_ELI_ELEMENT_VERSION(0,0,1),
        "Generates a custom set of target IDs.",
        SST::Merlin::TargetGenerator
    )

    SST_ELI_DOCUMENT_PARAMS(
        {"custom_dest",   "Destination ID","0"},
        {"custom_volume",   "Volume of traffic","0"}
    )

    std::vector<int> dests;
    std::vector<int> volumes;
    int cnt = 0;

public:

    CustomDist(ComponentId_t cid, Params &params, int id, int num_peers) :
        TargetGenerator(cid)
    {
        Output out;
        out.init(getName() + ": ", 0, 0, Output::STDOUT);
        //params.print_all_params(out);
        //min = params.find<int>("min",0);
        //max = params.find<int>("max",num_peers - 1);
        params.find_array<int>("custom_dest", dests);
        params.find_array<int>("custom_volume", volumes);

    }

    ~CustomDist() {
    }

    void initialize(int id, int num_peers) {
    }

    int getNextValue(void) {
        // TraceFunction trace(CALL_INFO);
        if(cnt >= dests.size()) {
            return -1;
        }
        else{
          if(volumes[cnt] > 0) {
              volumes[cnt]--;
          } else {
              cnt = cnt + 1;
          }
          return dests[0];
        }
    }

    void seed(uint32_t val) {
    }
};

} //namespace Merlin
} //namespace SST

#endif
