#include "aegis_kernel.hpp"

namespace aegis {
    sve2::NeuralVectorEngine g_neural_engine;
    xdp::XDPRingBuffer g_xdp_ring;
    dice::DICEAttestation g_attestation;
    deterministic::DeterministicScheduler g_scheduler;
    core::LSE2Fabric<uint64_t> g_fabric;
}

extern "C" [[noreturn]] void _aegis_el2_entry() {
    aegis::core::RealmInitialization::initialize_gpt_el3();
    aegis::core::RealmInitialization::configure_mpam_el3();
    aegis::main_loop();
    while(1);
}
