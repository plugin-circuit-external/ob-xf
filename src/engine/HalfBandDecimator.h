// Written anew from a specification for this port.
#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <numbers>

namespace obxf
{

namespace decimator_design
{

inline constexpr std::size_t numOddTaps = 9; // n = 1, 3 ... 17

// Power series, because std::cos isn't constexpr. For |x| < pi the terms left out are far below a double's precision.
constexpr double cosine (double x) noexcept
{
    double term = 1.0;
    double sum = 1.0;
    for (int k = 1; k <= 16; ++k)
    {
        term *= -x * x / ((2.0 * k - 1.0) * (2.0 * k));
        sum += term;
    }
    return sum;
}

constexpr std::array<float, numOddTaps> designOddTaps() noexcept
{
    std::array<float, numOddTaps> taps {};
    double sign = 1.0; // sin(pi n / 2) for n = 1, 3, 5 ...
    for (std::size_t i = 0; i < numOddTaps; ++i)
    {
        const double n = 2.0 * static_cast<double> (i) + 1.0;
        const double c = cosine (std::numbers::pi * n / 18.0);
        const double c2 = 2.0 * c * c - 1.0; // cosine of twice the angle
        const double window = 0.42 + 0.5 * c + 0.08 * c2;
        taps[i] = static_cast<float> (sign / (std::numbers::pi * n) * window);
        sign = -sign;
    }
    return taps;
}

} // namespace decimator_design

// Half-band low-pass (35 taps, Blackman window) that turns two samples of the fast signal into one.
class Decimator
{
public:
    float process (float first, float second) noexcept
    {
        // All even taps except the middle one are 0. Therefore the first samples of the pairs meet only the odd taps, and the
        // second ones only the middle tap. The odd taps are symmetric: the newest and the oldest sample share one.
        float sum = middleTap * seconds.back();
        sum += oddTaps[numOddTaps - 1] * (first + firsts.back());
        for (std::size_t i = 0; i + 1 < numOddTaps; ++i)
            sum += oddTaps[i] * (firsts[numOddTaps - 2 - i] + firsts[numOddTaps - 1 + i]);

        pushFront (firsts, first);
        pushFront (seconds, second);
        return sum;
    }

    void clear() noexcept
    {
        firsts.fill (0.0f);
        seconds.fill (0.0f);
    }

private:
    static constexpr std::size_t numOddTaps = decimator_design::numOddTaps;
    static constexpr float middleTap = 0.5f;

    template <std::size_t size>
    static void pushFront (std::array<float, size>& history, float value) noexcept
    {
        std::copy_backward (history.begin(), history.end() - 1, history.end());
        history.front() = value;
    }

    static constexpr std::array<float, numOddTaps> oddTaps = decimator_design::designOddTaps();

    // Newest sample in front.
    std::array<float, 17> firsts {};
    std::array<float, 9> seconds {};
};

} // namespace obxf
