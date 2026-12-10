#include "PitchDropoutVisualisationModel.h"

#include <algorithm>
#include <cmath>
#include <numbers>

namespace BA::PitchDropout::Visualisation
{
namespace
{
constexpr float baseTraceRowProportion = 0.235f;
constexpr float maximumDropoutSagProportion = 0.62f;
constexpr float depthCurveExponent = 0.65f;
constexpr float baseAngularSpeed = 2.25f;
constexpr float levelAngularSpeed = 2.0f;
constexpr float accelerationTimeConstant = 0.34f;
}

float shapeDropoutDepth (const float rawDepth) noexcept
{
    return std::pow (std::clamp (rawDepth, 0.0f, 1.0f), depthCurveExponent);
}

float traceRowForDepth (const float rawDepth,
                        const int numRows,
                        const float rowOffset,
                        const float warbleOffset,
                        const float glitchOffset) noexcept
{
    const auto rows = static_cast<float> (std::max (1, numRows));
    const auto baseRow = rows * baseTraceRowProportion;
    const auto dropoutSag = shapeDropoutDepth (rawDepth) * rows * maximumDropoutSagProportion;
    return std::clamp (baseRow + dropoutSag + rowOffset + warbleOffset + glitchOffset,
                       0.0f,
                       rows - 1.0f);
}

void ReelMotion::reset() noexcept
{
    currentAngle = 0.0f;
    currentAngularVelocity = 0.0f;
}

void ReelMotion::update (const float deltaSeconds,
                         const float dropoutLevel) noexcept
{
    const auto timeStep = std::clamp (deltaSeconds, 0.0f, 0.1f);
    const auto level = std::clamp (dropoutLevel, 0.0f, 1.0f);
    const auto targetSpeed = baseAngularSpeed + level * levelAngularSpeed;
    const auto velocityBlend = 1.0f - std::exp (-timeStep / accelerationTimeConstant);

    currentAngularVelocity += (targetSpeed - currentAngularVelocity) * velocityBlend;

    currentAngle = std::fmod (currentAngle + currentAngularVelocity * timeStep,
                              std::numbers::pi_v<float> * 2.0f);
}

float ReelMotion::angle() const noexcept
{
    return currentAngle;
}

float ReelMotion::angularVelocity() const noexcept
{
    return currentAngularVelocity;
}
} // namespace BA::PitchDropout::Visualisation
