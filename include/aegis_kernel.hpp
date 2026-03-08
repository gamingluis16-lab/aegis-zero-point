#pragma once
#include <cstdint>
#include <atomic>
#include <array>
#include <cstddef>

constexpr uint32_t MAX_CORES = 256;
constexpr uint32_t SVE2_MAXVL = 2048;
constexpr uint32_t SVE2_MAXLANES = SVE2_MAXVL / 32;
constexpr uint64_t REALM_PABASE = 0x40000000ULL;
constexpr uint32_t MPAM_PARTID = 0xAE61;

namespace aegis {
    static inline uint32_t get_core_id() {
        uint64_t mpidr;
        asm volatile("mrs %0, mpidr_el1" : "=r" (mpidr));
        return (uint32_t)(mpidr & 0xFF);
    }
}

namespace aegis::core {
    struct alignas(8) GPTEntry {
        union {
            struct {
                uint64_t valid : 1;
                uint64_t type : 2;
                uint64_t reserved0 : 5;
                uint64_t next_table : 40;
                uint64_t reserved1 : 16;
            } bits;
            uint64_t raw;
        };
    };

    template<typename T>
    class LSE2Fabric {
    public:
        std::atomic<T> cells[MAX_CORES];
        void atomic_add(uint32_t id, T val) { cells[id].fetch_add(val); }
        void global_barrier(uint32_t id) { (void)id; }
    };

    class RealmInitialization {
    public:
        static void initialize_gpt_el3() {
            alignas(4096) static GPTEntry _gpt_l0[512];
            for (int i = 0; i < 512; ++i) _gpt_l0[i].raw = 0;
        }
        static void configure_mpam_el3() {}
    };
}

namespace aegis::sve2 {
    class NeuralVectorEngine {
    public:
        uint32_t neurons[SVE2_MAXLANES * 16];
        void execute_tick_vla(const uint32_t* in) { (void)in; }
    };
}

namespace aegis::xdp {
    class XDPRingBuffer {
    public:
        uint32_t poll_rx(uint32_t max) { (void)max; return 0; }
    };
}

namespace aegis::dice {
    class DICEAttestation {
    public:
        void initialize_cdi() {}
    };
}

namespace aegis::deterministic {
    class DeterministicScheduler {
    public:
        struct Slot { bool active; } slots[256];
    };
}

namespace aegis {
    extern sve2::NeuralVectorEngine g_neural_engine;
    extern xdp::XDPRingBuffer g_xdp_ring;
    extern dice::DICEAttestation g_attestation;
    extern deterministic::DeterministicScheduler g_scheduler;
    extern core::LSE2Fabric<uint64_t> g_fabric;

    static inline void main_loop() {
        while (true) {
            g_xdp_ring.poll_rx(16);
            g_neural_engine.execute_tick_vla(nullptr);
            asm volatile("wfe");
        }
    }
}
