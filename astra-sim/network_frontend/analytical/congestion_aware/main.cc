/******************************************************************************
This source code is licensed under the MIT license found in the
LICENSE file in the root directory of this source tree.
*******************************************************************************/

#include "astra-sim/common/Logging.hh"
#include "common/CmdLineParser.hh"
#include "congestion_aware/CongestionAwareNetworkApi.hh"
#include <astra-network-analytical/common/EventQueue.h>
#include <astra-network-analytical/common/NetworkParser.h>
#include <astra-network-analytical/congestion_aware/Helper.h>
#include <remote_memory_backend/analytical/AnalyticalRemoteMemory.hh>
#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

using namespace AstraSim;
using namespace Analytical;
using namespace AstraSimAnalytical;
using namespace AstraSimAnalyticalCongestionAware;
using namespace NetworkAnalytical;
using namespace NetworkAnalyticalCongestionAware;

static Tick calculate_total_runtime_from_intervals(
    std::vector<std::pair<Tick, Tick>> intervals) {
    if (intervals.empty()) {
        return 0;
    }

    std::sort(intervals.begin(), intervals.end());

    Tick total_runtime = 0;
    Tick merged_start = intervals[0].first;
    Tick merged_end = intervals[0].second;

    for (const auto& [start, end] : intervals) {
        if (start <= merged_end) {
            merged_end = std::max(merged_end, end);
        } else {
            total_runtime += merged_end - merged_start;
            merged_start = start;
            merged_end = end;
        }
    }
    total_runtime += merged_end - merged_start;
    return total_runtime;
}

int main(int argc, char* argv[]) {
    // Parse command line arguments
    auto cmd_line_parser = CmdLineParser(argv[0]);
    cmd_line_parser.parse(argc, argv);

    // Get command line arguments
    const auto workload_configuration =
        cmd_line_parser.get<std::string>("workload-configuration");
    const auto comm_group_configuration =
        cmd_line_parser.get<std::string>("comm-group-configuration");
    const auto system_configuration =
        cmd_line_parser.get<std::string>("system-configuration");
    const auto remote_memory_configuration =
        cmd_line_parser.get<std::string>("remote-memory-configuration");
    const auto network_configuration =
        cmd_line_parser.get<std::string>("network-configuration");
    const auto logging_configuration =
        cmd_line_parser.get<std::string>("logging-configuration");
    const auto logging_folder =
        cmd_line_parser.get<std::string>("logging-folder");
    const auto num_queues_per_dim =
        cmd_line_parser.get<int>("num-queues-per-dim");
    const auto comm_scale = cmd_line_parser.get<double>("comm-scale");
    const auto injection_scale = cmd_line_parser.get<double>("injection-scale");
    const auto rendezvous_protocol =
        cmd_line_parser.get<bool>("rendezvous-protocol");

    AstraSim::LoggerFactory::init(logging_configuration, logging_folder);

    // Instantiate event queue
    const auto event_queue = std::make_shared<EventQueue>();
    Topology::set_event_queue(event_queue);

    // Generate topology
    const auto network_parser = NetworkParser(network_configuration);
    const auto topology = construct_topology(network_parser);

    // Get topology information
    const auto npus_count = topology->get_npus_count();
    const auto npus_count_per_dim = topology->get_npus_count_per_dim();
    const auto dims_count = topology->get_dims_count();

    // Set up Network API
    CongestionAwareNetworkApi::set_event_queue(event_queue);
    CongestionAwareNetworkApi::set_topology(topology);

    // Create ASTRA-sim related resources
    auto network_apis =
        std::vector<std::unique_ptr<CongestionAwareNetworkApi>>();
    const auto memory_api =
        std::make_unique<AnalyticalRemoteMemory>(remote_memory_configuration);
    auto systems = std::vector<Sys*>();

    auto queues_per_dim = std::vector<int>();
    for (auto i = 0; i < dims_count; i++) {
        queues_per_dim.push_back(num_queues_per_dim);
    }

    for (int i = 0; i < npus_count; i++) {
        // create network and system
        auto network_api = std::make_unique<CongestionAwareNetworkApi>(i);
        auto* const system =
            new Sys(i, workload_configuration, comm_group_configuration,
                    system_configuration, memory_api.get(), network_api.get(),
                    npus_count_per_dim, queues_per_dim, injection_scale,
                    comm_scale, rendezvous_protocol);

        // push back network and system
        network_apis.push_back(std::move(network_api));
        systems.push_back(system);
    }

    // Initiate ASTRA-sim simulation
    for (int i = 0; i < npus_count; i++) {
        systems[i]->workload->fire();
    }

    // run simulation
    while (!event_queue->finished()) {
        event_queue->proceed();
    }

    Tick wall_time_ns = 0;
    Tick gpu_time_ns = 0;
    Tick comm_time_ns = 0;
    Tick comp_comm_overlap_ns = 0;

    for (const auto* system : systems) {
        Tick rank_wall_time_ns = 0;
        std::vector<std::pair<Tick, Tick>> gpu_intervals;
        std::vector<std::pair<Tick, Tick>> comm_intervals;

        for (const auto& [node_id, stat] :
             system->workload->stats->get_operator_statistics()) {
            (void)node_id;
            rank_wall_time_ns = std::max(rank_wall_time_ns, stat.end_time);
            if (stat.type ==
                Statistics::OperatorStatistics::OperatorType::GPU) {
                gpu_intervals.push_back({stat.start_time, stat.end_time});
            } else if (
                stat.type ==
                Statistics::OperatorStatistics::OperatorType::COMM) {
                comm_intervals.push_back({stat.start_time, stat.end_time});
            }
        }

        const Tick rank_gpu_time_ns =
            calculate_total_runtime_from_intervals(gpu_intervals);
        const Tick rank_comm_time_ns =
            calculate_total_runtime_from_intervals(comm_intervals);
        Tick rank_comp_comm_overlap_ns = 0;
        if (!gpu_intervals.empty() && !comm_intervals.empty() &&
            rank_gpu_time_ns + rank_comm_time_ns > rank_wall_time_ns) {
            rank_comp_comm_overlap_ns =
                rank_gpu_time_ns + rank_comm_time_ns - rank_wall_time_ns;
        }

        wall_time_ns = std::max(wall_time_ns, rank_wall_time_ns);
        gpu_time_ns += rank_gpu_time_ns;
        comm_time_ns += rank_comm_time_ns;
        comp_comm_overlap_ns += rank_comp_comm_overlap_ns;
    }

    for (auto it : systems) {
        delete it;
    }
    systems.clear();

    // terminate simulation
    AstraSim::LoggerFactory::shutdown();
    std::cout << "ASTRA_SIM_RESULT:{\"wall_time_ns\":" << wall_time_ns
              << ",\"gpu_time_ns\":" << gpu_time_ns
              << ",\"comm_time_ns\":" << comm_time_ns
              << ",\"comp_comm_overlap_ns\":" << comp_comm_overlap_ns << "}"
              << std::endl;
    return 0;
}
