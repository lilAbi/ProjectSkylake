#ifndef PROJECTSKYLAKE_RANDOM_H
#define PROJECTSKYLAKE_RANDOM_H

#include "results.h"
#include "types.h"

#include <string>
#include <cstdint>
#include <memory>

// Selects a random stream by domain, instance, and algorithm version.
struct StreamKey {
    std::string   m_domain;
    std::uint64_t m_instance{};
    std::uint32_t m_algorithm_version{1};
};

// Defines a random sequence with bounded sampling, chance rolls, and cloning.
class IRandomStream {
public:
    // Allows destruction through the base interface.
    virtual ~IRandomStream() = default;
    // Advances the stream and returns the next 64-bit value.
    virtual std::uint64_t                  next_u64() = 0;
    // Copies the current stream state so the new stream continues the same sequence.
    virtual std::unique_ptr<IRandomStream> clone() = 0;
    // Samples a value below the exclusive upper bound.
    virtual Result<std::uint64_t>          uniform_u64(std::uint64_t exclusive_upper) = 0;
    // Samples success using the probability expressed in basis points.
    virtual Result<bool>                   roll(BasisPoints chance) = 0;
};

// Implements a deterministic random stream using the SplitMix64 algorithm.
class SplitMixStream final : public IRandomStream {
public:
    // Initializes the stream with the supplied internal state.
    explicit SplitMixStream(const std::uint64_t state) : m_state(state) {}
    // Advances the stream and returns the next 64-bit value.
    std::uint64_t                  next_u64() override;
    // Copies the current stream state so the new stream continues the same sequence.
    std::unique_ptr<IRandomStream> clone() override;
    // Samples a value below the exclusive upper bound.
    Result<std::uint64_t>          uniform_u64(std::uint64_t exclusive_upper) override;
    // Samples success using the probability expressed in basis points.
    Result<bool>                   roll(BasisPoints chance) override;

private:
    std::uint64_t m_state;
};

// Derives deterministic random streams from a master seed and a stream key.
class RandomStreamFactory {
public:
    // Creates the stream selected by the key's domain, instance, and algorithm version.
    [[nodiscard]] Result<std::unique_ptr<IRandomStream>> make_stream(Seed master, const StreamKey& key) const;
};

#endif //PROJECTSKYLAKE_RANDOM_H
