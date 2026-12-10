#pragma once

namespace BA::PitchDropout::Visualisation
{
float shapeDropoutDepth (float rawDepth) noexcept;
float traceRowForDepth (float rawDepth,
                        int numRows,
                        float rowOffset = 0.0f,
                        float warbleOffset = 0.0f,
                        float glitchOffset = 0.0f) noexcept;

class ReelMotion final
{
public:
    void reset() noexcept;
    void update (float deltaSeconds, float dropoutLevel) noexcept;

    float angle() const noexcept;
    float angularVelocity() const noexcept;

private:
    float currentAngle = 0.0f;
    float currentAngularVelocity = 0.0f;
};
} // namespace BA::PitchDropout::Visualisation
