#pragma once

#include <AEEngine.h>
#include <vector>
#include <algorithm> // Include for std::remove_if
#include "Camera.h"

// Represents a single particle
struct Particle {
    AEVec2 position;   // Current position
    AEVec2 velocity;   // Current velocity
    float duration;    // How long the particle lives
    float elapsed;     // How long the particle has been alive
    AEGfxVertexList* mesh; // Mesh for the particle
    AEVec2 size;       // Size of the particle
};

// Manages a collection of particles
class ParticleSystem {
public:
    ParticleSystem(unsigned int maxParticles, AEVec2 position, float speed, float particleDuration, u32 color, AEVec2 particleSize);
    ~ParticleSystem();
    void Init(unsigned int _maxParticles, AEVec2 _position, float _speed,
        float _particleDuration, u32 _color, AEVec2 _particleSize,
        float _emitRate, bool _enableEmission, AEVec2 _emitDirection);

    void Update(float dt);
    void Render();
    void Emit(unsigned int count);
    void SetEmitterPosition(const AEVec2& position);
    void SetParticleColor(u32 color);
    void SetParticleSize(const AEVec2& size);
    void SetEmitRate(float newEmitRate);
    void SetEmitDirection(const AEVec2& direction);
    void SetDuration(float duration) { particleDuration = duration; }
    float GetEmitRate() const { return emitRate; }
    void EnableEmission(bool enable);
    void EmitBurst(const AEVec2& position, unsigned int count, float direction, float spread);
    void ForceStop();

private:
    std::vector<Particle> particles; // Storage for particles
    unsigned int maxParticles;       // Max number of particles
    AEVec2 emitterPosition;          // Where particles are emitted from
    float speed;                     // Speed of particles
    float particleDuration;          // How long each particle lives
    u32 color;                       // Color of the particles
    AEVec2 particleSize;             // Size of the particles
    float emitRate;                  // New particles per second
    float timeAccumulator;           // Time accumulator for emission
    bool enableEmission;
    AEVec2 emitDirection;

    void InitializeParticle(Particle& particle);
};